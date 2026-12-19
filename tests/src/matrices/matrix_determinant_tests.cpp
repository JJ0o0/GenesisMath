#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;

TEST(MatrixDeterminantTest, SmallMatrices) {
    const Matrix<1, 1> matrix1x1 { 5 };

    const Matrix2x2 matrix2x2 { 
        2, 3,
        1, 4
    };

    const Matrix3x3 matrix3x3 { 
        2, 1, 3,
        1, 0, 2,
        4, 1, 1
    };

    EXPECT_EQ(matrix1x1.determinant(), 5.0f);
    EXPECT_EQ(matrix2x2.determinant(), 5.0f);
    EXPECT_EQ(matrix3x3.determinant(), 6.0f);
}

TEST(MatrixDeterminantTest, GeneralDeterminant) {
    const Matrix4x4 matrix {
        2, 1, 0, 3,
        1, 3, 2, 0,
        0, 2, 4, 1,
        3, 0, 1, 2
    };

    const Matrix<4, 4, int> matrix_int {
        2, 1, 0, 3,
        1, 3, 2, 0,
        0, 2, 4, 1,
        3, 0, 1, 2
    };

    EXPECT_NEAR(matrix.determinant(), -65.0f, 1e-4f);
    EXPECT_EQ(matrix_int.determinant(), -65);
}

TEST(MatrixDeterminantTest, SingularMatrix) {
    const Matrix4x4 matrix {
        1, 2, 3, 4,
        1, 2, 3, 4,
        5, 6, 7, 8,
        9, 10, 11, 12
    };

    EXPECT_EQ(matrix.determinant(), 0.0f);
}

TEST(MatrixDeterminantTest, Pivoting) {
    const Matrix4x4 matrix {
        0, 1, 0, 0,
        1, 0, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1
    };

    const Matrix<4, 4, int> matrix_int {
        0, 1, 0, 0,
        1, 0, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1
    };

    EXPECT_EQ(matrix.determinant(), -1.0f);
    EXPECT_EQ(matrix_int.determinant(), -1);
}

TEST(MatrixDeterminantTest, Determinant4x4RowMajor) {
    const Matrix<4, 4, float, MatrixLayout::RowMajor> matrix {
        2, 1, 0, 3,
        1, 3, 2, 0,
        0, 2, 4, 1,
        3, 0, 1, 2
    };

    EXPECT_NEAR(matrix.determinant(), -65.0f, 1e-4f);
}

TEST(MatrixDeterminantTest, Determinant4x4DependentRows) {
    const Matrix<4, 4, float, MatrixLayout::RowMajor> matrix {
        2, 1, 0, 3,
        1, 3, 2, 0,
        0, 2, 4, 1,
        3, 4, 2, 3
    };

    EXPECT_NEAR(matrix.determinant(), 0.0f, 1e-4f);
}

TEST(MatrixDeterminantTest, Determinant4x4NearSingular) {
    const float delta = 1.0f / 1024.0f;
    
    const Matrix<4, 4, float, MatrixLayout::RowMajor> matrix {
        1, 1, 0, 0,
        1, 1 + delta, 0, 0,
        0, 0, 1, 1,
        0, 0, 1, 1 + delta
    };

    EXPECT_NEAR(matrix.determinant(), delta * delta, 1e-10f);
}