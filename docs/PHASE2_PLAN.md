# Phase 2 — Graphics Foundation (Implementation Plan)

**Objective:** establish the rendering system — a backend-agnostic `Renderer`
abstraction, a working sprite pipeline, shader/texture management, a camera, and
a *first rendered sprite* — structured so the GLES 3.0 hardware backend can drop
in behind the same interface.

---

## 1. Scope

**In scope**
- `engine/core/math`: Vec2/Vec3/Mat4/Color/Rect (header-only, tested).
- `engine/core/loop`: Clock + fixed-timestep GameLoop (tested).
- `engine/renderer`:
  - `Renderer` abstract interface (ADR-0003).
  - `OrthographicCamera2D` (world → clip → screen).
  - `SpriteBatcher` (groups consecutive same-texture quads into draw calls).
  - `TextureManager`, `ShaderManager` (lifetimes + de-dup).
  - `SoftwareRenderer`: CPU rasterizer (verifiable, headless).
  - `GLRenderer`: OpenGL ES 3.0 backend (NDK-only; not compiled in sandbox).
  - `RendererFactory` to pick a backend.
  - Sprite GLSL ES 3.00 sources (`shaders.h`).
- Host unit tests for all of the above.

**Out of scope (later phases)**
- Advanced batching/instancing, render layers, sorting, framebuffers, lighting,
  post-processing, debug rendering, Vulkan backend.

---

## 2. Deliverables vs. the master prompt (Phase 2)

| Item | Where | Status |
|---|---|---|
| OpenGL ES initialization | `gles/gles_renderer.cpp` | Written; compiles only in NDK |
| Rendering loop | `core/loop` GameLoop + `Renderer` frame API | Implemented & tested |
| Shader management | `ShaderManager` + `shaders.h` | Implemented & tested |
| Texture loading | `TextureManager` + `Renderer::createTexture` | Implemented & tested |
| First rendered sprite | `SoftwareRenderer` + `SpriteBatcher` | **Verified on host** |

---

## 3. Key design decisions

- **SoftwareRenderer is a first-class backend, not a hack.** It rasterizes into an
  RGBA8 buffer so the *entire* pipeline (camera → sprite batch → vertices →
  rasterization → framebuffer) is testable without a GPU, and it doubles as a
  safe fallback / CI renderer. Its blending & sampling mirror the GLES shader.
- **GLES backend is written to spec** (`<GLES3/gl3.h>`, layout locations 0/1/2)
  but is gated behind `NEXGEN_ENABLE_GLES` so it is only compiled by the Android
  NDK build. It is **not** compiled or run in this sandbox (no GLES headers/GPU)
  and must be verified on a device/emulator.
- **The Android APK build was intentionally left at the Phase 1 baseline** (core
  + JNI) so the verified APK pipeline is not broken by unverified GLES code. The
  renderer is wired into the Android native build in the editor viewport phase
  (Phase 5), when GLES can be device-verified.

---

## 4. Verification

- Host: `cmake` configure/build + `ctest` → **116 checks, 0 failures**.
- Notable tests: `software_renderer_draws_sprite` asserts a textured quad is
  rasterized (center pixel = texture color; outside pixel = clear color) and
  `camera_*` verify the world→screen transform.
- GLES backend: verified on-device (APK) in Phase 5, or earlier via an emulator
  with `adb` + `build_android.sh`.

---

## 5. Acceptance criteria

- [x] `Renderer` abstraction exists and game code uses only the interface.
- [x] A sprite is submitted through the pipeline and appears in the framebuffer
      (Software backend, host-verified).
- [x] Camera, sprite batching, texture & shader managers implemented & tested.
- [x] GLES 3.0 backend written to spec (NDK-only compile).
- [ ] On-device GLES render — pending Android SDK/NDK (documented).
