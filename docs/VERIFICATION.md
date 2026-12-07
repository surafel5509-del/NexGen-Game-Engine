# Automated Verification Instructions

"Never claim that code works unless it has actually been built or tested."
This document records exactly what is verified, where, and how to reproduce it.

---

## 1. What was verified in this sandbox (Linux, C++20, CMake 4.5.1, g++ 12.2)

| Check | Command | Result |
|---|---|---|
| Configure host build | `cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug` | ✅ success |
| Compile engine + tests | `cmake --build build -j` | ✅ success |
| Unit tests (CTest) | `ctest --test-dir build --output-on-failure` | ✅ **51 checks, 0 failures** |
| Engine version | `Engine::current()` → `0.1.0-alpha` | ✅ |
| Version parsing/ordering | SemVer tests | ✅ |
| Engine lifecycle | initialize→Running, shutdown→Shutdown | ✅ |
| JNI source compiles? | **Not built here** (no `<jni.h>`/NDK) | ⚠️ see §3 |

Reproduce:
```bash
./scripts/build_host.sh Debug
./scripts/test_host.sh
```

---

## 2. Test inventory (Phase 1)

- `tests/unit/core/version_test.cpp`
  - `version_current_is_semver` — current() shape & string form.
  - `version_ordering` — SemVer precedence incl. pre-release & build-metadata rules.
  - `version_parse_valid` — round-trip of `1.2.3`, `2.0.0-rc.1+build.5`, `10.20.30`.
  - `version_parse_invalid` — rejects ``, `1.2`, `a.b.c`, `1.2.3.4`, `1.2.x`, `001.2.3`.
- `tests/unit/core/engine_test.cpp`
  - `engine_initialize_transitions_to_running`
  - `engine_initialize_is_idempotent`
  - `engine_version_matches_current`

All use the dependency-free harness in `tests/test_framework.h`.

---

## 3. What is NOT verifiable in this sandbox (honest status)

The following are **written and reviewed** but **not compiled/run here** because
the sandbox has no JDK, Android SDK, or NDK:

- `platform/android/jni/engine_jni.cpp` (needs `<jni.h>` from NDK).
- `platform/android/app/...` Kotlin sources (needs Kotlin/AGP).
- The produced APK and on-device JNI call.

These are verified on a machine with the Android toolchain via
`scripts/build_android.sh debug` + `adb install` (see `ANDROID_ENV.md`). The JNI
function signatures in `engine_jni.cpp` are kept minimal and strictly matched to
`EngineBridge.kt`, which is the standard, low-risk JNI pattern.

---

## 4. Future verification gates (per roadmap)

Each later phase adds:
- Unit tests per module (registered in `tests/unit/<module>/`).
- Integration tests for: JNI comms, rendering init (headless/swiftshader), scene
  load, entity create, physics step, resource load, project serialization.
- CI: host tests on every push; Android APK build on tagged/release builds.

---

## 5. Manual smoke test (Android)

1. Build debug APK (§4 of ANDROID_ENV.md).
2. `adb install -r .../app-debug.apk`
3. Open the app → confirm it shows `NextGen 2D Engine` and `Version 0.1.0-alpha (running)`.
4. Tap **Refresh** → version text updates (engine re-initialized via JNI).
