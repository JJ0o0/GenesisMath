#include <genesis/transformations/transformations.hpp>
#include <genesis/vectors/vector3.hpp>

#include <vectors/vector_helpers.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;
using namespace genesis::math::tests;

TEST(ProjectPointTest, Identity) {
    const auto result = project_point(Matrix4x4::identity(), Vector3{1, 2, 3});
    ASSERT_TRUE(result.has_value());
    expect_vector3(*result, Vector3{1, 2, 3});
}

TEST(ProjectPointTest, PerspectiveDivide) {
    auto matrix = Matrix4x4::identity();
    matrix(3, 3) = 2;
    
    const auto result = project_point(matrix, Vector3{2, 4, 6});
    ASSERT_TRUE(result.has_value());
    expect_vector3(*result, Vector3{1, 2, 3});
}

TEST(ProjectPointTest, ZeroW) {
    auto matrix = Matrix4x4::identity();
    matrix(3, 3) = 0;
    
    EXPECT_FALSE(project_point(matrix, Vector3{1, 2, 3}).has_value());
}

TEST(ProjectPointTest, RowMajor) {
    auto matrix = Matrix<4, 4, float, MatrixLayout::RowMajor>::identity();
    matrix(3, 3) = 2;
    
    const auto result = project_point(matrix, Vector3{2, 4, 6});
    ASSERT_TRUE(result.has_value());
    expect_vector3(*result, Vector3{1, 2, 3});
}