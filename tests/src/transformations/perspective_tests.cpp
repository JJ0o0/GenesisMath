#include <genesis/transformations/transformations.hpp>
#include <genesis/vectors/vector3.hpp>

#include <vectors/vector_helpers.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;
using namespace genesis::math::tests;

TEST(PerspectiveTest, RightHandedZeroToOne) {
    const auto matrix = perspective<MatrixLayout::ColumnMajor, Handedness::RightHanded, ClipDepthRange::ZeroToOne>(std::numbers::pi_v<float> / 2, 2.0f, 1.0f, 9.0f);
    
    const auto near_point = project_point(matrix, Vector3{0, 0, -1});
    const auto far_point = project_point(matrix, Vector3{0, 0, -9});
    ASSERT_TRUE(near_point.has_value());
    ASSERT_TRUE(far_point.has_value());
    
    expect_vector3(*near_point, Vector3{0, 0, 0});
    expect_vector3(*far_point, Vector3{0, 0, 1});
}

TEST(PerspectiveTest, RightHandedNegativeOneToOne) {
    const auto matrix = perspective<MatrixLayout::ColumnMajor, Handedness::RightHanded, ClipDepthRange::NegativeOneToOne>(std::numbers::pi_v<float> / 2, 2.0f, 1.0f, 9.0f);
    
    const auto near_point = project_point(matrix, Vector3{0, 0, -1});
    const auto far_point = project_point(matrix, Vector3{0, 0, -9});
    ASSERT_TRUE(near_point.has_value());
    ASSERT_TRUE(far_point.has_value());
    
    expect_vector3(*near_point, Vector3{0, 0, -1});
    expect_vector3(*far_point, Vector3{0, 0, 1});
}

TEST(PerspectiveTest, LeftHandedZeroToOne) {
    const auto matrix = perspective<MatrixLayout::ColumnMajor, Handedness::LeftHanded, ClipDepthRange::ZeroToOne>(std::numbers::pi_v<float> / 2, 2.0f, 1.0f, 9.0f);
    
    const auto near_point = project_point(matrix, Vector3{0, 0, 1});
    const auto far_point = project_point(matrix, Vector3{0, 0, 9});
    ASSERT_TRUE(near_point.has_value());
    ASSERT_TRUE(far_point.has_value());
    
    expect_vector3(*near_point, Vector3{0, 0, 0});
    expect_vector3(*far_point, Vector3{0, 0, 1});
}

TEST(PerspectiveTest, LeftHandedNegativeOneToOne) {
    const auto matrix = perspective<MatrixLayout::ColumnMajor, Handedness::LeftHanded, ClipDepthRange::NegativeOneToOne>(std::numbers::pi_v<float> / 2, 2.0f, 1.0f, 9.0f);
    
    const auto near_point = project_point(matrix, Vector3{0, 0, 1});
    const auto far_point = project_point(matrix, Vector3{0, 0, 9});
    ASSERT_TRUE(near_point.has_value());
    ASSERT_TRUE(far_point.has_value());
    
    expect_vector3(*near_point, Vector3{0, 0, -1});
    expect_vector3(*far_point, Vector3{0, 0, 1});
}

TEST(PerspectiveTest, RowMajor) {
    const auto matrix = perspective<MatrixLayout::RowMajor>(std::numbers::pi_v<float> / 2, 2.0f, 1.0f, 9.0f);
    
    const auto result = project_point(matrix, Vector3{2, 1, -1});
    ASSERT_TRUE(result.has_value());
    expect_vector3(*result, Vector3{1, 1, 0});
}

TEST(PerspectiveTest, InvalidFov) {
    EXPECT_THROW(perspective(0.0f, 1.0f, 1.0f, 9.0f), std::domain_error);
}

TEST(PerspectiveTest, InvalidAspect) {
    EXPECT_THROW(perspective(1.0f, 0.0f, 1.0f, 9.0f), std::domain_error);
}

TEST(PerspectiveTest, InvalidNear) {
    EXPECT_THROW(perspective(1.0f, 1.0f, 0.0f, 9.0f), std::domain_error);
}

TEST(PerspectiveTest, InvalidFar) {
    EXPECT_THROW(perspective(1.0f, 1.0f, 2.0f, 1.0f), std::domain_error);
    EXPECT_THROW(perspective(1.0f, std::numeric_limits<float>::infinity(), 1.0f, 9.0f), std::domain_error);
}