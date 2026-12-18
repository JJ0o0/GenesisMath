#pragma once

#include <genesis/vectors/vector2.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector4.hpp>

#include <benchmark/benchmark.h>

#define GENESIS_BENCHMARK_REGISTER_VECTOR_TYPES(function) \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Vector2);       \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Vector2d);      \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Vector2i);      \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Vector3);       \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Vector3d);      \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Vector3i);      \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Vector4);       \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Vector4d);      \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Vector4i)
