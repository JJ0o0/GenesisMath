#include <genesis/transformations/transformations.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/vectors/vector.hpp>

#include <transformations/transformation_benchmark_registration.hpp>
#include <transformations/transformation_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

#include <concepts>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<std::floating_point T, MatrixLayout Layout>
static void BM_Translation(benchmark::State& state) {
    auto components = make_trs_components<T>();
    run_unary_transformation_benchmark(state, components.position, [](const auto& a) { return translation<Layout>(a); });
}

template<std::floating_point T, MatrixLayout Layout>
static void BM_Scaling(benchmark::State& state) {
    auto components = make_trs_components<T>();
    run_unary_transformation_benchmark(state, components.scale, [](const auto& a) { return scaling<Layout>(a); });
}

template<std::floating_point T, MatrixLayout Layout>
static void BM_Rotation(benchmark::State& state) {
    auto components = make_trs_components<T>();
    run_unary_transformation_benchmark(state, components.orientation, [](const auto& a) { return rotation<Layout>(a); });
}

template<std::floating_point T, MatrixLayout Layout>
static void BM_Trs(benchmark::State& state) {
    auto components = make_trs_components<T>();
    run_unary_transformation_benchmark(state, components, [](const auto& a) { return trs<Layout>(a.position, a.orientation, a.scale); });
}

template<std::floating_point T, MatrixLayout Layout>
static void BM_DecomposeTrs(benchmark::State& state) {
    auto matrix = make_transformation_matrix<T, Layout>();
    run_unary_transformation_benchmark(state, matrix, [](const auto& a) { return decompose_trs<Layout>(a); });
}

GENESIS_BENCHMARK_REGISTER_TRANSFORMATION_TYPES(BM_Translation);
GENESIS_BENCHMARK_REGISTER_TRANSFORMATION_TYPES(BM_Scaling);
GENESIS_BENCHMARK_REGISTER_TRANSFORMATION_TYPES(BM_Rotation);
GENESIS_BENCHMARK_REGISTER_TRANSFORMATION_TYPES(BM_Trs);
GENESIS_BENCHMARK_REGISTER_TRANSFORMATION_TYPES(BM_DecomposeTrs);