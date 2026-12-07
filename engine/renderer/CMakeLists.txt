# NexGen engine/renderer — backend-agnostic rendering module.
#
# Always builds the Software (CPU) backend + managers + batching.  The OpenGL ES
# 3.0 backend (gles_renderer.cpp) is added ONLY when NEXGEN_ENABLE_GLES is set,
# which the Android NDK CMake build does (it provides <GLES3/gl3.h>).  On a host
# without GLES dev packages this stays OFF, so the module builds & tests cleanly.

add_library(nexgen_renderer STATIC
    src/texture_manager.cpp
    src/shader_manager.cpp
    src/renderer_factory.cpp
    src/headless/software_renderer.cpp
)

add_library(nexgen::renderer ALIAS nexgen_renderer)

target_include_directories(nexgen_renderer PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_link_libraries(nexgen_renderer PUBLIC nexgen::core)
target_compile_features(nexgen_renderer PUBLIC cxx_std_20)
set_target_properties(nexgen_renderer PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    POSITION_INDEPENDENT_CODE ON
)

if(MSVC)
    target_compile_options(nexgen_renderer PRIVATE /W4)
else()
    target_compile_options(nexgen_renderer PRIVATE -Wall -Wextra -Wpedantic)
endif()

option(NEXGEN_ENABLE_GLES "Build the OpenGL ES 3.0 renderer backend" OFF)
if(NEXGEN_ENABLE_GLES)
    target_sources(nexgen_renderer PRIVATE src/gles/gles_renderer.cpp)
    target_compile_definitions(nexgen_renderer PUBLIC NEXGEN_ENABLE_GLES)
endif()
