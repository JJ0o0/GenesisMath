#include <genesis/utilities/scalar.hpp>

#include <utilities/utility_benchmark_registration.hpp>
#include <utilities/utility_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

#include <concepts>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<std::floating_point T>
static void BM_Saturate(benchmark::State& state) {
    run_utility_benchmark(state, [](const auto& a) { return saturate(a); }, T{1.5});
}

GENESIS_BENCHMARK_REGISTER_UTILITY_TYPES(BM_Saturate);