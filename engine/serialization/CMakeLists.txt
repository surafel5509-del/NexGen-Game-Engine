# NexGen engine/serialization — JSON reader/writer used by scene & project files.
add_library(nexgen_serialization STATIC
    src/json.cpp
)

add_library(nexgen::serialization ALIAS nexgen_serialization)

target_include_directories(nexgen_serialization PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_link_libraries(nexgen_serialization PUBLIC nexgen::core)
target_compile_features(nexgen_serialization PUBLIC cxx_std_20)
set_target_properties(nexgen_serialization PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    POSITION_INDEPENDENT_CODE ON
)
target_compile_options(nexgen_serialization PRIVATE -Wall -Wextra -Wpedantic)
