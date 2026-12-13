#include <genesis/quaternions/quaternion.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>
#include <genesis/vectors/vector.hpp>

#include <quaternions/quaternion_helpers.hpp>
#include <matrices/matrix_helpers.hpp>

#include <gtest/gtest.h>

#include <stdexcept>
#include <numbers>
#include <cstddef>

using namespace genesis::math;
using namespace genesis::math::tests;

TEST(QuaternionConversionTest, ToMatrix3Identity) {
    const Quaternion<float> identity = Quaternion<float>::identity();

    EXPECT_EQ(
        identity.to_matrix3(),
        (Matrix<3, 3, float, MatrixLayout::ColumnMajor>::identity())
    );
}

TEST(QuaternionConversionTest, ToMatrix3RotationX) {
    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 1.0f, 0.0f, 0.0f },
        std::numbers::pi_v<float> / 2.0f
    );

    const Matrix<3, 3, float, MatrixLayout::RowMajor> expected {
        1.0f, 0.0f,  0.0f,
        0.0f, 0.0f, -1.0f,
        0.0f, 1.0f,  0.0f
    };

    expect_matrix_near(q.to_matrix3(), expected);
}

TEST(QuaternionConversionTest, ToMatrix3RotationY) {
    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 0.0f, 1.0f, 0.0f },
        std::numbers::pi_v<float> / 2.0f
    );

    const Matrix<3, 3, float, MatrixLayout::RowMajor> expected {
         0.0f, 0.0f, 1.0f,
         0.0f, 1.0f, 0.0f,
        -1.0f, 0.0f, 0.0f
    };

    expect_matrix_near(q.to_matrix3(), expected);
}

TEST(QuaternionConversionTest, ToMatrix3RotationZ) {
    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 0.0f, 0.0f, 1.0f },
        std::numbers::pi_v<float> / 2.0f
    );

    const Matrix<3, 3, float, MatrixLayout::RowMajor> expected {
        0.0f, -1.0f, 0.0f,
        1.0f,  0.0f, 0.0f,
        0.0f,  0.0f, 1.0f
    };

    expect_matrix_near(q.to_matrix3(), expected);
}

TEST(QuaternionConversionTest, ToMatrix3RowMajor) {
    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 0.0f, 0.0f, 1.0f },
        std::numbers::pi_v<float> / 2.0f
    );

    const Matrix<3, 3, float, MatrixLayout::RowMajor> expected {
        0.0f, -1.0f, 0.0f,
        1.0f,  0.0f, 0.0f,
        0.0f,  0.0f, 1.0f
    };

    const Matrix result = q.to_matrix3<MatrixLayout::RowMajor>();

    expect_matrix_near(result, expected);
    expect_matrix_near(result, q.to_matrix3());
}

TEST(QuaternionConversionTest, ToMatrix3NonUnitQuaternion) {
    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 0.0f, 0.0f, 1.0f },
        std::numbers::pi_v<float> / 2.0f
    ) * 3.0f;

    const Matrix<3, 3, float, MatrixLayout::RowMajor> expected {
        0.0f, -1.0f, 0.0f,
        1.0f,  0.0f, 0.0f,
        0.0f,  0.0f, 1.0f
    };

    expect_matrix_near(q.to_matrix3(), expected);
}

TEST(QuaternionConversionTest, ToMatrix3ZeroQuaternion) {
    const Quaternion<float> q { 0.0f, 0.0f, 0.0f, 0.0f };

    EXPECT_THROW(q.to_matrix3(), std::domain_error);
    EXPECT_THROW(q.to_matrix3<MatrixLayout::RowMajor>(), std::domain_error);
}

TEST(QuaternionConversionTest, ToMatrix4Identity) {
    const Quaternion<float> identity = Quaternion<float>::identity();

    EXPECT_EQ(identity.to_matrix4(), (Matrix<4, 4, float, MatrixLayout::ColumnMajor>::identity()));
    EXPECT_EQ(identity.to_matrix4<MatrixLayout::RowMajor>(), (Matrix<4, 4, float, MatrixLayout::RowMajor>::identity()));
}

TEST(QuaternionConversionTest, ToMatrix4Rotation) {
    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 0.0f, 0.0f, 1.0f },
        std::numbers::pi_v<float> / 2.0f
    );

    const Matrix<4, 4, float, MatrixLayout::RowMajor> expected {
        0.0f, -1.0f, 0.0f, 0.0f,
        1.0f,  0.0f, 0.0f, 0.0f,
        0.0f,  0.0f, 1.0f, 0.0f,
        0.0f,  0.0f, 0.0f, 1.0f
    };

    expect_matrix_near(q.to_matrix4(), expected);
    expect_matrix_near(q.to_matrix4<MatrixLayout::RowMajor>(), expected);
}

