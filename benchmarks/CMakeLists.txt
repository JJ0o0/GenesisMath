# ORGANIZED BY OPERATION ORDER
add_executable(GenesisMathBenchmarks
    "src/vectors/vector_additive_benchmarks.cpp"
    "src/vectors/vector_componentwise_benchmarks.cpp"
    "src/vectors/vector_scalar_benchmarks.cpp"
    "src/vectors/vector_geometry_benchmark.cpp"
    "src/vectors/vector_normalization_benchmarks.cpp"

    "src/matrices/matrix_additive_benchmarks.cpp"
    "src/matrices/matrix_multiplication_benchmarks.cpp"
    "src/matrices/matrix_scalar_benchmarks.cpp"
    "src/matrices/matrix_transpose_benchmarks.cpp"
    "src/matrices/matrix_algorithms_benchmarks.cpp"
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