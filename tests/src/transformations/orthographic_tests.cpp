#include <genesis/transformations/transformations.hpp>
#include <genesis/vectors/vector3.hpp>

#include <vectors/vector_helpers.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;
using namespace genesis::math::tests;

TEST(OrthographicTest, RightHandedZeroToOne) {
    const auto matrix = orthographic<MatrixLayout::ColumnMajor, Handedness::RightHanded, ClipDepthRange::ZeroToOne>(-2.0f, 2.0f, -1.0f, 1.0f, 1.0f, 9.0f);
    
    const auto near_point = project_point(matrix, Vector3{0, 0, -1});
    const auto far_point = project_point(matrix, Vector3{0, 0, -9});
    ASSERT_TRUE(near_point.has_value());
    ASSERT_TRUE(far_point.has_value());

    expect_vector3(*near_point, Vector3{0, 0, 0});
    expect_vector3(*far_point, Vector3{0, 0, 1});
}

TEST(OrthographicTest, RightHandedNegativeOneToOne) {
    const auto matrix = orthographic<MatrixLayout::ColumnMajor, Handedness::RightHanded, ClipDepthRange::NegativeOneToOne>(-2.0f, 2.0f, -1.0f, 1.0f, 1.0f, 9.0f);
    
    const auto near_point = project_point(matrix, Vector3{0, 0, -1});
    const auto far_point = project_point(matrix, Vector3{0, 0, -9});
    ASSERT_TRUE(near_point.has_value());
    ASSERT_TRUE(far_point.has_value());

    expect_vector3(*near_point, Vector3{0, 0, -1});
    expect_vector3(*far_point, Vector3{0, 0, 1});
}

TEST(OrthographicTest, LeftHandedZeroToOne) {
    const auto matrix = orthographic<MatrixLayout::ColumnMajor, Handedness::LeftHanded, ClipDepthRange::ZeroToOne>(-2.0f, 2.0f, -1.0f, 1.0f, 1.0f, 9.0f);
    
    const auto near_point = project_point(matrix, Vector3{0, 0, 1});
    const auto far_point = project_point(matrix, Vector3{0, 0, 9});
    ASSERT_TRUE(near_point.has_value());
    ASSERT_TRUE(far_point.has_value());
    
    expect_vector3(*near_point, Vector3{0, 0, 0});
    expect_vector3(*far_point, Vector3{0, 0, 1});
}

TEST(OrthographicTest, LeftHandedNegativeOneToOne) {
    const auto matrix = orthographic<MatrixLayout::ColumnMajor, Handedness::LeftHanded, ClipDepthRange::NegativeOneToOne>(-2.0f, 2.0f, -1.0f, 1.0f, 1.0f, 9.0f);
    
    const auto near_point = project_point(matrix, Vector3{0, 0, 1});
    const auto far_point = project_point(matrix, Vector3{0, 0, 9});
    ASSERT_TRUE(near_point.has_value());
    ASSERT_TRUE(far_point.has_value());
    
    expect_vector3(*near_point, Vector3{0, 0, -1});
    expect_vector3(*far_point, Vector3{0, 0, 1});
}

TEST(OrthographicTest, RowMajor) {
    const auto matrix = orthographic<MatrixLayout::RowMajor>(-2.0f, 2.0f, -1.0f, 1.0f, 1.0f, 9.0f);
    
    const auto result = project_point(matrix, Vector3{2, 1, -1});
    ASSERT_TRUE(result.has_value());
    expect_vector3(*result, Vector3{1, 1, 0});
}

TEST(OrthographicTest, InvalidHorizontalBounds) {
    EXPECT_THROW(orthographic(2.0f, -2.0f, -1.0f, 1.0f, 1.0f, 9.0f), std::domain_error);
}

TEST(OrthographicTest, InvalidVerticalBounds) {
    EXPECT_THROW(orthographic(-2.0f, 2.0f, 1.0f, -1.0f, 1.0f, 9.0f), std::domain_error);
}

TEST(OrthographicTest, InvalidDepthBounds) {
    EXPECT_THROW(orthographic(-2.0f, 2.0f, -1.0f, 1.0f, 9.0f, 1.0f), std::domain_error);
    EXPECT_THROW(orthographic(-2.0f, std::numeric_limits<float>::infinity(), -1.0f, 1.0f, 1.0f, 9.0f), std::domain_error);
}