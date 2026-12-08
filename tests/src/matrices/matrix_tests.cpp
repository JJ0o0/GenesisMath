#include <gtest/gtest.h>

#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>
#include <matrices/matrix_helpers.hpp>

#include <type_traits>
#include <stdexcept>
#include <utility>
#include <cstddef>
#include <cmath>

using namespace genesis::math;
using namespace genesis::math::tests;
using MatrixTypes = testing::Types<
    Matrix<1, 1>,
    Matrix2x2, Matrix3x3, Matrix4x4,
    Matrix<2, 3>,
    Matrix<2, 3, float, MatrixLayout::RowMajor>,
    Matrix<3, 2>,
    Matrix<3, 2, float, MatrixLayout::RowMajor>,
    Matrix<1, 4>,
    Matrix<4, 1, float, MatrixLayout::RowMajor>,
    Matrix<3, 3, double, MatrixLayout::RowMajor>,
    Matrix<2, 2, int>
>;

using SquareMatrixTypes = testing::Types<
    Matrix<1, 1>,
    Matrix2x2, Matrix3x3, Matrix4x4,
    Matrix<5, 5>,
    Matrix<3, 3, float, MatrixLayout::RowMajor>,
    Matrix<3, 3, double>,
    Matrix<2, 2, int>,
    Matrix<2, 2, unsigned int>
>;

using FloatingPointMatrixTypes = testing::Types<
    Matrix<2, 2, float>,
    Matrix<2, 2, double>,
    Matrix<2, 2, long double>
>;

template<typename T> class MatrixTest : public testing::Test {};
template<typename T> class MatrixIdentityTest : public testing::Test {};
template<typename T> class MatrixFloatingPointTest : public testing::Test {};

TYPED_TEST_SUITE(MatrixTest, MatrixTypes);
TYPED_TEST_SUITE(MatrixIdentityTest, SquareMatrixTypes);
TYPED_TEST_SUITE(MatrixFloatingPointTest, FloatingPointMatrixTypes);

TYPED_TEST(MatrixTest, DefaultInitialization) {
    TypeParam matrix;
    using Component = typename TypeParam::value_type;

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);
            EXPECT_EQ(matrix(row, col), Component{});
        }
    }
}

TYPED_TEST(MatrixTest, VariadicInitialization) {
    TypeParam matrix = make_sequential_matrix<TypeParam>(std::make_index_sequence<TypeParam::size()>());
    using Component = typename TypeParam::value_type;

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);
            EXPECT_EQ(matrix(row, col), static_cast<Component>(row * TypeParam::cols() + col + 1));
        }
    }
}

TYPED_TEST(MatrixTest, CopyConstruction) {
    TypeParam original = make_sequential_matrix<TypeParam>(std::make_index_sequence<TypeParam::size()>());
    TypeParam copy { original };

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);
            EXPECT_EQ(original(row, col), copy(row, col));
        }
    }

    copy(0, 0) = 100;
    EXPECT_EQ(copy(0, 0), 100);
    EXPECT_EQ(original(0, 0), 1);
}

TYPED_TEST(MatrixTest, MoveConstruction) {
    TypeParam original = make_sequential_matrix<TypeParam>(std::make_index_sequence<TypeParam::size()>());
    TypeParam moved { std::move(original) };

    using Component = typename TypeParam::value_type;

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);
            EXPECT_EQ(moved(row, col), static_cast<Component>(row * TypeParam::cols() + col + 1));
        }
    }
}

TYPED_TEST(MatrixTest, ElementAssignment) {
    TypeParam matrix;
    using Component = typename TypeParam::value_type;

    fill_sequential(matrix);

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);
            EXPECT_EQ(matrix(row, col), static_cast<Component>(row * TypeParam::cols() + col + 1));
        }
    }
}

TYPED_TEST(MatrixTest, ConstElementAccess) {
    TypeParam matrix;
    using Component = typename TypeParam::value_type;

    fill_sequential(matrix);

    const TypeParam& const_matrix = matrix;
    for (std::size_t row = 0; row < const_matrix.rows(); row++) {
        for (std::size_t col = 0; col < const_matrix.cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);
            EXPECT_EQ(const_matrix(row, col), static_cast<Component>(row * const_matrix.cols() + col + 1));
        }
    }
}

