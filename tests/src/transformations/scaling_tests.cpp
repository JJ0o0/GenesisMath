#include <genesis/transformations/transformations.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;

TEST(ScalingTest, Identity) {
    EXPECT_EQ(scaling(Vector3{1, 1, 1}), Matrix4x4::identity());
}

TEST(ScalingTest, NonUniformScaling) {
    const Matrix4x4 expected {
        2.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 3.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 4.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };

    EXPECT_EQ(scaling(Vector3{2, 3, 4}), expected);
}

TEST(ScalingTest, ZeroScaling) {
    const Matrix4x4 expected {
        0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };

    EXPECT_EQ(scaling(Vector3{0, 0, 0}), expected);
}

TEST(ScalingTest, NegativeScaling) {
    const Matrix4x4 expected {
        -2.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 3.0f, 0.0f, 0.0f,
        0.0f, 0.0f, -4.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };

    EXPECT_EQ(scaling(Vector3{-2, 3, -4}), expected);
}

TEST(ScalingTest, RowMajor) {
    const Matrix<4, 4, float, MatrixLayout::RowMajor> expected {
        2.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 3.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 4.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };

    EXPECT_EQ(scaling<MatrixLayout::RowMajor>(Vector3{2, 3, 4}), expected);
}