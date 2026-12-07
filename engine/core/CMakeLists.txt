# NexGen engine/core — the only compiled module in Phase 1.
#
# Builds a STATIC library on the host (for unit tests) and is consumed by the
# Android JNI build (which links it into the shared libnexgen_engine).
# Public headers live under include/, so consumers write:
#     #include "nexgen/core/version.h"

add_library(nexgen_core STATIC
    src/version.cpp
    src/logging.cpp
    src/engine.cpp
    src/loop/clock.cpp
    src/loop/game_loop.cpp
)

add_library(nexgen::core ALIAS nexgen_core)

target_include_directories(nexgen_core PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_features(nexgen_core PUBLIC cxx_std_20)
target_compile_definitions(nexgen_core PRIVATE NEXGEN_CORE_BUILD)
set_target_properties(nexgen_core PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    POSITION_INDEPENDENT_CODE ON
)

if(MSVC)
    target_compile_options(nexgen_core PRIVATE /W4)
else()
    target_compile_options(nexgen_core PRIVATE -Wall -Wextra -Wpedantic)
endif()
