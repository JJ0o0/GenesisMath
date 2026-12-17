include(GoogleTest)

add_executable(GenesisMathTests
    "src/vectors/vector_special_cases_tests.cpp"
    "src/vectors/vector_normalization_tests.cpp"
    "src/vectors/vector_constraints_tests.cpp"
    "src/vectors/vector_arithmetic_tests.cpp"
    "src/vectors/vector_constexpr_tests.cpp"
    "src/vectors/vector_integral_tests.cpp"
    "src/vectors/vector_equality_tests.cpp"
    "src/vectors/vector_geometry_tests.cpp"
    "src/vectors/vector_access_tests.cpp"
    "src/vectors/vector3_tests.cpp"

    "src/matrices/matrix_vector_multiplication_tests.cpp"
    "src/matrices/matrix_const_correctness_tests.cpp"
    "src/matrices/matrix_multiplication_tests.cpp"
    "src/matrices/matrix_constructor_tests.cpp"
    "src/matrices/matrix_constraints_tests.cpp"
    "src/matrices/matrix_determinant_tests.cpp"
    "src/matrices/matrix_assertion_tests.cpp"
    "src/matrices/matrix_constexpr_tests.cpp"
    "src/matrices/matrix_transpose_tests.cpp"
    "src/matrices/matrix_metadata_tests.cpp"
    "src/matrices/matrix_identity_tests.cpp"
    "src/matrices/matrix_equality_tests.cpp"
    "src/matrices/matrix_additive_tests.cpp"
    "src/matrices/matrix_inverse_tests.cpp"
    "src/matrices/matrix_access_tests.cpp"
    "src/matrices/matrix_scalar_tests.cpp"
    "src/matrices/matrix_trace_tests.cpp"

    "src/quaternions/quaternion_normalization_tests.cpp"
    "src/quaternions/quaternion_interpolation_tests.cpp"
    "src/quaternions/quaternion_constexpr_tests.cpp"
    "src/quaternions/quaternion_constraints_tests.cpp"
    "src/quaternions/quaternion_constructor_tests.cpp"
    "src/quaternions/quaternion_conversion_tests.cpp"
    "src/quaternions/quaternion_arithmetic_tests.cpp"
    "src/quaternions/quaternion_rotation_tests.cpp"
    "src/quaternions/quaternion_geometry_tests.cpp"
    "src/quaternions/quaternion_hamilton_tests.cpp"
    "src/quaternions/quaternion_equality_tests.cpp"
    "src/quaternions/quaternion_inverse_tests.cpp"
    "src/quaternions/quaternion_access_tests.cpp"

    "src/transformations/transformation_constraints_tests.cpp"
    "src/transformations/transformation_constexpr_tests.cpp"
    "src/transformations/transform_direction_tests.cpp"
    "src/transformations/transform_normal_tests.cpp"
    "src/transformations/transform_point_tests.cpp"
    "src/transformations/decompose_trs_tests.cpp"
    "src/transformations/project_point_tests.cpp"
    "src/transformations/orthographic_tests.cpp"
    "src/transformations/perspective_tests.cpp"
    "src/transformations/translation_tests.cpp"
    "src/transformations/rotation_tests.cpp"
    "src/transformations/scaling_tests.cpp"
    "src/transformations/look_at_tests.cpp"
    "src/transformations/trs_tests.cpp"

    "src/concepts/numeric_tests.cpp"

    "src/utilities/utilities_constraints_tests.cpp"
    "src/utilities/utilities_constexpr_tests.cpp"
    "src/utilities/constants_constexpr_tests.cpp"
    "src/utilities/interpolation_tests.cpp"
    "src/utilities/approx_equal_tests.cpp"
    "src/utilities/geometry_tests.cpp"
    "src/utilities/angles_tests.cpp"
    "src/utilities/scalar_tests.cpp"
)

target_link_libraries(GenesisMathTests
    PRIVATE
        GTest::gtest_main
        GTest::gmock
        genesis::math
)

target_include_directories(GenesisMathTests
    PRIVATE
        include
)

if(MSVC)
    target_compile_options(GenesisMathTests PRIVATE
        /W4 /permissive- /bigobj
    )
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(GenesisMathTests PRIVATE
        -Wall -Wextra
    )
endif()

gtest_discover_tests(GenesisMathTests)
