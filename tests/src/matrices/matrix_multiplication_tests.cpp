#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <matrices/matrix_fixtures.hpp>
#include <matrices/matrix_helpers.hpp>

#include <type_traits>

using namespace genesis::math;
using namespace genesis::math::tests;

TEST(MatrixMultiplicationTest, Multiplication) {
    const Matrix<2, 3> a {
        1, 2, 3,
        4, 5, 6
    };

    const Matrix<3, 2> b {
        1, 2, 
        3, 4, 
        5, 6
    };

    auto result = a * b;
    static_assert(std::is_same_v<Matrix2x2, decltype(result)>);

    EXPECT_EQ(result(0, 0), 22.0f);
    EXPECT_EQ(result(0, 1), 28.0f);
    EXPECT_EQ(result(1, 0), 49.0f);
    EXPECT_EQ(result(1, 1), 64.0f);
}

TEST(MatrixMultiplicationTest, CompoundMultiplication) {
    Matrix<2, 3> a {
        1, 2, 3,
        4, 5, 6
    };

    const Matrix<3, 3> b {
        1, 2, 3, 
        4, 5, 6,
        7, 8, 9
    };

    auto& result = a *= b;
    EXPECT_EQ(&result, &a);

    EXPECT_EQ(result(0, 0), 30.0f);
    EXPECT_EQ(result(0, 1), 36.0f);
    EXPECT_EQ(result(0, 2), 42.0f);
    EXPECT_EQ(result(1, 0), 66.0f);
    EXPECT_EQ(result(1, 1), 81.0f);
    EXPECT_EQ(result(1, 2), 96.0f);
}

TEST(MatrixMultiplicationTest, CrossLayoutMultiplication) {
    const Matrix<2, 3, float, MatrixLayout::RowMajor> a {
        1, 2, 3,
        4, 5, 6
    };

    const Matrix<3, 2, float, MatrixLayout::ColumnMajor> b {
        1, 2, 
        3, 4, 
        5, 6
    };

    auto result = a * b;
    static_assert(std::is_same_v<Matrix<2, 2, float, MatrixLayout::RowMajor>, decltype(result)>);

    EXPECT_EQ(result(0, 0), 22.0f);
    EXPECT_EQ(result(0, 1), 28.0f);
    EXPECT_EQ(result(1, 0), 49.0f);
    EXPECT_EQ(result(1, 1), 64.0f);
}

TEST(MatrixMultiplicationTest, MultiplicativeIdentity) {
    const Matrix<2, 3> a {
        1, 2, 3,
        4, 5, 6
    };

    Matrix2x2 identity_left = Matrix2x2::identity();
    Matrix3x3 identity_right = Matrix3x3::identity();

    EXPECT_EQ(identity_left * a, a);
    EXPECT_EQ(a * identity_right, a);
}