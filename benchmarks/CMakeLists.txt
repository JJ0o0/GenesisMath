# ORGANIZED BY OPERATION ORDER
add_executable(GenesisMathBenchmarks
    "src/vectors/vector_additive_benchmarks.cpp"
    "src/vectors/vector_componentwise_benchmarks.cpp"
    "src/vectors/vector_scalar_benchmarks.cpp"
    "src/vectors/vector_geometry_benchmarks.cpp"
    "src/vectors/vector_normalization_benchmarks.cpp"

    "src/matrices/matrix_additive_benchmarks.cpp"
    "src/matrices/matrix_multiplication_benchmarks.cpp"
    "src/matrices/matrix_scalar_benchmarks.cpp"
    "src/matrices/matrix_transpose_benchmarks.cpp"
    "src/matrices/matrix_algorithms_benchmarks.cpp"

    "src/quaternions/quaternion_arithmetic_benchmarks.cpp"
    "src/quaternions/quaternion_geometry_benchmarks.cpp"
    "src/quaternions/quaternion_rotation_benchmarks.cpp"
    "src/quaternions/quaternion_normalization_benchmarks.cpp"
    "src/quaternions/quaternion_interpolation_benchmarks.cpp"
    "src/quaternions/quaternion_conversion_benchmarks.cpp"

    "src/transformations/transformation_construction_benchmarks.cpp"
    "src/transformations/transformation_application_benchmarks.cpp"
    "src/transformations/transformation_view_benchmarks.cpp"
    "src/transformations/transformation_projection_benchmarks.cpp"

    "src/utilities/utility_angles_benchmarks.cpp"
    "src/utilities/utility_approx_equal_benchmarks.cpp"
    "src/utilities/utility_geometry_benchmarks.cpp"
    "src/utilities/utility_interpolation_benchmarks.cpp"
    "src/utilities/utility_scalar_benchmarks.cpp"
)

target_link_libraries(GenesisMathBenchmarks
    PRIVATE
        benchmark::benchmark_main
        genesis::math
)

target_include_directories(GenesisMathBenchmarks
    PRIVATE
        include
)