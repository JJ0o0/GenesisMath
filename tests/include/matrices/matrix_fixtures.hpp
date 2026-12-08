#pragma once

#include <gtest/gtest.h>
#include <genesis/matrices/matrix.hpp>
#include <genesis/matrices/matrix_layout.hpp>

namespace genesis::math::tests {

    using MatrixTypes = testing::Types<
        Matrix<1, 1>,
        Matrix2x2, Matrix3x3, Matrix4x4,
        Matrix<2, 3>,
        Matrix<2, 3, float, MatrixLayout::RowMajor>,
        Matrix<3, 2>,
        Matrix<3, 2, float, MatrixLayout::RowMajor>,
        Matrix<1, 4>,
        Matrix<4, 1, float, MatrixLayout::RowMajor>,
        Matrix<3, 3, double, MatrixLayout::RowMajor>,
        Matrix<2, 2, int>
    >;

    using SquareMatrixTypes = testing::Types<
        Matrix<1, 1>,
        Matrix2x2, Matrix3x3, Matrix4x4,
        Matrix<5, 5>,
        Matrix<3, 3, float, MatrixLayout::RowMajor>,
        Matrix<3, 3, double>,
        Matrix<2, 2, int>,
        Matrix<2, 2, unsigned int>
    >;

    using FloatingPointMatrixTypes = testing::Types<
        Matrix<2, 2, float>,
        Matrix<2, 2, double>,
        Matrix<2, 2, long double>
    >;

    template<typename T> class MatrixAccessTest : public testing::Test {};
    template<typename T> class MatrixConstructionTest : public testing::Test {};
    template<typename T> class MatrixIdentityTest : public testing::Test {};
    template<typename T> class MatrixEqualityTest : public testing::Test {};
    template<typename T> class MatrixAdditiveTest : public testing::Test {};
    template<typename T> class MatrixScalarTest : public testing::Test {};
    template<typename T> class MatrixTransposeTest : public testing::Test {};
    template<typename T> class SquareMatrixTest : public testing::Test {};
    template<typename T> class MatrixFloatingPointTest : public testing::Test {};
}
