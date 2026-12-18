#include <genesis/quaternions/quaternion.hpp>

#include <quaternions/quaternion_benchmark_registration.hpp>
#include <quaternions/quaternion_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<typename Q>
static void BM_QuaternionLerp(benchmark::State& state) {
    run_quaternion_interpolation_benchmark<Q>(state, [](const Q& a, const Q& b, const auto& t) { return a.lerp(b, t); });
}

template<typename Q>
static void BM_QuaternionNlerp(benchmark::State& state) {
    run_quaternion_interpolation_benchmark<Q>(state, [](const Q& a, const Q& b, const auto& t) { return a.nlerp(b, t); });
}

template<typename Q>
static void BM_QuaternionSlerp(benchmark::State& state) {
    run_quaternion_interpolation_benchmark<Q>(state, [](const Q& a, const Q& b, const auto& t) { return a.slerp(b, t); });
}

GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionLerp);
GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionNlerp);
GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionSlerp);