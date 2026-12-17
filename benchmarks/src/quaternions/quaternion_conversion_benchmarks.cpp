#include <genesis/quaternions/quaternion.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <quaternions/quaternion_benchmark_registration.hpp>
#include <quaternions/quaternion_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<typename Q, MatrixLayout Layout>
static void BM_QuaternionToMatrix3(benchmark::State& state) {
    auto quaternion = make_quaternion<Q>(1).normalized();
    
    for (auto _ : state) {
        benchmark::DoNotOptimize(quaternion);

        auto result = quaternion.template to_matrix3<Layout>();
        benchmark::DoNotOptimize(result);
    }
}

template<typename Q, MatrixLayout Layout>
static void BM_QuaternionToMatrix4(benchmark::State& state) {
    auto quaternion = make_quaternion<Q>(1).normalized();
    
    for (auto _ : state) {
        benchmark::DoNotOptimize(quaternion);

        auto result = quaternion.template to_matrix4<Layout>();
        benchmark::DoNotOptimize(result);
    }
}

template<typename Q, MatrixLayout Layout>
static void BM_QuaternionFromMatrix3(benchmark::State& state) {
    auto quaternion = make_quaternion<Q>(1).normalized();
    auto matrix = quaternion.template to_matrix3<Layout>();
    
    for (auto _ : state) {
        benchmark::DoNotOptimize(matrix);

        auto result = Q::from_matrix3(matrix);
        benchmark::DoNotOptimize(result);
    }
}

template<typename Q, MatrixLayout Layout>
static void BM_QuaternionFromMatrix4(benchmark::State& state) {
    auto quaternion = make_quaternion<Q>(1).normalized();
    auto matrix = quaternion.template to_matrix4<Layout>();
    
    for (auto _ : state) {
        benchmark::DoNotOptimize(matrix);

        auto result = Q::from_matrix4(matrix);
        benchmark::DoNotOptimize(result);
    }
}

GENESIS_BENCHMARK_REGISTER_QUATERNION_LAYOUTS(BM_QuaternionToMatrix3);
GENESIS_BENCHMARK_REGISTER_QUATERNION_LAYOUTS(BM_QuaternionToMatrix4);
GENESIS_BENCHMARK_REGISTER_QUATERNION_LAYOUTS(BM_QuaternionFromMatrix3);
GENESIS_BENCHMARK_REGISTER_QUATERNION_LAYOUTS(BM_QuaternionFromMatrix4);