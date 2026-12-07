# Development Roadmap

Phased delivery. Each phase ends with a verifiable milestone and an updated
roadmap entry. Phase 1 is complete (see `PHASE1_PLAN.md`).

| Phase | Theme | Key deliverables | Status |
|---|---|---|---|
| **1** | Project Foundation | Repo, build config, C++ core, JNI, APK shows version | **Done (host-verified)** |
| **2** | Graphics Foundation | Renderer abstraction, Software + GLES backends, sprite batching, camera, first sprite | **In progress (Software backend done & verified; GLES pending device)** |
| 3 | Engine Core | ECS, Transform, Scene, Events, Input | Planned |
| 4 | Game Systems | Physics (Box2D), Animation, Audio, Particles | Planned |
| 5 | Visual Editor | Viewport, Hierarchy, Inspector, Asset browser, scene editing | Planned |
| 6 | Code Editor & Scripting | Code editor, Lua runtime, API, debugging | Planned |
| 7 | Advanced Editor | Tilemap, Sprite editor, Animation editor, Visual scripting | Planned |
| 8 | AI Integration | Pluggable AI providers, code/debug assistance, scene gen | Planned |
| 9 | Export & Release | APK/AAB export, plugins, perf optimization, docs, release QA | Planned |

---

## Phase 2 → 3 handoff (next task)

Phase 2 delivered the rendering *abstraction* and a verifiable software backend.
Phase 3 (Engine Core) should:

1. Add `engine/ecs` with `Entity`, a `ComponentRegistry`, and a `Transform`
   component (built on `core/math`).
2. Add `engine/scene` to hold entities + hierarchy and serialize them (leveraging
   the renderer only via draw commands, never by importing engine internals).
3. Add `engine/input` (touch/keyboard/gamepad) with remappable action bindings.
4. Wire a minimal frame loop in the editor/runtime that updates ECS and asks the
   `Renderer` to draw, so the existing `GameLoop` drives real simulation steps.
5. Extend `tests/` with ECS/scene/input unit tests.

The GLES backend written in Phase 2 should be device-verified (emulator or phone)
before it is wired into the Android APK build.

---

## Cross-cutting commitments (every phase)

- One ADR per significant decision; update `ARCHITECTURE.md` when boundaries move.
- Tests per module; CI runs host tests on every push.
- Public APIs documented; SemVer respected for `Version::current()` and the
  plugin compatibility contract.
- Backward-compatible project/scene file formats (see serialization phase).
