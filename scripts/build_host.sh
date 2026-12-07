#!/usr/bin/env bash
# ===========================================================================
# Build the NexGen engine core + tests on a desktop host (Linux/macOS/Windows).
# No Android SDK/NDK required.  Used for fast local verification.
# ===========================================================================
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${ROOT}/build"
BUILD_TYPE="${1:-Debug}"

echo ">> Configuring (${BUILD_TYPE})..."
cmake -S "${ROOT}" -B "${BUILD_DIR}" -DCMAKE_BUILD_TYPE="${BUILD_TYPE}"

echo ">> Building..."
cmake --build "${BUILD_DIR}" -j"$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)"

echo ">> Build complete: ${BUILD_DIR}"
