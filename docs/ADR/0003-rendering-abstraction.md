# ADR-0003 — Rendering Backend Abstraction

**Status:** Accepted

## Context
The engine must ship now (OpenGL ES 3.0) but remain portable to Vulkan and to
desktop GL later, without rewriting game/editor code.

## Options
1. **`Renderer` interface + pluggable backends** (`GLRenderer` now; `VkRenderer`
   later). Game/editor code uses the interface and a `RenderCommand`/draw-list.
2. Call GL directly everywhere — fastest to start, locks us to GLES.
3. Use a third-party renderer (e.g. bgfx) — reduces work but adds a heavy
   dependency and copyleft/licensing review burden.

## Decision
Define a `Renderer` abstraction in `engine/renderer`. The first concrete backend
is **OpenGL ES 3.0** under `renderer/` (built only when a GL context exists).
Vulkan is added later as another backend behind the same interface. Backends may
depend on the `renderer` interface but **not** on `scene`/`ecs`.

## Consequences
- Backend swaps are configuration/runtime choices, not code rewrites.
- Slight indirection cost (virtual dispatch / command buffer) — acceptable and
  standard practice.
- We own the abstraction; no external copyleft dependency in the core.
