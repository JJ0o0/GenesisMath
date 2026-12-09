#include <genesis/matrices/matrix.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;

TEST(MatrixInverseTest, Inverse) {
    const Matrix2x2 matrix {
        4, 7,
        2, 6
    };

    const auto inversed = matrix.inverse();
    ASSERT_TRUE(inversed.has_value());

    const Matrix2x2& inversed_v = inversed.value();
    EXPECT_NEAR(inversed_v(0, 0), 0.6f, 1e-6f);
    EXPECT_NEAR(inversed_v(0, 1), -0.7f, 1e-6f);
    EXPECT_NEAR(inversed_v(1, 0), -0.2f, 1e-6f);
    EXPECT_NEAR(inversed_v(1, 1), 0.4f, 1e-6f);
}

TEST(MatrixInverseTest, InverseIdentity) {
    const Matrix4x4 matrix = Matrix4x4::identity();

    const auto inversed = matrix.inverse();
    ASSERT_TRUE(inversed.has_value());

    const Matrix4x4& inversed_v = inversed.value();
    EXPECT_EQ(inversed_v, matrix);
}

TEST(MatrixInverseTest, SingularMatrix) {
    const Matrix2x2 matrix {
        1, 2,
        2, 4
    };

    const auto inversed = matrix.inverse();
    EXPECT_FALSE(inversed.has_value());
}

TEST(MatrixInverseTest, Pivoting) {
    const Matrix2x2 matrix {
        0, 2,
        1, 3
    };

    const auto inversed = matrix.inverse();
    ASSERT_TRUE(inversed.has_value());

    const Matrix2x2& inversed_v = inversed.value();
    EXPECT_NEAR(inversed_v(0, 0), -1.5f, 1e-6f);
    EXPECT_NEAR(inversed_v(0, 1), 1.0f, 1e-6f);
    EXPECT_NEAR(inversed_v(1, 0), 0.5f, 1e-6f);
    EXPECT_NEAR(inversed_v(1, 1), 0.0f, 1e-6f);

    EXPECT_EQ(matrix * inversed_v, Matrix2x2::identity());
    EXPECT_EQ(inversed_v * matrix, Matrix2x2::identity());
}