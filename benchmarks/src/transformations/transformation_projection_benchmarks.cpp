#include <genesis/transformations/transformations.hpp>
#include <genesis/transformations/conventions.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/utilities/constants.hpp>

#include <transformations/transformation_benchmark_registration.hpp>

#include <benchmark/benchmark.h>

#include <concepts>

using namespace genesis::math;

template<std::floating_point T, MatrixLayout Layout, Handedness Hand, ClipDepthRange Depth>
static void BM_Perspective(benchmark::State& state) {
    T fov_y = HALF_PI<T>;
    T aspect_ratio = T{16} / T{9};
    T near_plane = T{0.1};
    T far_plane = T{100};

    for (auto _ : state) {
        benchmark::DoNotOptimize(fov_y);
        benchmark::DoNotOptimize(aspect_ratio);
        benchmark::DoNotOptimize(near_plane);
        benchmark::DoNotOptimize(far_plane);

        auto result = perspective<Layout, Hand, Depth>(fov_y, aspect_ratio, near_plane, far_plane);
        benchmark::DoNotOptimize(result);
    }
}

template<std::floating_point T, MatrixLayout Layout, Handedness Hand, ClipDepthRange Depth>
static void BM_Orthographic(benchmark::State& state) {
    T left = T{-10};
    T right = T{10};
    T bottom = T{-5};
    T top = T{5};
    T near_plane = T{0.1};
    T far_plane = T{100};

    for (auto _ : state) {
        benchmark::DoNotOptimize(left);
        benchmark::DoNotOptimize(right);
        benchmark::DoNotOptimize(bottom);
        benchmark::DoNotOptimize(top);
        benchmark::DoNotOptimize(near_plane);
        benchmark::DoNotOptimize(far_plane);

        auto result = orthographic<Layout, Hand, Depth>(left, right, bottom, top, near_plane, far_plane);
        benchmark::DoNotOptimize(result);
    }
}

GENESIS_BENCHMARK_REGISTER_PROJECTION_TYPES(BM_Perspective);
GENESIS_BENCHMARK_REGISTER_PROJECTION_TYPES(BM_Orthographic);