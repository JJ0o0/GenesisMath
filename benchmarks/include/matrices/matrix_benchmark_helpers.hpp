#pragma once

#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>
#include <genesis/vectors/vector.hpp>

#include <vectors/vector_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

#include <cstddef>
#include <utility>

namespace genesis::math::benchmarks {
    template<typename M>
    constexpr M make_matrix(const std::size_t offset) noexcept {
        using value_type = typename M::value_type;

        M result{};
        for (std::size_t row = 0; row < M::rows(); row++) {
            value_type row_sum = value_type{0};

            for (std::size_t col = 0; col < M::cols(); col++) {
                const value_type value = static_cast<value_type>(offset + (value_type{2} * row) + col);

                if (row != col) {
                    row_sum += value;
                }

                result(row, col) = value;
            }

            if constexpr (M::rows() == M::cols()) {
                result(row, row) = row_sum + value_type{1};
            }
        }

        return result;
    }

    template<typename M>
    constexpr std::pair<M, M> make_matrix_pair() noexcept {
        return { make_matrix<M>(1), make_matrix<M>(4) };
    }

    template<typename M, typename Operation>
    void run_binary_matrix_benchmark(benchmark::State& state, Operation operation) {
        auto [a, b] = make_matrix_pair<M>();

        for (auto _ : state) {
            benchmark::DoNotOptimize(a);
            benchmark::DoNotOptimize(b);

            auto result = operation(a, b);
            benchmark::DoNotOptimize(result);
        }
    }

    template<typename M, typename Operation>
    void run_unary_matrix_benchmark(benchmark::State& state, Operation operation) {
        auto a = make_matrix<M>(1);

        for (auto _ : state) {
            benchmark::DoNotOptimize(a);

            auto result = operation(a);
            benchmark::DoNotOptimize(result);
        }
    }

    template<typename M, typename Operation>
    void run_matrix_vector_benchmark(benchmark::State& state, Operation operation) {
        using V = Vector<M::cols(), typename M::value_type>;

        auto matrix = make_matrix<M>(1);
        auto vector = make_vector<V>(4);

        for (auto _ : state) {
            benchmark::DoNotOptimize(matrix);
            benchmark::DoNotOptimize(vector);

            auto result = operation(matrix, vector);
            benchmark::DoNotOptimize(result);
        }
    }

    template<typename M, typename Operation>
    void run_scalar_matrix_benchmark(benchmark::State& state, Operation operation) {
        auto a = make_matrix<M>(1);
        auto scalar = typename M::value_type{2};

        for (auto _ : state) {
            benchmark::DoNotOptimize(a);
            benchmark::DoNotOptimize(scalar);

            auto result = operation(a, scalar);
            benchmark::DoNotOptimize(result);
        }
    }
}