TYPED_TEST(MatrixTest, StorageLayout) {
    TypeParam matrix;
    using Component = typename TypeParam::value_type;

    fill_sequential(matrix);

    const Component* data = matrix.data();
    for (std::size_t i = 0; i < TypeParam::size(); i++) {
        std::size_t row, col;

        if constexpr (TypeParam::layout() == MatrixLayout::ColumnMajor) {
            row = i % TypeParam::rows();
            col = i / TypeParam::rows();
        } else {
            row = i / TypeParam::cols();
            col = i % TypeParam::cols();
        }

        SCOPED_TRACE(testing::Message() << "Index: " << i << ", Row: " << row << ", Col: " << col);
        EXPECT_EQ(data[i], static_cast<Component>(row * TypeParam::cols() + col + 1));
    }
}

TYPED_TEST(MatrixTest, VariadicStorageLayout) {
    TypeParam matrix = make_sequential_matrix<TypeParam>(std::make_index_sequence<TypeParam::size()>());
    using Component = typename TypeParam::value_type;

    const Component* data = matrix.data();
    for (std::size_t i = 0; i < TypeParam::size(); i++) {
        std::size_t row, col;

        if constexpr (TypeParam::layout() == MatrixLayout::ColumnMajor) {
            row = i % TypeParam::rows();
            col = i / TypeParam::rows();
        } else {
            row = i / TypeParam::cols();
            col = i % TypeParam::cols();
        }

        SCOPED_TRACE(testing::Message() << "Index: " << i << ", Row: " << row << ", Col: " << col);
        EXPECT_EQ(data[i], static_cast<Component>(row * TypeParam::cols() + col + 1));
    }
}

TYPED_TEST(MatrixTest, DataAccess) {
    TypeParam matrix;
    using Component = typename TypeParam::value_type;

    fill_sequential_data(matrix);

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            std::size_t expected_index;

            if constexpr (TypeParam::layout() == MatrixLayout::ColumnMajor) {
                expected_index = col * TypeParam::rows() + row;
            } else {
                expected_index = row * TypeParam::cols() + col;
            }

            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);
            EXPECT_EQ(matrix(row, col), static_cast<Component>(expected_index + 1));
        }
    }
}

TYPED_TEST(MatrixTest, ConstDataAccess) {
    TypeParam matrix;
    using Component = typename TypeParam::value_type;

    fill_sequential_data(matrix);

    const TypeParam& const_matrix = matrix;
    const Component* const_data = const_matrix.data();
    for (std::size_t i = 0; i < TypeParam::size(); i++) {
        SCOPED_TRACE(testing::Message() << "Index: " << i);
        EXPECT_EQ(const_data[i], static_cast<Component>(i + 1));
    }
}

TYPED_TEST(MatrixTest, CheckedAccess) {
    TypeParam matrix;
    using Component = typename TypeParam::value_type;

    fill_sequential_checked(matrix);

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);
            EXPECT_EQ(matrix.at(row, col), static_cast<Component>(row * TypeParam::cols() + col + 1));
            EXPECT_EQ(matrix(row, col), static_cast<Component>(row * TypeParam::cols() + col + 1));
        }
    }
}

TYPED_TEST(MatrixTest, ConstCheckedAccess) {
    TypeParam matrix;
    using Component = typename TypeParam::value_type;

    fill_sequential(matrix);

    const TypeParam& const_matrix = matrix;
    for (std::size_t row = 0; row < const_matrix.rows(); row++) {
        for (std::size_t col = 0; col < const_matrix.cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);
            EXPECT_EQ(const_matrix.at(row, col), static_cast<Component>(row * const_matrix.cols() + col + 1));
            EXPECT_EQ(const_matrix(row, col), static_cast<Component>(row * const_matrix.cols() + col + 1));
        }
    }
}

TYPED_TEST(MatrixTest, OutOfRangeAccess) {
    TypeParam matrix;

    EXPECT_NO_THROW(matrix.at(0, 0));
    EXPECT_NO_THROW(matrix.at(TypeParam::rows() - 1, TypeParam::cols() - 1));

    EXPECT_THROW(matrix.at(TypeParam::rows(), 0), std::out_of_range);
    EXPECT_THROW(matrix.at(0, TypeParam::cols()), std::out_of_range);
    EXPECT_THROW(matrix.at(TypeParam::rows(), TypeParam::cols()), std::out_of_range);
    EXPECT_THROW(matrix.at(TypeParam::rows() + 1, 0), std::out_of_range);
    EXPECT_THROW(matrix.at(0, TypeParam::cols() + 1), std::out_of_range);
}

