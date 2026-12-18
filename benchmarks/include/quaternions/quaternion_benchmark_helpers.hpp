#pragma once

#include <genesis/utilities/constants.hpp>
#include <genesis/vectors/vector.hpp>

#include <benchmark/benchmark.h>

#include <cstddef>
#include <utility>

namespace genesis::math::benchmarks {
    template<typename Q>
    constexpr Q make_quaternion(const std::size_t offset) noexcept {
        using value_type = typename Q::value_type;

        Q result {};
        for (std::size_t i = 0; i < Q::size(); i++) {
            result[i] = static_cast<value_type>(i + offset);
        }

        return result;
    }

    template<typename Q>
    constexpr std::pair<Q, Q> make_quaternion_pair() noexcept {
        return { make_quaternion<Q>(1), make_quaternion<Q>(4) };
    }

    template<typename Q>
    std::pair<Q, Q> make_unit_quaternion_pair() noexcept {
        using value_type = typename Q::value_type;

        return { 
            Q::from_axis_angle(Vector<3, value_type>{1, 0, 0}, HALF_PI<value_type>),
            Q::from_axis_angle(Vector<3, value_type>{0, 1, 0}, HALF_PI<value_type>)
        };
    }

    template<typename Q, typename Operation>
    void run_binary_quaternion_benchmark(benchmark::State& state, Operation operation) {
        auto [a, b] = make_quaternion_pair<Q>();

        for (auto _ : state) {
            benchmark::DoNotOptimize(a);
            benchmark::DoNotOptimize(b);

            auto result = operation(a, b);
            benchmark::DoNotOptimize(result);
        }
    }

    template<typename Q, typename Operation>
    void run_unary_quaternion_benchmark(benchmark::State& state, Operation operation) {
        auto a = make_quaternion<Q>(1);

        for (auto _ : state) {
            benchmark::DoNotOptimize(a);

            auto result = operation(a);
            benchmark::DoNotOptimize(result);
        }
    }

    template<typename Q, typename Operation>
    void run_scalar_quaternion_benchmark(benchmark::State& state, Operation operation) {
        using value_type = typename Q::value_type;

        auto a = make_quaternion<Q>(1);
        value_type scalar = value_type{2};

        for (auto _ : state) {
            benchmark::DoNotOptimize(a);
            benchmark::DoNotOptimize(scalar);

            auto result = operation(a, scalar);
            benchmark::DoNotOptimize(result);
        }
    }

    template<typename Q, typename Operation>
    void run_quaternion_interpolation_benchmark(benchmark::State& state, Operation operation) {
        using value_type = typename Q::value_type;

        auto [a, b] = make_unit_quaternion_pair<Q>();
        value_type t = value_type{0.35};

        for (auto _ : state) {
            benchmark::DoNotOptimize(a);
            benchmark::DoNotOptimize(b);
            benchmark::DoNotOptimize(t);

            auto result = operation(a, b, t);
            benchmark::DoNotOptimize(result);
        }
    }
}