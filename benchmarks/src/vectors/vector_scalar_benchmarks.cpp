#include <genesis/vectors/vector_traits.hpp>
#include <genesis/vectors/vector.hpp>

#include <vectors/vector_benchmark_registration.hpp>
#include <vectors/vector_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<VectorLike V>
static void BM_VectorScalarMultiplication(benchmark::State& state) {
    run_scalar_vector_benchmark<V>(state, [](const V& a, const typename V::value_type& scalar) { return a * scalar; });
}

template<VectorLike V>
static void BM_VectorScalarDivision(benchmark::State& state) {
    run_scalar_vector_benchmark<V>(state, [](const V& a, const typename V::value_type& scalar) { return a / scalar; });
}

GENESIS_BENCHMARK_REGISTER_VECTOR_TYPES(BM_VectorScalarMultiplication);
GENESIS_BENCHMARK_REGISTER_VECTOR_TYPES(BM_VectorScalarDivision);