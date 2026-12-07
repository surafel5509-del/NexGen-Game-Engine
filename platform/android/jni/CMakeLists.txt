# ===========================================================================
# NexGen 2D Engine — Android native build (invoked by Gradle externalNativeBuild)
# ---------------------------------------------------------------------------
# Produces libnexgen_engine.so, linking the shared engine core with the JNI
# glue.  This is a SEPARATE CMake project from the host build at the repo root;
# Gradle invokes it with the Android NDK toolchain, so <jni.h> is on the path.
# ===========================================================================
cmake_minimum_required(VERSION 3.22)

project(nexgen_engine_jni
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Path: platform/android/jni -> repo root -> engine/core
add_subdirectory(../../../engine/core ${CMAKE_CURRENT_BINARY_DIR}/core_build)

add_library(nexgen_engine SHARED
    engine_jni.cpp
)

target_link_libraries(nexgen_engine PRIVATE nexgen::core)
target_compile_options(nexgen_engine PRIVATE -Wall -Wextra)
