# Android-First Development Environment

The engine is *Android-first*: the primary authoring device is a phone. This
guide explains how to build, run, and verify the engine from an Android phone or
any Linux/macOS/Windows machine, without assuming Android Studio desktop.

Every command below is explained. Run commands in a terminal (Termux on phone,
or your cloud/desktop shell).

---

## 1. What you need (one-time)

| Tool | Why | Phone-friendly install |
|---|---|---|
| **Git** | Clone / push the repo | `pkg install git` (Termux) |
| **CMake ≥ 3.22** | Build the C++ engine | `pkg install cmake` (Termux) |
| **Clang/NDK toolchain** | Cross-compile C++ for Android | via Android SDK/NDK below |
| **Android SDK + NDK r25.2** | Build the APK & native lib | `pkg install android-sdk` + `sdkmanager` |
| **Gradle 8.5** (or wrapper) | Orchestrate the Android build | `pkg install gradle` or use `./gradlew` |
| **Java 17 (JDK)** | Required by AGP 8.2 | `pkg install openjdk-17` (Termux) |
| **adb** | Install/run the APK on the phone | part of platform-tools |

> On a phone using Termux, `termux-setup-storage` first to access shared storage.

---

## 2. Configure the SDK location

Set the environment variable (persist it in `~/.bashrc` / `~/.profile`):

```bash
export ANDROID_HOME="$HOME/android-sdk"      # or wherever sdkmanager installed it
export ANDROID_NDK_HOME="$ANDROID_HOME/ndk/25.2.9519659"
export PATH="$PATH:$ANDROID_HOME/platform-tools"   # for adb
```

Alternatively, create `local.properties` at the repo root:
```properties
sdk.dir=/data/data/com.termux/files/home/android-sdk
```
(`local.properties` is git-ignored — never commit your local path.)

---

## 3. Build the host engine (no Android needed)

Fast feedback loop, runs anywhere with a C++20 compiler:

```bash
./scripts/build_host.sh Debug     # configure + compile engine core + tests
./scripts/test_host.sh            # run CTest (prints checks/pass-fail)
```

---

## 4. Build the Android APK (the Phase-1 milestone)

```bash
./scripts/build_android.sh debug
```

What this does, step by step:
1. `gradle :app:assembleDebug` configures the Android project.
2. Gradle's `externalNativeBuild` runs the NDK CMake
   (`platform/android/jni/CMakeLists.txt`) → compiles `engine/core` + `engine_jni.cpp`
   → links **libnexgen_engine.so** for `arm64-v8a` and `armeabi-v7a`.
3. Kotlin sources compile → `EngineBridge` + `MainActivity`.
4. APK is packaged at
   `platform/android/app/build/outputs/apk/debug/app-debug.apk`.

Release build (needs a signing config in `build.gradle.kts`):
```bash
./scripts/build_android.sh release
```

---

## 5. Install & run on the phone

```bash
adb install -r platform/android/app/build/outputs/apk/debug/app-debug.apk
adb shell am start -n com.nexgen.engine/.ui.MainActivity
```

The app shows the engine name and native version (e.g. `0.1.0-alpha`), proving
the Kotlin→C++ JNI bridge works.

To watch native logs:
```bash
adb logcat -s NexGen EngineBridge
```

---

## 6. Cloud Linux development (no phone compile power)

You can do all compilation on a cloud Linux box and only use the phone for
`adb install` over the network (`adb connect <cloud-ip>:5555`). The repo,
build scripts, and Gradle files are identical; only `ANDROID_HOME` differs.

---

## 7. Phone UI ergonomics

- Use Termux with a Bluetooth keyboard or a split keyboard for longer edits.
- Keep `cmake --build` jobs limited on low-RAM devices: pass `-j2`.
- Prefer `build_host.sh` for iteration; only build the APK when testing JNI/UI.
