# NexGen engine/scene — scene graph, hierarchy, serialization.
add_library(nexgen_scene STATIC
    src/scene.cpp
)

add_library(nexgen::scene ALIAS nexgen_scene)

target_include_directories(nexgen_scene PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_link_libraries(nexgen_scene PUBLIC nexgen::core nexgen::ecs nexgen::serialization)
target_compile_features(nexgen_scene PUBLIC cxx_std_20)
set_target_properties(nexgen_scene PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    POSITION_INDEPENDENT_CODE ON
)
target_compile_options(nexgen_scene PRIVATE -Wall -Wextra -Wpedantic)
