#include <matrices/matrix_fixtures.hpp>
#include <matrices/matrix_helpers.hpp>

#include <type_traits>
#include <cstddef>

using namespace genesis::math;
using namespace genesis::math::tests;

TYPED_TEST_SUITE(MatrixAdditiveTest, MatrixTypes);

TYPED_TEST(MatrixAdditiveTest, Addition) {
    using Component = typename TypeParam::value_type;

    TypeParam a;
    TypeParam b;

    fill_sequential(a);
    fill_sequential(b);

    TypeParam result = a + b;
    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);

            const Component expected = static_cast<Component>(row * TypeParam::cols() + col + 1);
            EXPECT_EQ(result(row, col), static_cast<Component>(2 * expected));
            EXPECT_EQ(a(row, col), expected);
            EXPECT_EQ(b(row, col), expected);
        }
    }
}

TYPED_TEST(MatrixAdditiveTest, Subtraction) {
    using Component = typename TypeParam::value_type;

    TypeParam a;
    TypeParam b;

    fill_sequential(a);
    fill_sequential(b);
    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            b(row, col) *= 2;
        }
    }

    TypeParam result = a - b;
    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);

            const Component expected = static_cast<Component>(row * TypeParam::cols() + col + 1);
            EXPECT_EQ(result(row, col), -expected);
            EXPECT_EQ(a(row, col), expected);
            EXPECT_EQ(b(row, col), static_cast<Component>(2 * expected));
        }
    }
}

TYPED_TEST(MatrixAdditiveTest, CompoundAddition) {
    using Component = typename TypeParam::value_type;

    TypeParam a;
    TypeParam b;

    fill_sequential(a);
    fill_sequential(b);

    TypeParam& result = (a += b);
    EXPECT_EQ(&result, &a);
    
    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);

            const Component expected = static_cast<Component>(row * TypeParam::cols() + col + 1);
            EXPECT_EQ(a(row, col), static_cast<Component>(2 * expected));
            EXPECT_EQ(b(row, col), expected);
        }
    }
}

TYPED_TEST(MatrixAdditiveTest, CompoundSubtraction) {
    using Component = typename TypeParam::value_type;

    TypeParam a;
    TypeParam b;

    fill_sequential(a);
    fill_sequential(b);

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            b(row, col) *= 2;
        }
    }

    TypeParam& result = (a -= b);
    EXPECT_EQ(&result, &a);
    
    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);

            const Component expected = static_cast<Component>(row * TypeParam::cols() + col + 1);
            EXPECT_EQ(a(row, col), -expected);
            EXPECT_EQ(b(row, col), static_cast<Component>(2 * expected));
        }
    }
}

TYPED_TEST(MatrixAdditiveTest, CrossLayoutAddition) {
    using Component = typename TypeParam::value_type;
    using OtherMatrix = OppositeLayoutMatrix<TypeParam>;

    TypeParam a;
    OtherMatrix b;

    fill_sequential(a);
    fill_sequential(b);

    auto result_ab = a + b;
    auto result_ba = b + a;
    static_assert(std::is_same_v<decltype(result_ab), TypeParam>);
    static_assert(std::is_same_v<decltype(result_ba), OtherMatrix>);

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);

            const Component expected = static_cast<Component>(row * TypeParam::cols() + col + 1);
            EXPECT_EQ(result_ab(row, col), static_cast<Component>(2 * expected));
            EXPECT_EQ(result_ba(row, col), static_cast<Component>(2 * expected));
            EXPECT_EQ(a(row, col), expected);
            EXPECT_EQ(b(row, col), expected);
        }
    }

    EXPECT_TRUE(result_ab == result_ba);
    EXPECT_FALSE(result_ab.strict_equal(result_ba));
}

