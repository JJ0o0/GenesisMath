#include <genesis/transformations/transformations.hpp>
#include <genesis/quaternions/quaternion.hpp>
#include <genesis/utilities/constants.hpp>
#include <genesis/vectors/vector3.hpp>

#include <vectors/vector_helpers.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;
using namespace genesis::math::tests;

TEST(TransformNormalTest, Identity) {
    const auto result = transform_normal(Matrix4x4::identity(), Vector3{0, 1, 0});
    ASSERT_TRUE(result.has_value());
    expect_vector3(*result, Vector3{0, 1, 0});
}

TEST(TransformNormalTest, IgnoresTranslation) {
    const auto result = transform_normal(translation(Vector3{5, -3, 2}), Vector3{1, 2, 3});
    ASSERT_TRUE(result.has_value());
    expect_vector3(*result, Vector3{1, 2, 3});
}

TEST(TransformNormalTest, UniformScale) {
    const auto result = transform_normal(scaling(Vector3{2, 2, 2}), Vector3{0, 1, 0});
    ASSERT_TRUE(result.has_value());
    expect_vector3(*result, Vector3{0, 0.5f, 0});
}

TEST(TransformNormalTest, NonUniformScale) {
    const auto result = transform_normal(scaling(Vector3{2, 4, 8}), Vector3{1, 1, 1});
    ASSERT_TRUE(result.has_value());
    expect_vector3(*result, Vector3{0.5f, 0.25f, 0.125f});
    EXPECT_FALSE(transform_normal(scaling(Vector3{1, 0, 1}), Vector3{0, 1, 0}).has_value());
}

TEST(TransformNormalTest, RotationAndNonUniformScale) {
    const auto matrix = trs(
        Vector3{2, -3, 5},
        Quaternion<float>::from_axis_angle(Vector3{0, 0, 1}, HALF_PI<float>),
        Vector3{2, 4, 8}
    );

    const auto result = transform_normal(matrix, Vector3{1, 1, 0});
    ASSERT_TRUE(result.has_value());
    expect_vector3(*result, Vector3{-0.25f, 0.5f, 0.0f});
}

TEST(TransformNormalTest, RowMajor) {
    const auto result = transform_normal(scaling<MatrixLayout::RowMajor>(Vector3{2, 4, 8}), Vector3{1, 1, 1});
    ASSERT_TRUE(result.has_value());
    expect_vector3(*result, Vector3{0.5f, 0.25f, 0.125f});
}