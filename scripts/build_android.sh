#!/usr/bin/env bash
# ===========================================================================
# Build the Android app + native engine (APK).
#
# REQUIRES on the machine running this:
#   - Android SDK  (set ANDROID_HOME or sdk.dir in local.properties)
#   - Android NDK 25.2.x (AGP downloads it automatically if not present)
#   - Gradle (or the wrapper: ./gradlew)
#
# This is the script that actually generates the first working APK that
# communicates with the native C++ engine through JNI.
#
# Usage:
#   scripts/build_android.sh debug      # debug APK
#   scripts/build_android.sh release    # release APK (needs signing config)
# ===========================================================================
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "${ROOT}"

FLAVOR="${1:-debug}"

if command -v gradlew >/dev/null 2>&1; then
    GRADLE="./gradlew"
elif command -v gradle >/dev/null 2>&1; then
    GRADLE="gradle"
else
    echo "ERROR: Gradle not found. Install Gradle or run from Android Studio." >&2
    exit 1
fi

echo ">> Assembling ${FLAVOR} APK..."
"${GRADLE}" ":app:assemble${FLAVOR^}"

echo ">> APK at: platform/android/app/build/outputs/apk/${FLAVOR}/"
