#pragma once

#include <genesis/transformations/conventions.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <benchmark/benchmark.h>

#define GENESIS_BENCHMARK_REGISTER_TRANSFORMATION_TYPES(function)                          \
        BENCHMARK_TEMPLATE(function, float, ::genesis::math::MatrixLayout::ColumnMajor);   \
        BENCHMARK_TEMPLATE(function, float, ::genesis::math::MatrixLayout::RowMajor);      \
        BENCHMARK_TEMPLATE(function, double, ::genesis::math::MatrixLayout::ColumnMajor);  \
        BENCHMARK_TEMPLATE(function, double, ::genesis::math::MatrixLayout::RowMajor)

#define GENESIS_BENCHMARK_REGISTER_VIEW_TYPE(function, hand)                                     \
        BENCHMARK_TEMPLATE(function, float, ::genesis::math::MatrixLayout::ColumnMajor, hand);   \
        BENCHMARK_TEMPLATE(function, float, ::genesis::math::MatrixLayout::RowMajor, hand);      \
        BENCHMARK_TEMPLATE(function, double, ::genesis::math::MatrixLayout::ColumnMajor, hand);  \
        BENCHMARK_TEMPLATE(function, double, ::genesis::math::MatrixLayout::RowMajor, hand)

#define GENESIS_BENCHMARK_REGISTER_VIEW_TYPES(function)                                           \
        GENESIS_BENCHMARK_REGISTER_VIEW_TYPE(function, ::genesis::math::Handedness::RightHanded); \
        GENESIS_BENCHMARK_REGISTER_VIEW_TYPE(function, ::genesis::math::Handedness::LeftHanded)

#define GENESIS_BENCHMARK_REGISTER_PROJECTION_TYPE(function, hand, depth)                               \
        BENCHMARK_TEMPLATE(function, float, ::genesis::math::MatrixLayout::ColumnMajor, hand, depth);   \
        BENCHMARK_TEMPLATE(function, float, ::genesis::math::MatrixLayout::RowMajor, hand, depth);      \
        BENCHMARK_TEMPLATE(function, double, ::genesis::math::MatrixLayout::ColumnMajor, hand, depth);  \
        BENCHMARK_TEMPLATE(function, double, ::genesis::math::MatrixLayout::RowMajor, hand, depth)

#define GENESIS_BENCHMARK_REGISTER_PROJECTION_TYPES(function)                                                                                              \
        GENESIS_BENCHMARK_REGISTER_PROJECTION_TYPE(function, ::genesis::math::Handedness::RightHanded, ::genesis::math::ClipDepthRange::ZeroToOne);        \
        GENESIS_BENCHMARK_REGISTER_PROJECTION_TYPE(function, ::genesis::math::Handedness::RightHanded, ::genesis::math::ClipDepthRange::NegativeOneToOne); \
        GENESIS_BENCHMARK_REGISTER_PROJECTION_TYPE(function, ::genesis::math::Handedness::LeftHanded, ::genesis::math::ClipDepthRange::ZeroToOne);         \
        GENESIS_BENCHMARK_REGISTER_PROJECTION_TYPE(function, ::genesis::math::Handedness::LeftHanded, ::genesis::math::ClipDepthRange::NegativeOneToOne)
