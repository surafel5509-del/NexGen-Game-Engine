# Development Roadmap

Phased delivery. Each phase ends with a verifiable milestone and an updated
roadmap entry. Phase 1 is complete (see `PHASE1_PLAN.md`).

| Phase | Theme | Key deliverables | Status |
|---|---|---|---|
| **1** | Project Foundation | Repo, build config, C++ core, JNI, APK shows version | **Done (host-verified)** |
| **2** | Graphics Foundation | Renderer abstraction, Software + GLES backends, sprite batching, camera, first sprite | **Done (Software backend verified; GLES pending device)** |
| **3** | Engine Core | ECS (World/Transform/hierarchy), Scene + serialization, EventBus, Input (key/touch/gamepad/actions) | **Done (host-verified)** |
| 3 | Engine Core | ECS, Transform, Scene, Events, Input | Planned |
| 4 | Game Systems | Physics (Box2D), Animation, Audio, Particles | Planned |
| 5 | Visual Editor | Viewport, Hierarchy, Inspector, Asset browser, scene editing | Planned |
| 6 | Code Editor & Scripting | Code editor, Lua runtime, API, debugging | Planned |
| 7 | Advanced Editor | Tilemap, Sprite editor, Animation editor, Visual scripting | Planned |
| 8 | AI Integration | Pluggable AI providers, code/debug assistance, scene gen | Planned |
| 9 | Export & Release | APK/AAB export, plugins, perf optimization, docs, release QA | Planned |

---

## Phase 3 → 4 handoff (next task)

Phase 3 delivered the runtime core: an ECS (`World`, `Transform`, `Name`), a
`Scene`/`SceneManager` with versioned JSON serialization, a typed `EventBus`, and
an `InputManager` (keyboard / multi-touch / gamepad / remappable actions). All are
host-verified (**171 checks, 0 failures**).

Phase 4 (Game Systems) should build on them:

1. `engine/physics` — wrap Box2D (via `integrations/box2d`), add `Rigidbody`/
   `Collider` components, collision events on the `EventBus`, raycasting, layers.
2. `engine/animation` — sprite-sheet/frame animation + a simple state machine,
   driven each frame by the `GameLoop` and reading `Transform`/`Sprite` components.
3. `engine/audio` — mixer + sources/listeners; stream SFX/music.
4. `engine/particles` — emitter system producing short-lived entities/quads.
5. Add render components (`Sprite`, `Camera`) in `renderer` (or a thin `components`
   layer) so the SoftwareRenderer/GLES backend can draw entities from the ECS.
6. Extend `tests/` with physics/animation/audio/particles unit tests.

The GLES backend from Phase 2 should be device-verified (emulator or phone) before
it is wired into the Android APK build.

---

## Cross-cutting commitments (every phase)

- One ADR per significant decision; update `ARCHITECTURE.md` when boundaries move.
- Tests per module; CI runs host tests on every push.
- Public APIs documented; SemVer respected for `Version::current()` and the
  plugin compatibility contract.
- Backward-compatible project/scene file formats (see serialization phase).
