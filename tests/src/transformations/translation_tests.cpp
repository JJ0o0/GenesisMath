#include <genesis/transformations/transformations.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;

TEST(TranslationTest, Identity) {
    EXPECT_EQ(translation(Vector3{0, 0, 0}), (Matrix4x4::identity()));
}

TEST(TranslationTest, TranslationComponents) {
    const Matrix4x4 expected {
        1.0f, 0.0f, 0.0f, 2.0f,
        0.0f, 1.0f, 0.0f, -3.0f,
        0.0f, 0.0f, 1.0f, 5.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };

    EXPECT_EQ(translation(Vector3 { 2.0f, -3.0f, 5.0f }), expected);
}

TEST(TranslationTest, RowMajor) {
    const Matrix<4, 4, float, MatrixLayout::RowMajor> expected {
        1.0f, 0.0f, 0.0f, 2.0f,
        0.0f, 1.0f, 0.0f, -3.0f,
        0.0f, 0.0f, 1.0f, 5.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };

    EXPECT_EQ(translation<MatrixLayout::RowMajor>(Vector3 { 2.0f, -3.0f, 5.0f }), expected);
}

TEST(TranslationTest, DoubleComponents) {
    const Matrix<4, 4, double> expected {
        1.0, 0.0, 0.0, 1.123456789,
        0.0, 1.0, 0.0, -2.987654321,
        0.0, 0.0, 1.0, 3.141592653589793,
        0.0, 0.0, 0.0, 1.0
    };

    EXPECT_EQ((translation(Vector3d { 1.123456789, -2.987654321, 3.141592653589793 })), expected);
}