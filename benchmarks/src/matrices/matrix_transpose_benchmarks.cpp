#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <matrices/matrix_benchmark_registration.hpp>
#include <matrices/matrix_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<typename M>
static void BM_MatrixTransposed(benchmark::State& state) {
    run_unary_matrix_benchmark<M>(state, [](const M& a) { return a.transposed(); });
}

template<typename M>
requires (M::rows() == M::cols())
static void BM_MatrixTranspose(benchmark::State& state) {
    auto original = make_matrix<M>(1);
    
    for (auto _ : state) {
        benchmark::DoNotOptimize(original);

        auto a = original;
        a.transpose();
        benchmark::DoNotOptimize(a);
    }
}

template<typename M>
requires (M::rows() == M::cols())
static void BM_MatrixTransposeInPlace(benchmark::State& state) {
    auto a = make_matrix<M>(1);
    
    for (auto _ : state) {
        benchmark::DoNotOptimize(a);

        a.transpose();
        benchmark::DoNotOptimize(a);
    }
}

GENESIS_BENCHMARK_REGISTER_MATRIX_TYPES(BM_MatrixTransposed);
GENESIS_BENCHMARK_REGISTER_MATRIX_TYPES(BM_MatrixTranspose);
GENESIS_BENCHMARK_REGISTER_MATRIX_TYPES(BM_MatrixTransposeInPlace);