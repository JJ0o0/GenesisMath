#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <matrices/matrix_benchmark_registration.hpp>
#include <matrices/matrix_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

#include <type_traits>
#include <concepts>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<typename M>
requires (M::rows() == M::cols())
static void BM_MatrixTrace(benchmark::State& state) {
    run_unary_matrix_benchmark<M>(state, [](const M& a) { return a.trace(); });
}

template<typename M>
requires (M::rows() == M::cols() && std::is_signed_v<typename M::value_type>)
static void BM_MatrixDeterminant(benchmark::State& state) {
    run_unary_matrix_benchmark<M>(state, [](const M& a) { return a.determinant(); });
}

template<typename M>
requires (M::rows() == M::cols() && std::floating_point<typename M::value_type>)
static void BM_MatrixInverse(benchmark::State& state) {
    run_unary_matrix_benchmark<M>(state, [](const M& a) { return a.inverse(); });
}

GENESIS_BENCHMARK_REGISTER_MATRIX_TYPES(BM_MatrixTrace);
GENESIS_BENCHMARK_REGISTER_MATRIX_TYPES(BM_MatrixDeterminant);

GENESIS_BENCHMARK_REGISTER_MATRIX_TYPE(BM_MatrixInverse, float);
GENESIS_BENCHMARK_REGISTER_MATRIX_TYPE(BM_MatrixInverse, double);