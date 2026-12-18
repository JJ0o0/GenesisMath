#include <genesis/quaternions/quaternion.hpp>

#include <quaternions/quaternion_benchmark_registration.hpp>
#include <quaternions/quaternion_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<typename Q>
static void BM_QuaternionAddition(benchmark::State& state) {
    run_binary_quaternion_benchmark<Q>(state, [](const Q& a, const Q& b) { return a + b; });
}

template<typename Q>
static void BM_QuaternionSubtraction(benchmark::State& state) {
    run_binary_quaternion_benchmark<Q>(state, [](const Q& a, const Q& b) { return a - b; });
}

template<typename Q>
static void BM_QuaternionMultiplication(benchmark::State& state) {
    run_binary_quaternion_benchmark<Q>(state, [](const Q& a, const Q& b) { return a * b; });
}

template<typename Q>
static void BM_QuaternionScalarMultiplication(benchmark::State& state) {
    run_scalar_quaternion_benchmark<Q>(state, [](const Q& a, const auto& scalar) { return a * scalar; });
}

template<typename Q>
static void BM_QuaternionScalarDivision(benchmark::State& state) {
    run_scalar_quaternion_benchmark<Q>(state, [](const Q& a, const auto& scalar) { return a / scalar; });
}

template<typename Q>
static void BM_QuaternionNegation(benchmark::State& state) {
    run_unary_quaternion_benchmark<Q>(state, [](const Q& a) { return -a; });
}

GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionAddition);
GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionSubtraction);
GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionMultiplication);
GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionScalarMultiplication);
GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionScalarDivision);
GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionNegation);