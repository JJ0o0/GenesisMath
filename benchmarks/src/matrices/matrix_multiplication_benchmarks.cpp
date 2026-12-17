#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <matrices/matrix_benchmark_registration.hpp>
#include <matrices/matrix_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<typename M>
requires (M::rows() == M::cols())
static void BM_MatrixMultiplication(benchmark::State& state) {
    run_binary_matrix_benchmark<M>(state, [](const M& a, const M& b) { return a * b; });
}

template<typename M>
requires (
    M::rows() >= 2 && M::rows() <= 4
    && M::cols() >= 2 && M::cols() <= 4
)
static void BM_MatrixVectorMultiplication(benchmark::State& state) {
    run_matrix_vector_benchmark<M>(state, [](const M& matrix, const auto& vector) { return matrix * vector; });
}

GENESIS_BENCHMARK_REGISTER_MATRIX_TYPES(BM_MatrixMultiplication);
GENESIS_BENCHMARK_REGISTER_MATRIX_TYPES(BM_MatrixVectorMultiplication);