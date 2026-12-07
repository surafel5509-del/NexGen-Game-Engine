# Host unit-test executable.  Links the engine core and registers all
# test_*.cpp files found under tests/unit.
file(GLOB_RECURSE NEXGEN_TEST_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/unit/*_test.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
)

add_executable(nexgen_tests ${NEXGEN_TEST_SOURCES})
target_link_libraries(nexgen_tests PRIVATE nexgen::core nexgen::renderer
                                         nexgen::ecs nexgen::serialization
                                         nexgen::scene nexgen::input)
target_include_directories(nexgen_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

add_test(NAME nexgen_core_tests COMMAND nexgen_tests)
