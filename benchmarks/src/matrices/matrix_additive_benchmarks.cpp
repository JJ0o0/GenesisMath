#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <matrices/matrix_benchmark_registration.hpp>
#include <matrices/matrix_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<typename M>
static void BM_MatrixAddition(benchmark::State& state) {
    run_binary_matrix_benchmark<M>(state, [](const M& a, const M& b) { return a + b; });
}

template<typename M>
static void BM_MatrixSubtraction(benchmark::State& state) {
    run_binary_matrix_benchmark<M>(state, [](const M& a, const M& b) { return a - b; });
}

GENESIS_BENCHMARK_REGISTER_MATRIX_TYPES(BM_MatrixAddition);
GENESIS_BENCHMARK_REGISTER_MATRIX_TYPES(BM_MatrixSubtraction);