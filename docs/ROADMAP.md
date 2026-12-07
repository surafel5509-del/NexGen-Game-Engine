# Development Roadmap

Phased delivery. Each phase ends with a verifiable milestone and an updated
roadmap entry. Phase 1 is complete (see `PHASE1_PLAN.md`).

| Phase | Theme | Key deliverables | Status |
|---|---|---|---|
| **1** | Project Foundation | Repo, build config, C++ core, JNI, APK shows version | **Done (host-verified)** |
| 2 | Graphics Foundation | GLES 3.0 init, render loop, shaders, textures, first sprite | Planned |
| 3 | Engine Core | ECS, Transform, Scene, Events, Input | Planned |
| 4 | Game Systems | Physics (Box2D), Animation, Audio, Particles | Planned |
| 5 | Visual Editor | Viewport, Hierarchy, Inspector, Asset browser, scene editing | Planned |
| 6 | Code Editor & Scripting | Code editor, Lua runtime, API, debugging | Planned |
| 7 | Advanced Editor | Tilemap, Sprite editor, Animation editor, Visual scripting | Planned |
| 8 | AI Integration | Pluggable AI providers, code/debug assistance, scene gen | Planned |
| 9 | Export & Release | APK/AAB export, plugins, perf optimization, docs, release QA | Planned |

---

## Phase 1 → 2 handoff (next task)

When Phase 2 starts, the immediate work is:

1. Add `engine/renderer` with a `Renderer` **interface** (abstraction per
   ADR-0003) and a `GLRenderer` backend under `integrations/`/`renderer`.
2. Add a `platform` surface (EGL on Android, GLFW/SDL on host) so the renderer
   can acquire a context without leaking platform code into `engine/`.
3. Render a single textured sprite from a loaded texture; verify on host
   (swiftshader/llvmpipe) and on device.
4. Add `renderer_test.cpp` (context init + clear + draw) to `tests/`.

---

## Cross-cutting commitments (every phase)

- One ADR per significant decision; update `ARCHITECTURE.md` when boundaries move.
- Tests per module; CI runs host tests on every push.
- Public APIs documented; SemVer respected for `Version::current()` and the
  plugin compatibility contract.
- Backward-compatible project/scene file formats (see serialization phase).
