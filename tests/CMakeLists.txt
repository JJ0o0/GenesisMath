include(GoogleTest)

add_executable(GenesisMathTests
    "src/vectors/vector_tests.cpp"
    "src/vectors/vector3_tests.cpp"

    "src/matrices/matrix_const_correctness_tests.cpp"
    "src/matrices/matrix_constraints_tests.cpp"
    "src/matrices/matrix_assertion_tests.cpp"
    "src/matrices/matrix_constexpr_tests.cpp"
    "src/matrices/matrix_metadata_tests.cpp"
    "src/matrices/matrix_tests.cpp"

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