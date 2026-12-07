#!/usr/bin/env bash
# ===========================================================================
# Build (if needed) and run the NexGen engine unit tests via CTest.
# ===========================================================================
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${ROOT}/build"

if [ ! -f "${BUILD_DIR}/CMakeCache.txt" ]; then
    "${ROOT}/scripts/build_host.sh" Debug
fi

echo ">> Running tests..."
ctest --test-dir "${BUILD_DIR}" --output-on-failure
