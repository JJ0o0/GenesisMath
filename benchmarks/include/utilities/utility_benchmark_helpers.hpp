#pragma once

#include <benchmark/benchmark.h>

namespace genesis::math::benchmarks {
    template<typename Operation, typename... Args>
    void run_utility_benchmark(benchmark::State& state, Operation operation, Args... args) {
        for (auto _ : state) {
            (benchmark::DoNotOptimize(args), ...);

            auto result = operation(args...);
            benchmark::DoNotOptimize(result);
        }
    }
}