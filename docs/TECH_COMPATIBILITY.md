# Technology Compatibility Analysis

Goal: lock a *stable, mutually compatible* stack before writing code. Versions
below are the Phase-1 baseline; each is re-validated when a new module is added.

## 1. Core toolchain

| Component | Choice | Why | Android/NDK note |
|---|---|---|---|
| Language | **C++20** (path to C++23) | Modules, concepts, `std::span`, `constexpr` | NDK r25+ = Clang 14+ → full C++20 |
| Build (engine) | **CMake ≥ 3.22** | De-facto, first-class NDK support | AGP bundles CMake 3.22.1 |
| Build (app) | **Gradle 8.5** + **AGP 8.2.2** | Stable, JDK17, Kotlin 1.9 | Requires JDK 17 |
| Android | **minSdk 24 / target 34** | Broad reach, modern NDK, no 32-bit-only constraints | arm64-v8a + armeabi-v7a |

**Compatibility check:** AGP 8.2.2 requires Gradle ≥ 8.0 and Java 17. Kotlin
1.9.22 is supported by AGP 8.2. NDK r25.2 provides Clang 17-class toolchain with
full C++20. ✅ All aligned.

## 2. Graphics

| Item | Choice | Android compatibility |
|---|---|---|
| Primary backend | **OpenGL ES 3.0** | Universal on Android 4.3+ (API 18); we target 24+, guaranteed |
| Future backend | **Vulkan** | Android 7.0+ (API 24) — matches our minSdk |
| Shaders | GLSL ES 3.00 | Matches GLES 3.0 |
| Abstraction | `Renderer` interface | Backend chosen at runtime; Vulkan added behind same interface |

Risk: GLES 3.0 lacks some desktop conveniences; mitigated by the abstraction so
game code is backend-agnostic.

## 3. Physics — Box2D

- Box2D is pure C++ (no Android specifics), header-only-ish, Apache-2.0 licensed
  (verify at integration time — ADR-0002 flags license check).
- Wrapped behind `integrations/box2d` so the engine `physics` module depends on
  the wrapper, not Box2D directly.
- C++20 compatible; no STL conflicts expected.

## 4. Scripting — Lua

- **Lua 5.4** (MIT) embedded via `integrations/scripting`.
- Rationale and alternatives: see `ADR/0004-scripting-language.md`.
- Memory: Lua state per scene/world, bounded allocations — fits low-RAM devices.

## 5. UI / Editor (Kotlin/Android)

| Item | Choice | Notes |
|---|---|---|
| Language | Kotlin 1.9.22 | Official Android language |
| Base | Android Views (Phase 1) → Compose later | Views keep Phase-1 APK small & simple |
| Theming | Material / dark theme | Mobile-first, touch-friendly |

## 6. License compatibility matrix

| Library | License | Engine-compatible? |
|---|---|---|
| Own code | MIT | ✅ |
| Box2D | Apache-2.0 / MIT (verify) | ✅ (permissive) |
| Lua 5.4 | MIT | ✅ |
| AndroidX | Apache-2.0 | ✅ |
| OpenGL ES | Royalty-free Khronos | ✅ |

**Rule:** No GPL/AGPL dependency may enter the engine core (would impose
copyleft on consumers). All additions pass through `integrations/` with a
recorded license check (see CONTRIBUTING.md).

## 7. Known constraints in this sandbox

The CI/dev sandbox used to bootstrap the project has **no Android SDK/NDK**,
**no JDK**, and **no Gradle**. Therefore:

- The C++ engine core + host tests are built and verified here with
  `cmake`/`g++` (see `VERIFICATION.md`).
- The Android APK is **not** produced in-sandbox; it is built where the
  Android SDK/NDK exists (a developer machine, CI runner with Android, or a
  cloud Linux box). Instructions in `ANDROID_ENV.md`.
