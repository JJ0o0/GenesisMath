#include <genesis/transformations/transformations.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/utilities/constants.hpp>
#include <genesis/vectors/vector.hpp>

#include <transformations/transformation_benchmark_registration.hpp>
#include <transformations/transformation_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

#include <concepts>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<std::floating_point T, MatrixLayout Layout>
static void BM_TransformPoint(benchmark::State& state) {
    auto matrix = make_transformation_matrix<T, Layout>();
    Vector<3, T> vector { T{4}, T{5}, T{6} };
    run_binary_transformation_benchmark(state, matrix, vector, [](const auto& a, const auto& b) { return transform_point<Layout>(a, b); });
}

template<std::floating_point T, MatrixLayout Layout>
static void BM_TransformDirection(benchmark::State& state) {
    auto matrix = make_transformation_matrix<T, Layout>();
    Vector<3, T> vector { T{1}, T{2}, T{3} };
    run_binary_transformation_benchmark(state, matrix, vector, [](const auto& a, const auto& b) { return transform_direction<Layout>(a, b); });
}

template<std::floating_point T, MatrixLayout Layout>
static void BM_TransformNormal(benchmark::State& state) {
    auto matrix = make_transformation_matrix<T, Layout>();
    Vector<3, T> vector { T{0}, T{1}, T{0} };
    run_binary_transformation_benchmark(state, matrix, vector, [](const auto& a, const auto& b) { return transform_normal<Layout>(a, b); });
}

template<std::floating_point T, MatrixLayout Layout>
static void BM_ProjectPoint(benchmark::State& state) {
    auto matrix = perspective<Layout>(
        HALF_PI<T>,
        T{16} / T{9},
        T{1},
        T{100}
    );

    Vector<3, T> vector { T{2}, T{1}, T{-5} };
    run_binary_transformation_benchmark(state, matrix, vector, [](const auto& a, const auto& b) { return project_point(a, b); });
}

GENESIS_BENCHMARK_REGISTER_TRANSFORMATION_TYPES(BM_TransformPoint);
GENESIS_BENCHMARK_REGISTER_TRANSFORMATION_TYPES(BM_TransformDirection);
GENESIS_BENCHMARK_REGISTER_TRANSFORMATION_TYPES(BM_TransformNormal);
GENESIS_BENCHMARK_REGISTER_TRANSFORMATION_TYPES(BM_ProjectPoint);