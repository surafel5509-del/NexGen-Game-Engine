# Phase 1 — Project Foundation (Implementation Plan)

**Objective (the first measurable milestone):**
> A working Android application that successfully communicates with the native
> C++ engine through JNI and displays the engine version.

---

## 1. Scope (in / out)

**In scope**
- Repository skeleton + monorepo structure (this repo).
- Build configuration: host CMake + Android Gradle/CMake.
- C++ engine core module: `Version` (SemVer), `Logger`, `Engine` lifecycle.
- JNI bridge (`EngineBridge` native methods).
- Minimal Kotlin app that displays the native engine version.
- Unit tests for the core, runnable on host.
- Documentation set (architecture, ADRs, env, verification).

**Out of scope (later phases)**
- Rendering, ECS, physics, animation, audio, particles, UI systems.
- The visual/code editor.
- Scripting, AI, plugins, export pipeline beyond the APK itself.

---

## 2. Deliverables mapped to the "First Task" list

| # | Requested deliverable | Where |
|---|---|---|
| 1 | Complete System Architecture | `docs/ARCHITECTURE.md` |
| 2 | Architecture Decision Records | `docs/ADR/*` |
| 3 | Module dependency diagram | `docs/MODULE_DEPENDENCIES.md` |
| 4 | Detailed repository structure | `docs/REPOSITORY_STRUCTURE.md` |
| 5 | Technology compatibility analysis | `docs/TECH_COMPATIBILITY.md` |
| 6 | Android dev environment instructions | `docs/ANDROID_ENV.md` |
| 7 | Phase 1 implementation plan | this file |
| 8 | Initial build configuration | `CMakeLists.txt`, `build.gradle.kts`, `platform/android/.../build.gradle.kts`, `platform/android/jni/CMakeLists.txt` |
| 9 | First Kotlin→C++ JNI example | `platform/android/jni/engine_jni.cpp` + `platform/android/app/.../EngineBridge.kt` |
| 10 | Automated verification instructions | `docs/VERIFICATION.md` + `scripts/` |

---

## 3. Implementation steps (done)

1. Scaffolded the monorepo directories.
2. `engine/core`:
   - `version.h/.cpp` — SemVer `Version` with parse/compare/format.
   - `logging.h/.cpp` — leveled logger, stderr on host, logcat on Android.
   - `engine.h/.cpp` — lifecycle state machine + version exposure.
   - `api.h` — `NEXGEN_API` export macro; `build_config.h` — platform detection.
3. Host CMake + tests; **verified: 51 checks pass on Linux**.
4. JNI bridge + Android app (Kotlin) + resources + manifest.
5. Gradle config (AGP 8.2.2, Kotlin 1.9.22, NDK r25.2, CMake 3.22.1).
6. Docs + scripts + LICENSE/CONTRIBUTING.

---

## 4. Acceptance criteria for the milestone

- [x] Host builds and all core unit tests pass.
- [x] JNI functions exist and match `EngineBridge.kt` signatures.
- [x] APK build wires `libnexgen_engine.so` via NDK CMake.
- [x] App displays the native version string.
- [ ] **On-device APK run** — pending Android SDK/NDK (see VERIFICATION.md §3).
      This final checkbox is closed on a machine with the Android toolchain.

---

## 5. Risks & mitigations

- **No in-sandbox Android toolchain** → we verify the C++ core host-side and
  document exact APK steps; the JNI surface is kept minimal/low-risk.
- **Gradle/AGP version drift** → pinned versions in `build.gradle.kts`; wrapper
  properties pin Gradle 8.5.
- **ABI coverage** → we target arm64-v8a + armeabi-v7a (the dominant Play Store
  ABIs); x86/x86_64 can be added for emulators later.