TEST(QuaternionConversionTest, FromMatrix3Identity) {
    const Matrix matrix = Matrix<3, 3, float, MatrixLayout::ColumnMajor>::identity();
    const Quaternion<float> q = Quaternion<float>::from_matrix3(matrix);

    EXPECT_EQ(q, Quaternion<float>::identity());
}

TEST(QuaternionConversionTest, FromMatrix3PositiveTrace) {
    const Matrix<3, 3, float, MatrixLayout::RowMajor> matrix {
        0.0f, -1.0f, 0.0f,
        1.0f,  0.0f, 0.0f,
        0.0f,  0.0f, 1.0f
    };

    const Quaternion<float> expected {
        0.707106781f,
        0.0f,
        0.0f,
        0.707106781f
    };

    ASSERT_GT(matrix.trace(), 0.0f);

    const Quaternion<float> q = Quaternion<float>::from_matrix3(matrix);

    expect_equivalent_rotation(q, expected);
    EXPECT_NEAR(q.magnitude(), 1.0f, 1e-6f);
}

TEST(QuaternionConversionTest, FromMatrix3DominantX) {
    const Matrix<3, 3, float, MatrixLayout::RowMajor> matrix {
        1.0f,  0.0f,  0.0f,
        0.0f, -1.0f,  0.0f,
        0.0f,  0.0f, -1.0f
    };

    const Quaternion<float> expected { 0.0f, 1.0f, 0.0f, 0.0f };
    const Quaternion<float> q = Quaternion<float>::from_matrix3(matrix);

    expect_equivalent_rotation(q, expected);
    EXPECT_NEAR(q.magnitude(), 1.0f, 1e-6f);
}

TEST(QuaternionConversionTest, FromMatrix3DominantY) {
    const Matrix<3, 3, float, MatrixLayout::RowMajor> matrix {
        -1.0f, 0.0f,  0.0f,
         0.0f, 1.0f,  0.0f,
         0.0f, 0.0f, -1.0f
    };

    const Quaternion<float> expected { 0.0f, 0.0f, 1.0f, 0.0f };
    const Quaternion<float> q = Quaternion<float>::from_matrix3(matrix);

    expect_equivalent_rotation(q, expected);
    EXPECT_NEAR(q.magnitude(), 1.0f, 1e-6f);
}

TEST(QuaternionConversionTest, FromMatrix3DominantZ) {
    const Matrix<3, 3, float, MatrixLayout::RowMajor> matrix {
        -1.0f,  0.0f, 0.0f,
         0.0f, -1.0f, 0.0f,
         0.0f,  0.0f, 1.0f
    };

    const Quaternion<float> expected { 0.0f, 0.0f, 0.0f, 1.0f };

    const Quaternion<float> q = Quaternion<float>::from_matrix3(matrix);

    expect_equivalent_rotation(q, expected);
    EXPECT_NEAR(q.magnitude(), 1.0f, 1e-6f);
}

TEST(QuaternionConversionTest, FromMatrix3RowMajor) {
    const Matrix<3, 3, float, MatrixLayout::RowMajor> row_major {
        0.0f, -1.0f, 0.0f,
        1.0f,  0.0f, 0.0f,
        0.0f,  0.0f, 1.0f
    };

    Matrix<3, 3, float, MatrixLayout::ColumnMajor> column_major {};

    for (std::size_t row = 0; row < 3; ++row) {
        for (std::size_t col = 0; col < 3; ++col) {
            column_major(row, col) = row_major(row, col);
        }
    }

    const Quaternion<float> expected { 0.707106781f, 0.0f, 0.0f, 0.707106781f };

    const Quaternion<float> q_row = Quaternion<float>::from_matrix3(row_major);
    const Quaternion<float> q_col = Quaternion<float>::from_matrix3(column_major);

    expect_equivalent_rotation(q_row, expected);
    expect_equivalent_rotation(q_col, expected);
    expect_equivalent_rotation(q_row, q_col);
}

