#pragma once

#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <benchmark/benchmark.h>

#define GENESIS_BENCHMARK_REGISTER_MATRIX_TYPE(function, type)                                                               \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Matrix<2, 2, type, ::genesis::math::MatrixLayout::ColumnMajor>);       \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Matrix<2, 2, type, ::genesis::math::MatrixLayout::RowMajor>);          \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Matrix<3, 3, type, ::genesis::math::MatrixLayout::ColumnMajor>);       \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Matrix<3, 3, type, ::genesis::math::MatrixLayout::RowMajor>);          \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Matrix<4, 4, type, ::genesis::math::MatrixLayout::ColumnMajor>);       \
        BENCHMARK_TEMPLATE(function, ::genesis::math::Matrix<4, 4, type, ::genesis::math::MatrixLayout::RowMajor>)

#define GENESIS_BENCHMARK_REGISTER_MATRIX_TYPES(function)               \
        GENESIS_BENCHMARK_REGISTER_MATRIX_TYPE(function, float);        \
        GENESIS_BENCHMARK_REGISTER_MATRIX_TYPE(function, double);       \
        GENESIS_BENCHMARK_REGISTER_MATRIX_TYPE(function, int)