TYPED_TEST(MatrixAdditiveTest, CrossLayoutSubtraction) {
    using Component = typename TypeParam::value_type;
    using OtherMatrix = OppositeLayoutMatrix<TypeParam>;

    TypeParam a;
    OtherMatrix b;

    fill_sequential(a);
    fill_sequential(b);
    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            b(row, col) *= 2;
        }
    }

    auto result_ab = a - b;
    auto result_ba = b - a;
    static_assert(std::is_same_v<decltype(result_ab), TypeParam>);
    static_assert(std::is_same_v<decltype(result_ba), OtherMatrix>);

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);

            const Component expected = static_cast<Component>(row * TypeParam::cols() + col + 1);
            EXPECT_EQ(result_ab(row, col), -expected);
            EXPECT_EQ(result_ba(row, col), expected);
            EXPECT_EQ(a(row, col), expected);
            EXPECT_EQ(b(row, col), static_cast<Component>(2 * expected));
        }
    }

    EXPECT_FALSE(result_ab == result_ba);
    EXPECT_FALSE(result_ab.strict_equal(result_ba));
}

TYPED_TEST(MatrixAdditiveTest, CrossLayoutCompoundAddition) {
    using Component = typename TypeParam::value_type;
    using OtherMatrix = OppositeLayoutMatrix<TypeParam>;

    TypeParam a;
    OtherMatrix b;

    fill_sequential(a);
    fill_sequential(b);

    TypeParam& result = (a += b);
    EXPECT_EQ(&result, &a);

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);

            const Component expected = static_cast<Component>(row * TypeParam::cols() + col + 1);
            EXPECT_EQ(a(row, col), static_cast<Component>(2 * expected));
            EXPECT_EQ(b(row, col), expected);
        }
    }
}

TYPED_TEST(MatrixAdditiveTest, CrossLayoutCompoundSubtraction) {
    using Component = typename TypeParam::value_type;
    using OtherMatrix = OppositeLayoutMatrix<TypeParam>;

    TypeParam a;
    OtherMatrix b;

    fill_sequential(a);
    fill_sequential(b);

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            b(row, col) *= 2;
        }
    }

    TypeParam& result = (a -= b);
    EXPECT_EQ(&result, &a);

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);

            const Component expected = static_cast<Component>(row * TypeParam::cols() + col + 1);
            EXPECT_EQ(a(row, col), -expected);
            EXPECT_EQ(b(row, col), static_cast<Component>(2 * expected));
        }
    }
}

TYPED_TEST(MatrixAdditiveTest, SelfArithmetic) {
    using Component = typename TypeParam::value_type;

    TypeParam a;
    fill_sequential(a);

    a += a;
    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);

            const Component expected = static_cast<Component>(row * TypeParam::cols() + col + 1);
            EXPECT_EQ(a(row, col), static_cast<Component>(2 * expected));
        }
    }

    a -= a;
    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);
            EXPECT_EQ(a(row, col), Component{});
        }
    }
}

TYPED_TEST(MatrixAdditiveTest, ArithmeticProperties) {
    TypeParam a;
    TypeParam b;
    TypeParam zero;

    fill_sequential(a);
    fill_sequential(b);

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            b(row, col) *= 2;
        }
    }

    EXPECT_TRUE((a + b) == (b + a));
    EXPECT_TRUE((a + b) - b == a);
    EXPECT_TRUE((a + zero) == a);
    EXPECT_TRUE((zero + a) == a);
    EXPECT_TRUE((a - zero) == a);
}

TYPED_TEST(MatrixAdditiveTest, ChainedCompoundArithmetic) {
    using Component = typename TypeParam::value_type;

    TypeParam a;
    TypeParam b;
    TypeParam c;

    fill_sequential(a);
    fill_sequential(b);
    fill_sequential(c);

    TypeParam& result = ((a += b) += c);
    EXPECT_EQ(&result, &a);

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);

            const Component expected = static_cast<Component>(row * TypeParam::cols() + col + 1);
            EXPECT_EQ(a(row, col), static_cast<Component>(3 * expected));
            EXPECT_EQ(b(row, col), expected);
            EXPECT_EQ(c(row, col), expected);
        }
    }

    TypeParam& sub_result = ((a -= b) -= c);
    EXPECT_EQ(&sub_result, &a);

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);

            const Component expected = static_cast<Component>(row * TypeParam::cols() + col + 1);
            EXPECT_EQ(a(row, col), expected);
            EXPECT_EQ(b(row, col), expected);
            EXPECT_EQ(c(row, col), expected);
        }
    }
}
