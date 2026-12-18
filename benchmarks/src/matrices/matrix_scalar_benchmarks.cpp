#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <matrices/matrix_benchmark_registration.hpp>
#include <matrices/matrix_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<typename M>
static void BM_MatrixScalarMultiplication(benchmark::State& state) {
    run_scalar_matrix_benchmark<M>(state, [](const M& a, const auto& scalar) { return a * scalar; });
}

template<typename M>
static void BM_MatrixScalarDivision(benchmark::State& state) {
    run_scalar_matrix_benchmark<M>(state, [](const M& a, const auto& scalar) { return a / scalar; });
}

GENESIS_BENCHMARK_REGISTER_MATRIX_TYPES(BM_MatrixScalarMultiplication);
GENESIS_BENCHMARK_REGISTER_MATRIX_TYPES(BM_MatrixScalarDivision);