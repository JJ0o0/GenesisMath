#include <genesis/vectors/vector_traits.hpp>
#include <genesis/vectors/vector.hpp>

#include <vectors/vector_benchmark_registration.hpp>
#include <vectors/vector_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<VectorLike V>
static void BM_VectorMultiplication(benchmark::State& state) {
    run_binary_vector_benchmark<V>(state, [](const V& a, const V& b) { return a * b; });
}

template<VectorLike V>
static void BM_VectorDivision(benchmark::State& state) {
    run_binary_vector_benchmark<V>(state, [](const V& a, const V& b) { return a / b; });
}

GENESIS_BENCHMARK_REGISTER_VECTOR_TYPES(BM_VectorMultiplication);
GENESIS_BENCHMARK_REGISTER_VECTOR_TYPES(BM_VectorDivision);