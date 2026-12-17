#include <genesis/transformations/transformations.hpp>
#include <genesis/vectors/vector3.hpp>

#include <vectors/vector_helpers.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;
using namespace genesis::math::tests;

TEST(LookAtTest, RightHandedIdentity) {
    const auto matrix = look_at(Vector3{ 0, 0, 0 }, Vector3{ 0, 0, -1 }, Vector3{ 0, 1, 0 });
    EXPECT_EQ(matrix, Matrix4x4::identity());
}

TEST(LookAtTest, LeftHandedIdentity) {
    const auto matrix = look_at<MatrixLayout::ColumnMajor, Handedness::LeftHanded>(Vector3{ 0, 0, 0 }, Vector3{ 0, 0, 1 }, Vector3{ 0, 1, 0 });
    EXPECT_EQ(matrix, Matrix4x4::identity());
}

TEST(LookAtTest, EyeMapsToOrigin) {
    const Vector3 eye { 2, 3, 4 };
    const auto matrix = look_at(eye, Vector3{ 1, 0, 0 }, Vector3{ 0, 1, 0 });
    expect_vector3(transform_point(matrix, eye), Vector3{ 0, 0, 0 });
}

TEST(LookAtTest, TargetMapsToNegativeZ) {
    const auto matrix = look_at(Vector3{ 2, 0, 0 }, Vector3{ 0, 0, 0 }, Vector3{ 0, 1, 0 });
    expect_vector3(transform_point(matrix, Vector3{ 0, 0, 0 }), Vector3{ 0, 0, -2 });
}

TEST(LookAtTest, CoincidentEyeAndTarget) {
    EXPECT_THROW((look_at(Vector3{ 0, 0, 0 }, Vector3{ 0, 0, 0 }, Vector3{ 0, 1, 0 })), std::domain_error);
}

TEST(LookAtTest, ZeroUp) {
    EXPECT_THROW((look_at(Vector3{ 0, 0, 0 }, Vector3{ 0, 0, -1 }, Vector3{ 0, 0, 0 })), std::domain_error);
}

TEST(LookAtTest, ParallelUp) {
    EXPECT_THROW((look_at(Vector3{ 0, 0, 0 }, Vector3{ 0, 0, -1 }, Vector3{ 0, 0, 1 })), std::domain_error);
}

TEST(LookAtTest, RowMajor) {
    const auto matrix = look_at<MatrixLayout::RowMajor>(Vector3{ 2, 0, 0 }, Vector3{ 0, 0, 0 }, Vector3{ 0, 1, 0 });
    expect_vector3(transform_point(matrix, Vector3{ 0, 0, 0 }), Vector3{ 0, 0, -2 });
}