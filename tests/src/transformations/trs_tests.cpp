#include <genesis/transformations/transformations.hpp>
#include <genesis/quaternions/quaternion.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/utilities/constants.hpp>
#include <genesis/matrices/matrix.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector.hpp>

#include <gtest/gtest.h>

#include <stdexcept>

using namespace genesis::math;

TEST(TrsTest, Identity) {
    EXPECT_EQ(trs(Vector3{0, 0, 0}, Quaternion<float>::identity(), Vector3{1, 1, 1}), Matrix4x4::identity());
}

TEST(TrsTest, CombinedTransformation) {
    const Matrix4x4 expected {
        -2.0f, 0.0f, 0.0f, 2.0f,
        0.0f, -3.0f, 0.0f, -3.0f,
        0.0f, 0.0f, 4.0f, 5.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };

    const auto result = trs(Vector3{ 2, -3, 5 }, Quaternion<float>{ 0, 0, 0, 1 }, Vector3{ 2, 3, 4 });
    EXPECT_EQ(result, expected);
}

TEST(TrsTest, TransformationOrder) {
    const auto result = trs(
        Vector3{ 5, 2, 1 }, 
        Quaternion<float>::from_axis_angle(Vector3{ 0, 0, 1 }, HALF_PI<float>), 
        Vector3{ 2, 3, 4 }
    );

    const Vector3 point { 1, 2, 3 };
    const Vector3 transformed = transform_point(result, point);
    EXPECT_NEAR(transformed.x, -1.0f, 1e-6f);
    EXPECT_NEAR(transformed.y, 4.0f, 1e-6f);
    EXPECT_NEAR(transformed.z, 13.0f, 1e-6f);
}

TEST(TrsTest, RowMajor) {
    const Matrix<4, 4, float, MatrixLayout::RowMajor> expected {
        -2.0f, 0.0f, 0.0f, 2.0f,
        0.0f, -3.0f, 0.0f, -3.0f,
        0.0f, 0.0f, 4.0f, 5.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };

    const auto result = trs<MatrixLayout::RowMajor>(Vector3{ 2, -3, 5 }, Quaternion<float>{ 0, 0, 0, 1 }, Vector3{ 2, 3, 4 });
    EXPECT_EQ(result.layout(), MatrixLayout::RowMajor);
    EXPECT_EQ(result, expected);
}

TEST(TrsTest, ZeroQuaternion) {
    EXPECT_THROW((trs(Vector3{ 2, -3, 5 }, Quaternion<float>{ 0, 0, 0, 0 }, Vector3{ 2, 3, 4 })), std::domain_error);
}