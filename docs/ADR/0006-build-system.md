# ADR-0006 — Build System

**Status:** Accepted

## Context
We need one build for the portable C++ engine (host + NDK) and one for the
Android app (Gradle/AGP). They must share the same engine sources.

## Options
1. **CMake for the engine + Gradle/AGP `externalNativeBuild` for Android.**
   CMake builds `engine/core` as a static lib on host (for tests) and links it
   into `libnexgen_engine.so` on Android via the NDK toolchain.
2. Pure Gradle with a CMake subproject — fine, but host-only tests are awkward.
3. Pure CMake everywhere including the APK — not idiomatic for Android signing,
   packaging, and Play Store flows.

## Decision
- **Host/dev:** top-level `CMakeLists.txt` builds `engine/core` + `tests/`
  (CTest). Runs anywhere with a C++20 compiler — no Android SDK needed.
- **Android:** `settings.gradle.kts` + `build.gradle.kts` (AGP 8.2.2, Kotlin
  1.9.22) with `externalNativeBuild` pointing at
  `platform/android/jni/CMakeLists.txt`, which builds `libnexgen_engine.so`.
- Single source of engine truth: both CMake projects include `engine/core`.

## Consequences
- Fast host test loop independent of the heavy Android toolchain.
- Android build is standard and Android-Studio-compatible.
- Two CMake entry points to maintain (kept in sync by sharing `engine/core`).
