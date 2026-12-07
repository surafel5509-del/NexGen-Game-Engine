# ===========================================================================
# NexGen 2D Engine — top-level build (HOST / development configuration)
# ---------------------------------------------------------------------------
# This CMake project builds and tests the engine on a desktop Linux/macOS/Windows
# host so that the core can be verified WITHOUT the Android SDK/NDK.  The Android
# build is driven separately by Gradle's externalNativeBuild, which invokes
# platform/android/jni/CMakeLists.txt.  Both share engine/core.
#
# Configure & build:
#     cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
#     cmake --build build
#     ctest --test-dir build --output-on-failure
# ===========================================================================
cmake_minimum_required(VERSION 3.20)

project(NexGen2D
    VERSION 0.1.0
    DESCRIPTION "NextGen 2D Game Engine — Android-first, modular, C++20"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

option(NEXGEN_BUILD_TESTS "Build unit/integration tests" ON)

# --- Engine modules ---------------------------------------------------------
add_subdirectory(engine/core)
add_subdirectory(engine/renderer)
add_subdirectory(engine/ecs)
add_subdirectory(engine/serialization)
add_subdirectory(engine/scene)
add_subdirectory(engine/input)

# --- Tests ------------------------------------------------------------------
if(NEXGEN_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
