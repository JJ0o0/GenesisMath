#include <matrices/matrix_fixtures.hpp>
#include <matrices/matrix_helpers.hpp>

#include <cstddef>
#include <cmath>

using namespace genesis::math;
using namespace genesis::math::tests;

TYPED_TEST_SUITE(MatrixScalarTest, MatrixTypes);

TYPED_TEST(MatrixScalarTest, ScalarMultiplication) {
    using Component = typename TypeParam::value_type;

    TypeParam a;
    fill_sequential(a);
    
    TypeParam result_0 = a * 2;
    TypeParam result_1 = 2 * a;
    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);

            const Component expected = static_cast<Component>(row * TypeParam::cols() + col + 1);
            EXPECT_EQ(result_0(row, col), static_cast<Component>(expected * 2));
            EXPECT_EQ(result_1(row, col), static_cast<Component>(2 * expected));
            EXPECT_EQ(a(row, col), expected);
        }
    }

    TypeParam& result = (a *= 2);
    EXPECT_EQ(&result, &a);

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);

            const Component expected = static_cast<Component>(row * TypeParam::cols() + col + 1);
            EXPECT_EQ(a(row, col), static_cast<Component>(expected * 2));
        }
    }

    EXPECT_TRUE(a == result_0);
    EXPECT_TRUE(a == result_1);
}

TYPED_TEST(MatrixScalarTest, ScalarDivision) {
    using Component = typename TypeParam::value_type;

    TypeParam a;
    fill_sequential(a);
    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            a(row, col) *= 2;
        }
    }
    
    TypeParam result_0 = a / 2;
    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);

            const Component expected = static_cast<Component>(row * TypeParam::cols() + col + 1);
            EXPECT_EQ(result_0(row, col), expected);
            EXPECT_EQ(a(row, col), static_cast<Component>(expected * 2));
        }
    }

    TypeParam& result = (a /= 2);
    EXPECT_EQ(&result, &a);

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);

            const Component expected = static_cast<Component>(row * TypeParam::cols() + col + 1);
            EXPECT_EQ(a(row, col), expected);
        }
    }

    EXPECT_TRUE(a == result_0);
}

TEST(MatrixScalarSpecialCasesTest, FloatingPointDivisionByZero) {
    const Matrix2x2 matrix {
        2, -4,
        0,  8
    };

    const Matrix2x2 strange_matrix = matrix / 0.0f;

    EXPECT_TRUE(std::isinf(strange_matrix(0, 0)));
    EXPECT_FALSE(std::signbit(strange_matrix(0, 0)));

    EXPECT_TRUE(std::isinf(strange_matrix(0, 1)));
    EXPECT_TRUE(std::signbit(strange_matrix(0, 1)));

    EXPECT_TRUE(std::isnan(strange_matrix(1, 0)));

    EXPECT_TRUE(std::isinf(strange_matrix(1, 1)));
    EXPECT_FALSE(std::signbit(strange_matrix(1, 1)));
}