#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <gtest/gtest.h>

#include <limits>

using namespace genesis::math;
using MatrixAssertionTypes = testing::Types<Matrix<1, 1>, Matrix4x4, Matrix<2, 3>, Matrix<2, 3, float, MatrixLayout::RowMajor>>;

template<typename T>
class MatrixDeathTest : public testing::Test {};

TYPED_TEST_SUITE(MatrixDeathTest, MatrixAssertionTypes);

TYPED_TEST(MatrixDeathTest, OutOfRangeAccess) {
    TypeParam matrix;
    EXPECT_DEATH(matrix(TypeParam::rows(), 0), ".*");
    EXPECT_DEATH(matrix(0, TypeParam::cols()), ".*");
    EXPECT_DEATH(matrix(TypeParam::rows(), TypeParam::cols()), ".*");
}

TYPED_TEST(MatrixDeathTest, ConstOutOfRangeAccess) {
    const TypeParam matrix;
    EXPECT_DEATH(matrix(TypeParam::rows(), 0), ".*");
    EXPECT_DEATH(matrix(0, TypeParam::cols()), ".*");
    EXPECT_DEATH(matrix(TypeParam::rows(), TypeParam::cols()), ".*");
}

TEST(MatrixIntegralDeathTest, DivisionByZero) {
    Matrix<2, 2, int> matrix {
        2, 4,
        6, 8
    };

    EXPECT_DEATH(matrix / 0, ".*");
    EXPECT_DEATH(matrix /= 0, ".*");
}

TEST(MatrixIntegralDeathTest, DivisionOverflow) {
    constexpr int min = std::numeric_limits<int>::min();

    Matrix<2, 2, int> matrix {
        2, 4,
        min, 8
    };

    EXPECT_DEATH(matrix / -1, ".*");
    EXPECT_DEATH(matrix /= -1, ".*");
}