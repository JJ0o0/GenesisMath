#include <genesis/matrices/matrix.hpp>

#include <gtest/gtest.h>

#include <cstddef>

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

TEST(MatrixInverseTest, Inverse4x4) {
    const Matrix4x4 matrix {
        3, 4, 2, 3,
        1, 3, 2, 0,
        0, 2, 4, 1,
        3, 0, 1, 2
    };

    const auto inversed = matrix.inverse();
    ASSERT_TRUE(inversed.has_value());

    const Matrix4x4& inversed_v = inversed.value();
    const Matrix4x4 mxi = matrix * inversed_v;
    const Matrix4x4 ixm = inversed_v * matrix;
    const Matrix4x4 identity = Matrix4x4::identity();
    for (std::size_t row = 0; row < Matrix4x4::rows(); row++) {
        for (std::size_t col = 0; col < Matrix4x4::cols(); col++) {
            EXPECT_NEAR(mxi(row, col), identity(row, col), 1e-5f);
            EXPECT_NEAR(ixm(row, col), identity(row, col), 1e-5f);
        }
    }
}

TEST(MatrixInverseTest, Inverse4x4Singular) {
    const Matrix4x4 matrix {
        1, 2, 3, 4,
        0, 1, 2, 1,
        0, 0, 1, 2,
        1, 3, 5, 5
    };

    const auto inversed = matrix.inverse();
    EXPECT_FALSE(inversed.has_value());
}

TEST(MatrixInverseTest, Inverse4x4LargeScale) {
    const float scale = 1e10f;

    const Matrix4x4 matrix {
        scale, 0, 0, 0,
        0, scale, 0, 0,
        0, 0, scale, 0,
        0, 0, 0, scale
    };

    const auto inversed = matrix.inverse();
    ASSERT_TRUE(inversed.has_value());

    const Matrix4x4& inversed_v = inversed.value();
    const Matrix4x4 mxi = matrix * inversed_v;
    const Matrix4x4 ixm = inversed_v * matrix;
    const Matrix4x4 identity = Matrix4x4::identity();
    for (std::size_t row = 0; row < Matrix4x4::rows(); row++) {
        for (std::size_t col = 0; col < Matrix4x4::cols(); col++) {
            EXPECT_NEAR(mxi(row, col), identity(row, col), 1e-5f);
            EXPECT_NEAR(ixm(row, col), identity(row, col), 1e-5f);
        }
    }
}

TEST(MatrixInverseTest, Inverse4x4SmallScale) {
    const float scale = 1e-12f;

    const Matrix4x4 matrix {
        scale, 0, 0, 0,
        0, scale, 0, 0,
        0, 0, scale, 0,
        0, 0, 0, scale
    };

    const auto inversed = matrix.inverse();
    ASSERT_TRUE(inversed.has_value());

    const Matrix4x4& inversed_v = inversed.value();
    const Matrix4x4 mxi = matrix * inversed_v;
    const Matrix4x4 ixm = inversed_v * matrix;
    const Matrix4x4 identity = Matrix4x4::identity();
    for (std::size_t row = 0; row < Matrix4x4::rows(); row++) {
        for (std::size_t col = 0; col < Matrix4x4::cols(); col++) {
            EXPECT_NEAR(mxi(row, col), identity(row, col), 1e-5f);
            EXPECT_NEAR(ixm(row, col), identity(row, col), 1e-5f);
        }
    }
}

TEST(MatrixInverseTest, Inverse4x4MixedScale) {
    const float small = 1e-10f;
    const float large = 1e15f;

    const Matrix4x4 matrix {
        small, 0, 0, 0,
        0, large, 0, 0,
        0, 0, large, 0,
        0, 0, 0, large
    };

    const auto inversed = matrix.inverse();
    ASSERT_TRUE(inversed.has_value());

    const Matrix4x4& inversed_v = inversed.value();
    const Matrix4x4 mxi = matrix * inversed_v;
    const Matrix4x4 ixm = inversed_v * matrix;
    const Matrix4x4 identity = Matrix4x4::identity();
    for (std::size_t row = 0; row < Matrix4x4::rows(); row++) {
        for (std::size_t col = 0; col < Matrix4x4::cols(); col++) {
            EXPECT_NEAR(mxi(row, col), identity(row, col), 1e-5f);
            EXPECT_NEAR(ixm(row, col), identity(row, col), 1e-5f);
        }
    }
}

TEST(MatrixInverseTest, Inverse4x4Constexpr) {
    constexpr float scale = 4294967296.0f;

    constexpr Matrix4x4 matrix {
        scale, 0, 0, 0,
        0, scale, 0, 0,
        0, 0, scale, 0,
        0, 0, 0, scale
    };

    constexpr auto inversed = matrix.inverse();
    static_assert(inversed.has_value());

    constexpr Matrix4x4 inversed_v = inversed.value();
    constexpr Matrix4x4 mxi = matrix * inversed_v;
    constexpr Matrix4x4 ixm = inversed_v * matrix;
    constexpr Matrix4x4 identity = Matrix4x4::identity();

    static_assert(mxi == identity);
    static_assert(ixm == identity);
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