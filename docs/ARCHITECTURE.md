# NextGen 2D Engine — System Architecture

This document is the canonical description of the engine's architecture. It is
intentionally living: as modules are implemented (see `ROADMAP.md`), specifics
are filled in and the *Status* markers are updated. The high-level design is
fixed now so that every future phase slots into known boundaries.

---

## 1. Design principles (non-negotiable)

These derive directly from the master prompt's architectural rules:

1. **Engine core is platform-agnostic.** No Android SDK, JNI, or UI types leak
   into `engine/`. The only place JNI appears is `platform/android/jni/`.
2. **Rendering is behind an abstraction.** A `Renderer` interface; OpenGL ES 3.0
   is the first concrete backend, Vulkan is a future one. Game/editor code talks
   to the interface, never to GL calls.
3. **Editor ≠ runtime.** Everything under `editor/` and the Visual/Code modes is
   a separate application that drives the *same* scene/project data files the
   runtime consumes. The runtime never links the editor.
4. **Modular, acyclic.** Dependencies form a DAG. Lower layers never depend on
   higher ones (see §4).
5. **RAII + modern C++.** `std::unique_ptr`/`shared_ptr`, `enum class`,
   `constexpr`, no raw owning pointers, no `new` without a smart owner.
6. **DI-friendly seams.** Singletons are used sparingly (logging, engine
   lifecycle) and are trivially replaceable behind interfaces.
7. **Documented public APIs** and **automated tests per module**.
8. **Mobile-first resource budget.** Cap allocations, prefer SoA where it matters,
   stream large assets, design for low-RAM devices.

---

## 2. Logical layers

```
┌──────────────────────────────────────────────────────────────────────┐
│  EDITOR (Kotlin/Android)  — visual mode + code mode                   │
│  editor/* , platform/android/app                                       │
└───────────────┬──────────────────────────────────────────────────────┘
                │ reads/writes project & scene data (JSON/flatbuffers)
┌───────────────▼──────────────────────────────────────────────────────┐
│  PLATFORM / ANDROID — JNI bridge, Activity, asset packaging           │
│  platform/android/jni , platform/android/app                          │
└───────────────┬──────────────────────────────────────────────────────┘
                │ JNI calls
┌───────────────▼──────────────────────────────────────────────────────┐
│  ENGINE CORE (C++20)                                                  │
│  core ─ ecs ─ scene ─ serialization                                    │
│  renderer (abstraction) ─ physics ─ animation ─ audio ─ input         │
│  particles ─ ui ─ assets ─ scripting                                   │
└───────────────────────────────────────────────────────────────────────┘
```

---

## 3. Subsystem responsibilities

| Module | Responsibility | Status (Phase 1) |
|---|---|---|
| `core` | App lifecycle, version, logging, time, events, error handling, config | **Implemented**: version, lifecycle, logging |
| `ecs` | `World` (entities, type-erased components, hierarchy), `Transform`, `Name` | **Implemented (host-verified)** |
| `scene` | `Scene` + `SceneManager`, hierarchy, versioned JSON serialization | **Implemented (host-verified)** |
| `renderer` | `Renderer` interface + **Software (CPU) backend** + **GLES 3.0 backend**, sprite batching, cameras, shaders | **Implemented (host: Software backend + tests; GLES written, NDK-only)** |
| `physics` | Box2D integration, colliders, raycast, layers, callbacks | Planned (Phase 4) |
| `animation` | Sprite-sheet/frame anim, state machines, keyframes, blending | Planned (Phase 4) |
| `audio` | SFX/music, mixer, sources/listeners, streaming | Planned (Phase 4) |
| `input` | Keyboard, multi-touch, gamepad, remappable action bindings | **Implemented (host-verified)** |
| `particles` | Emitters, lifetime/velocity/gravity, color, presets | Planned (Phase 4) |
| `ui` | Buttons/text/images, layouts/anchors, navigation, animation | Planned (Phase 5+) |
| `assets` | Import pipeline, metadata, caching, dup/missing detection | Planned |
| `scripting` | Stable Lua-based API, entity callbacks, safe error handling | Planned (Phase 6) |
| `serialization` | JSON reader/writer; versioned scene save/load | **Implemented (host-verified)** |
| `platform` | OS abstractions (threads, file IO, windowing) | Minimal/Planned |

---

## 4. Dependency direction (the DAG)

```
core  ──►  (nothing below core depends upward)
ecs   ──► core
scene ──► ecs, core, serialization
renderer ──► core            (GL backend ──► renderer interface)
physics ──► core, ecs
animation ──► core, ecs, renderer
audio ──► core
input ──► core, ecs
particles ──► core, ecs, renderer
ui    ──► core, renderer, input
assets ──► core
scripting ──► core, ecs, scene
serialization ──► core
```

Key invariants:
- `core` depends on **nothing** internal.
- `renderer` interface depends only on `core`; backends depend on the interface.
- `editor` depends on engine data formats, never on engine internals.
- `platform/android/jni` depends on `core` only.

See `MODULE_DEPENDENCIES.md` for the diagram and the integration seams
(`integrations/box2d`, `integrations/scripting`).

---

## 5. Data flow at runtime

1. Android `Activity` starts → JNI `EngineBridge.initialize()` → `Engine` enters
   `Running` and boots subsystems.
2. A `Scene` is loaded via `serialization` → populates the `ecs` world.
3. Each frame: `input` → `physics` step → `animation`/`particles` update →
   `renderer` draws via the active backend → `ui` overlay → present.
4. `audio` reacts to events emitted through `core`'s event system.

---

## 6. Extensibility

- **Plugins** register through a `Plugin` interface discovered at load time
  (`plugins/`). Each plugin declares a compatibility range against the engine
  version (SemVer), so incompatible plugins are rejected at load, not at crash.
- **AI assistant** (`O`) is a pure consumer of a provider interface; it never
  touches engine internals and never uploads project files without explicit
  consent (see ADR-0005 boundary rules + the AI section in the roadmap).

---

## 7. What is implemented so far

**Phase 1 — engine core (`engine/core`)**
- `Version` (SemVer), `Logger` (leveled, logcat/stderr), `Engine` lifecycle
  state machine, `NEXGEN_API` export macro, build-config detection.

**Phase 2 — rendering foundation (`engine/renderer`)**
- `Renderer` abstraction (ADR-0003) with `beginFrame`/`drawQuads`/`endFrame`.
- `OrthographicCamera2D`, `SpriteBatcher` (texture-run grouping), `TextureManager`,
  `ShaderManager`, sprite GLSL ES 3.00 sources.
- `SoftwareRenderer`: CPU rasterizer (verifiable headless — the "first rendered
  sprite" is pixel-tested on host).
- `GLRenderer`: OpenGL ES 3.0 backend (compiled only under the NDK toolchain).
- `core/math` (Vec2/3, Mat4, Color, Rect) and `core/loop` (Clock, GameLoop).

**Android**
- `platform/android/jni` + `platform/android/app`: Kotlin `EngineBridge` +
  `MainActivity` showing the native version through JNI (Phase 1 APK baseline; the
  renderer is wired into the Android native build in the editor/viewport phase).

**Tests**
- Host-buildable unit tests: version, engine lifecycle, math, loop, camera,
  sprite batching, texture/shader managers, software renderer. **116 checks, 0
  failures** on the Linux host.

Everything else in this document is the target shape, not yet implemented, and is
marked **Planned**.
