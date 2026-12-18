#pragma once

#include <genesis/vectors/vector2.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector4.hpp>

#include <benchmark/benchmark.h>

#define GENESIS_BENCHMARK_REGISTER_UTILITY_TYPES(function) \
        BENCHMARK_TEMPLATE(function, float);               \
        BENCHMARK_TEMPLATE(function, double)
