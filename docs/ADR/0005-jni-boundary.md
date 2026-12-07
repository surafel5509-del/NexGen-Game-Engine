# ADR-0005 — JNI Boundary & Data Marshalling

**Status:** Accepted

## Context
The Kotlin app must talk to the C++ engine. JNI is the only supported bridge on
Android. We must keep it minimal, type-safe, and free of engine internals leaking
into Java/Kotlin.

## Options
1. **Thin JNI layer** in `platform/android/jni`: a few `extern "C"` functions
   that call into `engine/core` and marshal primitive/`String` results. Kotlin
   side: one `EngineBridge` object with `external` methods.
2. Expose the whole engine across JNI — huge surface, brittle, hard to version.
3. Use a code-generated binding (e.g. SWIG/Djinni) — adds tooling and build
   complexity for Phase 1.

## Decision
Keep JNI **thin and explicit**. Phase 1 exposes exactly:
`getEngineVersion()`, `getEngineName()`, `isInitialized()`, `initialize()`.
All live in `EngineBridge` (companion object). The JNI glue depends only on
`engine/core`. No `<android/*>` or Java types in `engine/`.

## Consequences
- Small, auditable bridge; easy to keep signatures in sync with `EngineBridge.kt`.
- Future rich interactions (scene graph, input events) extend this layer with
  explicit, marshalled calls or a shared memory/command queue — never by
  exposing raw pointers to Kotlin.
- The AI assistant (Section O) may read project files only with explicit user
  consent and never auto-applies generated code; this boundary is independent of
  JNI but recorded here for the "no upload without permission" rule.
