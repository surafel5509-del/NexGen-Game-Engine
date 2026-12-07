# ADR-0004 — Scripting Language: Embedded Lua

**Status:** Accepted

## Context
Game logic must be authored without recompiling the whole engine (master prompt,
section K). We need a stable, sandboxed scripting API separate from native code.

## Options
1. **Embedded Lua 5.4 (MIT).** Tiny, fast, embeddable, mature C API, easy to
   sandbox (restricted standard library). Industry-proven (Roblox, WoW, etc.).
2. Embedded Python — heavier runtime, harder on low-RAM Android.
3. Custom DSL — high maintenance, low interoperability.
4. WASM sandbox — powerful but large engineering cost for Phase 6.

## Decision
Adopt **Lua 5.4** behind `engine/scripting` + `integrations/scripting`. The
native engine exposes a small, versioned API surface to scripts (entity
callbacks, events, scene interaction). Scripts run in a constrained Lua state.

## Consequences
- No engine recompile to change gameplay logic. ✅ (core requirement)
- Memory bounded and controllable — fits low-RAM devices.
- We must design a *stable* API boundary; changes follow the SemVer contract.
- Safe error handling: script errors are caught and reported, never crash the
  runtime (per prompt §K).
