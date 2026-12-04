#include <gtest/gtest.h>

#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>
#include <matrices/matrix_helpers.hpp>

#include <stdexcept>
#include <utility>
#include <cstddef>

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

template<typename T>
class MatrixTest : public testing::Test {};

template<typename T>
class MatrixIdentityTest : public testing::Test {};

TYPED_TEST_SUITE(MatrixTest, MatrixTypes);
TYPED_TEST_SUITE(MatrixIdentityTest, SquareMatrixTypes);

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

TEST(MatrixConstructorTest, MixedNumericTypes) {
    Matrix<2, 2, double> matrix { 1, 2.5f, -3.75, 4.125L };
    EXPECT_DOUBLE_EQ(matrix(0, 0), 1.0);
    EXPECT_DOUBLE_EQ(matrix(0, 1), 2.5);
    EXPECT_DOUBLE_EQ(matrix(1, 0), -3.75);
    EXPECT_DOUBLE_EQ(matrix(1, 1), 4.125);
}