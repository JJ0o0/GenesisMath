#include <genesis/utilities/constants.hpp>
#include <genesis/utilities/angles.hpp>

#include <utilities/utility_benchmark_registration.hpp>
#include <utilities/utility_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

#include <concepts>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<std::floating_point T>
static void BM_DegreesToRadians(benchmark::State& state) {
    run_utility_benchmark(state, [](const auto& a) { return degrees_to_radians(a); }, T{135});
}

template<std::floating_point T>
static void BM_RadiansToDegrees(benchmark::State& state) {
    run_utility_benchmark(state, [](const auto& a) { return radians_to_degrees(a); }, HALF_PI<T>);
}

template<std::floating_point T>
static void BM_WrapAngle(benchmark::State& state) {
    run_utility_benchmark(state, [](const auto& a) { return wrap_angle(a); }, PI<T> * T{3.5});
}

GENESIS_BENCHMARK_REGISTER_UTILITY_TYPES(BM_DegreesToRadians);
GENESIS_BENCHMARK_REGISTER_UTILITY_TYPES(BM_RadiansToDegrees);
GENESIS_BENCHMARK_REGISTER_UTILITY_TYPES(BM_WrapAngle);