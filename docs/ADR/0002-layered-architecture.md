# ADR-0002 — Layered, Acyclic Module Architecture

**Status:** Accepted

## Context
The prompt forbids circular dependencies and demands independently testable
modules, engine/UI separation, and rendering behind an abstraction. We need a
dependency model that scales to ~15 engine modules + editor + platform.

## Options
1. **Strict layered DAG** with `core` at the bottom; higher modules depend only
   on lower ones (see `MODULE_DEPENDENCIES.md`).
2. Free-for-all includes — fast at first, unmaintainable later.
3. Microkernel with runtime service locator — flexible but hidden dependencies
   and harder to test.

## Decision
Adopt the **strict layered DAG**. `engine/core` depends on nothing internal.
Each module declares its dependencies explicitly in its `CMakeLists.txt`. A CI
check (planned) fails the build on illegal `#include`s (e.g. `engine/*` including
`<jni.h>` or editor headers).

## Consequences
- Testable units: any module can be built/tested with only its lower dependencies.
- Clear onboarding: the DAG diagram is the architecture.
- Slight up-front discipline cost (must route cross-module needs through
  interfaces/events rather than direct includes).
