# NexGen engine/input — keyboard, multi-touch, gamepad, remappable actions.
add_library(nexgen_input STATIC
    src/input_manager.cpp
)

add_library(nexgen::input ALIAS nexgen_input)

target_include_directories(nexgen_input PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_link_libraries(nexgen_input PUBLIC nexgen::core)
target_compile_features(nexgen_input PUBLIC cxx_std_20)
set_target_properties(nexgen_input PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    POSITION_INDEPENDENT_CODE ON
)
target_compile_options(nexgen_input PRIVATE -Wall -Wextra -Wpedantic)