TYPED_TEST(MatrixTest, ConstOutOfRangeAccess) {
    const TypeParam matrix;

    EXPECT_NO_THROW(matrix.at(0, 0));
    EXPECT_NO_THROW(matrix.at(TypeParam::rows() - 1, TypeParam::cols() - 1));

    EXPECT_THROW(matrix.at(TypeParam::rows(), 0), std::out_of_range);
    EXPECT_THROW(matrix.at(0, TypeParam::cols()), std::out_of_range);
    EXPECT_THROW(matrix.at(TypeParam::rows(), TypeParam::cols()), std::out_of_range);
    EXPECT_THROW(matrix.at(TypeParam::rows() + 1, 0), std::out_of_range);
    EXPECT_THROW(matrix.at(0, TypeParam::cols() + 1), std::out_of_range);
}

TYPED_TEST(MatrixTest, Equality) {
    TypeParam a;
    TypeParam b;

    fill_sequential(a);
    fill_sequential(b);

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    EXPECT_TRUE(a.strict_equal(b));
}

TYPED_TEST(MatrixTest, Inequality) {
    TypeParam a;
    TypeParam b;

    fill_sequential(a);
    fill_sequential(b);

    b(TypeParam::rows() - 1, TypeParam::cols() - 1) = 100;

    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
    EXPECT_FALSE(a.strict_equal(b));
}

TYPED_TEST(MatrixTest, SelfEquality) {
    TypeParam matrix;
    fill_sequential(matrix);

    EXPECT_TRUE(matrix == matrix);
    EXPECT_FALSE(matrix != matrix);
    EXPECT_TRUE(matrix.strict_equal(matrix));
}

TYPED_TEST(MatrixTest, CrossLayoutEquality) {
    using OtherMatrix = OppositeLayoutMatrix<TypeParam>;

    TypeParam a;
    OtherMatrix b;

    fill_sequential(a);
    fill_sequential(b);

    EXPECT_TRUE(a == b);
    EXPECT_TRUE(b == a);

    EXPECT_FALSE(a != b);
    EXPECT_FALSE(b != a);

    EXPECT_FALSE(a.strict_equal(b));
    EXPECT_FALSE(b.strict_equal(a));
}

TYPED_TEST(MatrixTest, CrossLayoutInequality) {
    using OtherMatrix = OppositeLayoutMatrix<TypeParam>;

    TypeParam a;
    OtherMatrix b;

    fill_sequential(a);
    fill_sequential(b);

    b(TypeParam::rows() - 1, TypeParam::cols() - 1) = 100;

    EXPECT_FALSE(a == b);
    EXPECT_FALSE(b == a);

    EXPECT_TRUE(a != b);
    EXPECT_TRUE(b != a);

    EXPECT_FALSE(a.strict_equal(b));
    EXPECT_FALSE(b.strict_equal(a));
}