TEST(QuaternionConversionTest, FromMatrix4) {
    const Matrix<4, 4, float, MatrixLayout::RowMajor> matrix {
        0.0f, -1.0f, 0.0f, 0.0f,
        1.0f,  0.0f, 0.0f, 0.0f,
        0.0f,  0.0f, 1.0f, 0.0f,
        0.0f,  0.0f, 0.0f, 1.0f
    };

    const Quaternion<float> expected { 0.707106781f, 0.0f, 0.0f, 0.707106781f };

    const Quaternion<float> q = Quaternion<float>::from_matrix4(matrix);

    expect_equivalent_rotation(q, expected);
    EXPECT_NEAR(q.magnitude(), 1.0f, 1e-6f);
}

TEST(QuaternionConversionTest, FromMatrix4WithTranslation) {
    const Matrix<4, 4, float, MatrixLayout::RowMajor> matrix {
        0.0f, -1.0f, 0.0f,  10.0f,
        1.0f,  0.0f, 0.0f, -20.0f,
        0.0f,  0.0f, 1.0f,  30.0f,
        0.0f,  0.0f, 0.0f,   1.0f
    };

    const Quaternion<float> expected { 0.707106781f, 0.0f, 0.0f, 0.707106781f };

    const Quaternion<float> q = Quaternion<float>::from_matrix4(matrix);

    expect_equivalent_rotation(q, expected);
    EXPECT_NEAR(q.magnitude(), 1.0f, 1e-6f);
}

TEST(QuaternionConversionTest, QuaternionMatrixRoundTrip) {
    const Vector<3, float> axes[] {
        { 1.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f },
        { 1.0f, 2.0f, 3.0f },
        { 3.0f, 1.0f, 2.0f },
        { 2.0f, 3.0f, 1.0f }
    };

    const float angles[] {
        0.0f,
        std::numbers::pi_v<float> / 6.0f,
        std::numbers::pi_v<float> / 2.0f,
        std::numbers::pi_v<float> * 0.9f,
        std::numbers::pi_v<float>,
        -std::numbers::pi_v<float> / 2.0f,
        std::numbers::pi_v<float> * 1.5f
    };

    for (const auto& axis : axes) {
        for (const float angle : angles) {
            SCOPED_TRACE(::testing::Message() << "Axis: (" << axis.x << ", " << axis.y << ", " << axis.z << "), angle: " << angle);

            const Quaternion<float> original = Quaternion<float>::from_axis_angle(axis, angle);
            const Quaternion<float> from3_col = Quaternion<float>::from_matrix3(original.to_matrix3());
            const Quaternion<float> from3_row = Quaternion<float>::from_matrix3(original.to_matrix3<MatrixLayout::RowMajor>());
            const Quaternion<float> from4_col = Quaternion<float>::from_matrix4(original.to_matrix4());
            const Quaternion<float> from4_row = Quaternion<float>::from_matrix4(original.to_matrix4<MatrixLayout::RowMajor>());

            expect_equivalent_rotation(from3_col, original, 1e-5f);
            expect_equivalent_rotation(from3_row, original, 1e-5f);
            expect_equivalent_rotation(from4_col, original, 1e-5f);
            expect_equivalent_rotation(from4_row, original, 1e-5f);

            EXPECT_NEAR(from3_col.magnitude(), 1.0f, 1e-5f);
            EXPECT_NEAR(from3_row.magnitude(), 1.0f, 1e-5f);
            EXPECT_NEAR(from4_col.magnitude(), 1.0f, 1e-5f);
            EXPECT_NEAR(from4_row.magnitude(), 1.0f, 1e-5f);
        }
    }
}

TEST(QuaternionConversionTest, MatrixVectorRotationConsistency) {
    const Vector<3, float> vector { 3.0f, -4.0f, 5.0f };

    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 1.0f, 2.0f, 3.0f },
        std::numbers::pi_v<float> / 3.0f
    );

    const Quaternion<float> quaternions[] { q, -q, q * 3.0f };

    for (const auto& rotation : quaternions) {
        const Vector<3, float> quaternion_rotated = rotation.rotate(vector);
        const Vector<3, float> column_rotated = rotation.to_matrix3() * vector;
        const Vector<3, float> row_rotated = rotation.to_matrix3<MatrixLayout::RowMajor>() * vector;

        EXPECT_NEAR(column_rotated.x, quaternion_rotated.x, 1e-5f);
        EXPECT_NEAR(column_rotated.y, quaternion_rotated.y, 1e-5f);
        EXPECT_NEAR(column_rotated.z, quaternion_rotated.z, 1e-5f);

        EXPECT_NEAR(row_rotated.x, quaternion_rotated.x, 1e-5f);
        EXPECT_NEAR(row_rotated.y, quaternion_rotated.y, 1e-5f);
        EXPECT_NEAR(row_rotated.z, quaternion_rotated.z, 1e-5f);
    }
}
