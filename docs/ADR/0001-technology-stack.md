# ADR-0001 — Technology Stack & C++ Standard

**Status:** Accepted

## Context
We need a stable, Android-compatible stack that can grow for years. The engine
core is C++; the editor/app is Kotlin on Android. The standard and library
versions must be mutually compatible and available in the NDK.

## Options
1. **C++20 + Clang (NDK) / g++ (host).** Concepts, `std::span`, `constexpr`,
   `std::format` (C++20), strong type safety.
2. C++17 — safe but misses ergonomics we want long-term.
3. C++23 — not fully supported by all target NDK Clang versions yet.

## Decision
Adopt **C++20**, with a planned, staged path to C++23 once NDK Clang catches up.
Pin build tooling: CMake ≥ 3.22, Gradle 8.5, AGP 8.2.2, Kotlin 1.9.22,
NDK r25.2, minSdk 24 / targetSdk 34.

## Consequences
- Full modern-C++ ergonomics on both host and device.
- Upper bound: we cannot use C++23-only features until the NDK toolchain
  supports them everywhere we ship. Guard such code with feature tests.
- All third-party libs must be C++20-clean (Box2D, Lua are).
