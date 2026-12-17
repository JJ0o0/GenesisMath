#pragma once

#include <genesis/quaternions/quaternion.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <benchmark/benchmark.h>

#define GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(function)                \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Quaternion<float>);    \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Quaternion<double>)

#define GENESIS_BENCHMARK_REGISTER_QUATERNION_LAYOUTS(function)                                                              \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Quaternion<float>, ::genesis::math::MatrixLayout::ColumnMajor);        \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Quaternion<float>, ::genesis::math::MatrixLayout::RowMajor);           \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Quaternion<double>, ::genesis::math::MatrixLayout::ColumnMajor);       \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Quaternion<double>, ::genesis::math::MatrixLayout::RowMajor)
