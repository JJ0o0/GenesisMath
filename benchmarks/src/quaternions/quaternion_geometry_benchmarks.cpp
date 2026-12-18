#include <genesis/quaternions/quaternion.hpp>

#include <quaternions/quaternion_benchmark_registration.hpp>
#include <quaternions/quaternion_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<typename Q>
static void BM_QuaternionDot(benchmark::State& state) {
    run_binary_quaternion_benchmark<Q>(state, [](const Q& a, const Q& b) { return a.dot(b); });
}

template<typename Q>
static void BM_QuaternionMagnitudeSquared(benchmark::State& state) {
    run_unary_quaternion_benchmark<Q>(state, [](const Q& a) { return a.magnitude_squared(); });
}

template<typename Q>
static void BM_QuaternionMagnitude(benchmark::State& state) {
    run_unary_quaternion_benchmark<Q>(state, [](const Q& a) { return a.magnitude(); });
}

template<typename Q>
static void BM_QuaternionConjugated(benchmark::State& state) {
    run_unary_quaternion_benchmark<Q>(state, [](const Q& a) { return a.conjugated(); });
}

template<typename Q>
static void BM_QuaternionInverse(benchmark::State& state) {
    run_unary_quaternion_benchmark<Q>(state, [](const Q& a) { return a.inverse(); });
}

GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionDot);
GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionMagnitudeSquared);
GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionMagnitude);
GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionConjugated);
GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionInverse);