#include <genesis/quaternions/quaternion.hpp>

#include <quaternions/quaternion_benchmark_registration.hpp>
#include <quaternions/quaternion_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<typename Q>
static void BM_QuaternionNormalized(benchmark::State& state) {
    run_unary_quaternion_benchmark<Q>(state, [](const Q& a) { return a.normalized(); });
}

template<typename Q>
static void BM_QuaternionNormalize(benchmark::State& state) {
    auto original = make_quaternion<Q>(1);
    
    for (auto _ : state) {
        benchmark::DoNotOptimize(original);

        auto a = original;
        a.normalize();
        benchmark::DoNotOptimize(a);
    }
}

GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionNormalized);
GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionNormalize);