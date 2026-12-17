#include <genesis/transformations/transformations.hpp>
#include <genesis/quaternions/quaternion.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;

TEST(TransformPointTest, Identity) {
    const Vector3 point = Vector3{ 1, -2, 3 };
    const auto transformed = transform_point(Matrix4x4::identity(), point);
    EXPECT_EQ(transformed, point);
}

TEST(TransformPointTest, Translation) {
    const Matrix4x4 matrix = translation(Vector3{ 5, -3, 2 });
    const auto transformed = transform_point(matrix, Vector3{ 1, 2, 3 });
    EXPECT_EQ(transformed, (Vector3{ 6.0f, -1.0f, 5.0f }));
}

TEST(TransformPointTest, CombinedTransformation) {
    const Vector3 position { 2, -3, 5 };
    const Quaternion<float> rotation { 0, 0, 0, 1 };
    const Vector3 scale { 2, 3, 4 };
    const Vector3 point { 1, 2, 3 };
    const Matrix4x4 matrix = trs(position, rotation, scale);
    
    const auto transformed = transform_point(matrix, point);
    EXPECT_EQ(transformed, (Vector3{ 0.0f, -9.0f, 17.0f }));
}

TEST(TransformPointTest, RowMajor) {
    const Matrix<4, 4, float, MatrixLayout::RowMajor> matrix = translation<MatrixLayout::RowMajor>(Vector3{ 5, -3, 2 });
    const auto transformed = transform_point(matrix, Vector3{ 1, 2, 3 });
    EXPECT_EQ(transformed, (Vector3{ 6.0f, -1.0f, 5.0f }));
}