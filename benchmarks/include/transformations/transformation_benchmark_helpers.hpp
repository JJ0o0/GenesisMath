#pragma once

#include <genesis/transformations/transformations.hpp>
#include <genesis/quaternions/quaternion.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>
#include <genesis/vectors/vector.hpp>

#include <quaternions/quaternion_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

#include <concepts>

namespace genesis::math::benchmarks {
    template<std::floating_point T>
    TrsComponents<T> make_trs_components() {
        return TrsComponents<T>{
            Vector<3, T>{ T{1}, T{2}, T{3} },
            make_quaternion<Quaternion<T>>(1).normalized(),
            Vector<3, T>{ T{2}, T{3}, T{4} }
        };
    }

    template<std::floating_point T, MatrixLayout Layout>
    Matrix<4, 4, T, Layout> make_transformation_matrix() {
        auto generated = make_trs_components<T>();
        return trs<Layout>(generated.position, generated.orientation, generated.scale);
    }

    template<typename Input, typename Operation>
    void run_unary_transformation_benchmark(benchmark::State& state, Input input, Operation operation) {
        for (auto _ : state) {
            benchmark::DoNotOptimize(input);

            auto result = operation(input);
            benchmark::DoNotOptimize(result);
        }
    }

    template<typename A, typename B, typename Operation>
    void run_binary_transformation_benchmark(benchmark::State& state, A a, B b, Operation operation) {
        for (auto _ : state) {
            benchmark::DoNotOptimize(a);
            benchmark::DoNotOptimize(b);

            auto result = operation(a, b);
            benchmark::DoNotOptimize(result);
        }
    }
}