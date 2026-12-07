# Phase 3 — Engine Core (Implementation Plan)

**Objective:** build the runtime substrate that later systems (physics, animation,
editor) sit on: an Entity Component System, a `Transform`/hierarchy, a `Scene`
with serialization, a typed event bus, and an input system with remappable actions.

---

## 1. Scope

**In scope**
- `engine/ecs`: `World` (entity ids, type-erased component storage, parent/child
  hierarchy, single-component views), `Transform`, `Name`.
- `engine/scene`: `Scene` (owns a `World`, exports/imports versioned JSON),
  `SceneManager` (active-scene switching).
- `engine/core`: `EventBus` + sample events (`EntityCreated`, `EntityDestroyed`,
  `SceneLoaded`).
- `engine/input`: `InputManager` — keyboard, multi-touch, gamepad, action bindings,
  per-frame edges.
- `engine/serialization`: small JSON reader/writer powering scene save/load.

**Out of scope (later phases)**
- Scripting hooks, prefabs/templates, scene validation rules, networked input,
  Vulkan, editor-driven scene editing (Phase 5+).

---

## 2. Design decisions

- **Type-erased component storage, one dense map per component type.** Keeps
  add/get/has O(1) and makes single-component views trivial; avoids a fragile
  monolithic component struct and keeps adding new components cheap.
- **Hierarchy lives in the ECS, not a separate scene-graph class.** `setParent`
  + `worldTransform()` fold parent transforms, so nested objects (e.g. a sprite on
  a platform) work immediately. This also keeps `Scene` thin (it is essentially a
  named `World` + (de)serialization).
- **Events carry primitive payloads** (entity id as `uint64_t`, scene name as
  `string`) so `core/events` stays independent of `ecs`/`scene` (rule #1: core
  independent). Higher layers translate ids to entities locally.
- **Input exposes game-level *actions*, not raw devices.** Gameplay code binds
  "Jump"/"Fire" to key/touch/gamepad sources; the platform feeds raw `InputEvent`s.
  This is the "configurable controls" requirement and keeps gameplay device-agnostic.
- **Serialization is a tiny JSON subset**, not a full library — sufficient for
  scenes/project files now, avoids a heavy dependency (rule: verify licenses/avoid
  bloat). Format is versioned (`"version": 1`) for forward compatibility (rule #15).

---

## 3. Deliverables vs. the master prompt (Phase 3)

| Item | Where | Status |
|---|---|---|
| ECS (entity mgmt, component registry, transform) | `engine/ecs` | Implemented & tested |
| Scene creation/loading/switching/hierarchy/serialization | `engine/scene` | Implemented & tested |
| Event system | `engine/core` `EventBus` | Implemented & tested |
| Input (touch/multi-touch/keyboard/gamepad/mapping) | `engine/input` | Implemented & tested |

---

## 4. Verification

- Host: `cmake` configure/build + `ctest` → **171 checks, 0 failures** (was 116).
- Notable new tests:
  - `ecs_hierarchy_and_world_matrix` — parent+child world transform = sum of locals.
  - `scene_create_and_serialize_roundtrip` — JSON round-trip preserves entities,
    `Transform`, `Name`, and parent/child links.
  - `event_bus_*` — typed publish/subscribe, unrelated types don't cross-fire.
  - `input_*` — key held/pressed/released edges, multi-touch, gamepad, action maps.

---

## 5. Acceptance criteria

- [x] Entities can be created, have components added/queried/removed, and iterated.
- [x] Transforms support nested hierarchy with correct world matrices.
- [x] A scene serializes to/from versioned JSON, preserving hierarchy.
- [x] A typed event bus dispatches to subscribers by concrete type.
- [x] Input maps raw device events to remappable game actions with edge detection.
- [x] All of the above is covered by host unit tests.
