#include <genesis/utilities/approx_equal.hpp>

#include <utilities/utility_benchmark_registration.hpp>
#include <utilities/utility_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

#include <concepts>
#include <limits>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<std::floating_point T>
static void BM_ApproxEqual(benchmark::State& state) {
    run_utility_benchmark(state, [](const auto& a, const auto& b) { return approx_equal(a, b); }, T{1}, T{1} + std::numeric_limits<T>::epsilon());
}

GENESIS_BENCHMARK_REGISTER_UTILITY_TYPES(BM_ApproxEqual);