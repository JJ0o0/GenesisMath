#include <genesis/transformations/transformations.hpp>
#include <genesis/transformations/conventions.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/vectors/vector.hpp>

#include <transformations/transformation_benchmark_registration.hpp>
#include <transformations/transformation_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

#include <concepts>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<std::floating_point T, MatrixLayout Layout, Handedness Hand>
static void BM_LookAt(benchmark::State& state) {
    Vector<3, T> eye { T{3}, T{4}, T{5} };
    Vector<3, T> target { T{0}, T{0}, T{0} };
    Vector<3, T> up { T{0}, T{1}, T{0} };

    for (auto _ : state) {
        benchmark::DoNotOptimize(eye);
        benchmark::DoNotOptimize(target);
        benchmark::DoNotOptimize(up);

        auto result = look_at<Layout, Hand>(eye, target, up);
        benchmark::DoNotOptimize(result);
    }
}

GENESIS_BENCHMARK_REGISTER_VIEW_TYPES(BM_LookAt);