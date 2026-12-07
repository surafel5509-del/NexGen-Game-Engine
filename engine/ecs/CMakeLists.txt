# NexGen engine/ecs — header-only Entity Component System.
# Exposes include dirs; links core (for math). No compiled sources yet.
add_library(nexgen_ecs INTERFACE)
add_library(nexgen::ecs ALIAS nexgen_ecs)

target_include_directories(nexgen_ecs INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_link_libraries(nexgen_ecs INTERFACE nexgen::core)