TYPED_TEST(MatrixTest, Addition) {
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

TYPED_TEST(MatrixTest, Subtraction) {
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

TYPED_TEST(MatrixTest, ScalarMultiplication) {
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

TYPED_TEST(MatrixTest, ScalarDivision) {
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

TYPED_TEST(MatrixTest, CompoundAddition) {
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

TYPED_TEST(MatrixTest, CompoundSubtraction) {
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

TYPED_TEST(MatrixTest, CrossLayoutAddition) {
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

TYPED_TEST(MatrixTest, CrossLayoutSubtraction) {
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

TYPED_TEST(MatrixTest, CrossLayoutCompoundAddition) {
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

TYPED_TEST(MatrixTest, CrossLayoutCompoundSubtraction) {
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

TYPED_TEST(MatrixTest, SelfArithmetic) {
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

TYPED_TEST(MatrixTest, ArithmeticProperties) {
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

TYPED_TEST(MatrixTest, ChainedCompoundArithmetic) {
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

TYPED_TEST(MatrixTest, Transposed) {
    using Component = typename TypeParam::value_type;

    using ExpectedMatrix = Matrix<
        TypeParam::cols(), TypeParam::rows(),
        Component, TypeParam::layout()
    >;

    TypeParam a;
    fill_sequential(a);

    auto transposed = a.transposed();
    static_assert(std::is_same_v<decltype(transposed), ExpectedMatrix>);

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);

            const Component expected = static_cast<Component>(row * TypeParam::cols() + col + 1);
            EXPECT_EQ(transposed(col, row), expected);
            EXPECT_EQ(a(row, col), expected);
        }
    }

    EXPECT_TRUE(transposed.transposed() == a);
}

TYPED_TEST(MatrixIdentityTest, IdentityElements) {
    TypeParam matrix = TypeParam::identity();
    using Component = typename TypeParam::value_type;

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);
            EXPECT_EQ(matrix(row, col), static_cast<Component>(row == col ? 1 : 0));
        }
    }
}

TYPED_TEST(MatrixIdentityTest, IdentityStorageLayout) {
    TypeParam matrix = TypeParam::identity();
    using Component = typename TypeParam::value_type;

    const Component* data = matrix.data();
    for (std::size_t i = 0; i < TypeParam::size(); i++) {
        SCOPED_TRACE(testing::Message() << "Index: " << i);
        EXPECT_EQ(data[i], static_cast<Component>(i % (TypeParam::rows() + 1) == 0 ? 1 : 0));
    }
}

TYPED_TEST(MatrixIdentityTest, Transpose) {
    using Component = typename TypeParam::value_type;

    TypeParam a;
    fill_sequential(a);

    TypeParam copy = a;

    TypeParam& transposed = a.transpose();
    EXPECT_EQ(&transposed, &a);

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);

            const Component expected = static_cast<Component>(col * TypeParam::cols() + row + 1);
            EXPECT_EQ(a(row, col), expected);
        }
    }

    TypeParam& transposed_again = a.transpose();
    EXPECT_EQ(&transposed_again, &a);

    EXPECT_TRUE(copy == a);
}

TYPED_TEST(MatrixFloatingPointTest, NaNEquality) {
    using Component = typename TypeParam::value_type;

    const Component nan = std::numeric_limits<Component>::quiet_NaN();

    TypeParam a;
    TypeParam b;

    fill_sequential(a);
    fill_sequential(b);

    a(0, 0) = nan;
    b(0, 0) = nan;

    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
    EXPECT_TRUE(a != a);
    EXPECT_FALSE(a == a);

    EXPECT_FALSE(a.strict_equal(b));
    EXPECT_FALSE(a.strict_equal(a));

    b(0, 0) = 1;

    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
    EXPECT_FALSE(a.strict_equal(b));
    EXPECT_FALSE(a.strict_equal(a));
}

TYPED_TEST(MatrixFloatingPointTest, InfinityEquality) {
    using Component = typename TypeParam::value_type;

    const Component inf = std::numeric_limits<Component>::infinity();

    TypeParam a;
    TypeParam b;

    fill_sequential(a);
    fill_sequential(b);

    a(0, 0) = inf;
    b(0, 0) = inf;

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    EXPECT_TRUE(a.strict_equal(b));

    a(0, 0) = -inf;
    b(0, 0) = -inf;

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    EXPECT_TRUE(a.strict_equal(b));

    a(0, 0) = inf;
    b(0, 0) = -inf;

    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
    EXPECT_FALSE(a.strict_equal(b));

    a(0, 0) = inf;
    b(0, 0) = 1;

    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
    EXPECT_FALSE(a.strict_equal(b));
}

TYPED_TEST(MatrixFloatingPointTest, SignedZeroEquality) {
    using Component = typename TypeParam::value_type;

    const Component positive_zero = static_cast<Component>(0.0);
    const Component negative_zero = -positive_zero;
    EXPECT_TRUE(std::signbit(negative_zero));

    TypeParam a;
    TypeParam b;

    fill_sequential(a);
    fill_sequential(b);

    a(0, 0) = positive_zero;
    b(0, 0) = negative_zero;

    EXPECT_FALSE(std::signbit(a(0, 0)));
    EXPECT_TRUE(std::signbit(b(0, 0)));

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    EXPECT_TRUE(a.strict_equal(b));
}

TEST(MatrixConstructorTest, MixedNumericTypes) {
    Matrix<2, 2, double> matrix { 1, 2.5f, -3.75, 4.125L };
    EXPECT_DOUBLE_EQ(matrix(0, 0), 1.0);
    EXPECT_DOUBLE_EQ(matrix(0, 1), 2.5);
    EXPECT_DOUBLE_EQ(matrix(1, 0), -3.75);
    EXPECT_DOUBLE_EQ(matrix(1, 1), 4.125);
}