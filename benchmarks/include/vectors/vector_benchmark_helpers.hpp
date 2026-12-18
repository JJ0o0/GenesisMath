#pragma once

#include <genesis/vectors/vector_traits.hpp>

#include <benchmark/benchmark.h>

#include <cstddef>
#include <utility>

namespace genesis::math::benchmarks {
    template<VectorLike V>
    constexpr V make_vector(const std::size_t offset) noexcept {
        using value_type = typename V::value_type;

        V result {};
        for (std::size_t i = 0; i < V::size(); i++) {
            result[i] = static_cast<value_type>(i + offset);
        }

        return result;
    }

    template<VectorLike V>
    constexpr std::pair<V, V> make_vector_pair() noexcept {
        return { make_vector<V>(1), make_vector<V>(4) };
    }

    template<VectorLike V, typename Operation>
    void run_binary_vector_benchmark(benchmark::State& state, Operation operation) {
        auto [a, b] = make_vector_pair<V>();

        for (auto _ : state) {
            benchmark::DoNotOptimize(a);
            benchmark::DoNotOptimize(b);

            auto result = operation(a, b);
            benchmark::DoNotOptimize(result);
        }
    }

    template<VectorLike V, typename Operation>
    void run_scalar_vector_benchmark(benchmark::State& state, Operation operation) {
        using value_type = typename V::value_type;

        auto a = make_vector<V>(1);
        value_type scalar = value_type{2};

        for (auto _ : state) {
            benchmark::DoNotOptimize(a);
            benchmark::DoNotOptimize(scalar);

            auto result = operation(a, scalar);
            benchmark::DoNotOptimize(result);
        }
    }

    template<VectorLike V, typename Operation>
    void run_unary_vector_benchmark(benchmark::State& state, Operation operation) {
        auto a = make_vector<V>(1);
        for (auto _ : state) {
            benchmark::DoNotOptimize(a);

            auto result = operation(a);
            benchmark::DoNotOptimize(result);
        }
    }
}