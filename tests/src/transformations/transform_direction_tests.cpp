#include <genesis/transformations/transformations.hpp>
#include <genesis/quaternions/quaternion.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;

TEST(TransformDirectionTest, Identity) {
    EXPECT_EQ(transform_direction(Matrix4x4::identity(), Vector3{ 1, -2, 3 }), (Vector3{ 1.0f, -2.0f, 3.0f }));
}

TEST(TransformDirectionTest, IgnoresTranslation) {
    const Vector3 offset { 5, -3, 2 };
    const Matrix4x4 matrix = translation(offset);

    const Vector3 direction { 1, 2, 3 };
    const Vector3 expected { 1, 2, 3 };
    EXPECT_EQ(transform_direction(matrix, direction), expected);
}

TEST(TransformDirectionTest, CombinedTransformation) {
    const Vector3 position { 2, -3, 5 };
    const Quaternion<float> rotation = Quaternion<float>::identity();
    const Vector3 scale { 2, 3, 4 };
    const Matrix4x4 matrix = trs(position, rotation, scale);

    const Vector3 direction { 1, 2, 3 };
    const Vector3 expected { 2, 6, 12 };
    EXPECT_EQ(transform_direction(matrix, direction), expected);
}

TEST(TransformDirectionTest, RowMajor) {
    const Vector3 position { 2, -3, 5 };
    const Quaternion<float> rotation = Quaternion<float>::identity();
    const Vector3 scale { 2, 3, 4 };
    const Matrix<4, 4, float, MatrixLayout::RowMajor> matrix = trs<MatrixLayout::RowMajor>(position, rotation, scale);

    const Vector3 direction { 1, 2, 3 };
    const Vector3 expected { 2, 6, 12 };
    EXPECT_EQ(transform_direction<MatrixLayout::RowMajor>(matrix, direction), expected);
}