#include <genesis/utilities/interpolation.hpp>

#include <utilities/utility_benchmark_registration.hpp>
#include <utilities/utility_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

#include <concepts>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<std::floating_point T>
static void BM_InverseLerp(benchmark::State& state) {
    run_utility_benchmark(
        state, 
        [](const auto& a, const auto& b, const auto& v) { return inverse_lerp(a, b, v); }, 
        T{10}, T{20}, T{13}
    );
}

template<std::floating_point T>
static void BM_Remap(benchmark::State& state) {
    run_utility_benchmark(
        state, 
        [](const auto& v, const auto& fmi, const auto& fma, const auto& tmi, const auto& tma) { return remap(v, fmi, fma, tmi, tma); }, 
        T{35}, T{0}, T{100}, T{0}, T{1}
    );
}

template<std::floating_point T>
static void BM_Smoothstep(benchmark::State& state) {
    run_utility_benchmark(
        state, 
        [](const auto& a, const auto& b, const auto& v) { return smoothstep(a, b, v); }, 
        T{0}, T{1}, T{0.35}
    );
}

template<std::floating_point T>
static void BM_Smootherstep(benchmark::State& state) {
    run_utility_benchmark(
        state, 
        [](const auto& a, const auto& b, const auto& v) { return smootherstep(a, b, v); }, 
        T{0}, T{1}, T{0.35}
    );
}

GENESIS_BENCHMARK_REGISTER_UTILITY_TYPES(BM_InverseLerp);
GENESIS_BENCHMARK_REGISTER_UTILITY_TYPES(BM_Remap);
GENESIS_BENCHMARK_REGISTER_UTILITY_TYPES(BM_Smoothstep);
GENESIS_BENCHMARK_REGISTER_UTILITY_TYPES(BM_Smootherstep);