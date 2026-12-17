#include <genesis/transformations/transformations.hpp>
#include <genesis/quaternions/quaternion.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector.hpp>

#include <matrices/matrix_helpers.hpp>

#include <gtest/gtest.h>

#include <stdexcept>
#include <numbers>

using namespace genesis::math;
using namespace genesis::math::tests;

TEST(RotationTest, Identity) {
    EXPECT_EQ(rotation(Quaternion<float>::identity()), Matrix4x4::identity());
}

TEST(RotationTest, RotationAroundZ) {
    const Matrix4x4 expected {
        0.0f, -1.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };

    const Vector3 axis { 0, 0, 1 };
    const float angle = std::numbers::pi_v<float> / 2.0f;

    const auto quaternion = Quaternion<float>::from_axis_angle(axis, angle);
    expect_matrix_near(rotation(quaternion), expected);
}

TEST(RotationTest, RowMajor) {
    const Matrix<4, 4, float, MatrixLayout::RowMajor> expected {
        0.0f, -1.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };

    const Vector3 axis { 0, 0, 1 };
    const float angle = std::numbers::pi_v<float> / 2.0f;

    const auto quaternion = Quaternion<float>::from_axis_angle(axis, angle);
    const auto result = rotation<MatrixLayout::RowMajor>(quaternion);

    EXPECT_EQ(result.layout(), MatrixLayout::RowMajor);
    expect_matrix_near(result, expected);
}

TEST(RotationTest, ZeroQuaternion) {
    EXPECT_THROW(rotation(Quaternion<float>{0, 0, 0, 0}), std::domain_error);
}