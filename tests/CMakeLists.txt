include(GoogleTest)

add_executable(GenesisMathTests
    "src/vector_tests.cpp"
    "src/vector3_tests.cpp"
    "src/concepts/numeric_tests.cpp"
)

target_link_libraries(GenesisMathTests
    GTest::gtest_main
    GTest::gmock
    genesis::math
)

target_include_directories(GenesisMathTests
    PRIVATE
        include
)

gtest_discover_tests(GenesisMathTests)