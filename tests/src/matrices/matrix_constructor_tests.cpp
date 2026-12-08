#include <matrices/matrix_fixtures.hpp>
#include <matrices/matrix_helpers.hpp>

#include <cstddef>
#include <utility>

using namespace genesis::math;
using namespace genesis::math::tests;

TYPED_TEST_SUITE(MatrixConstructionTest, MatrixTypes);

TYPED_TEST(MatrixConstructionTest, DefaultInitialization) {
    TypeParam matrix;
    using Component = typename TypeParam::value_type;

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);
            EXPECT_EQ(matrix(row, col), Component{});
        }
    }
}

TYPED_TEST(MatrixConstructionTest, VariadicInitialization) {
    TypeParam matrix = make_sequential_matrix<TypeParam>(std::make_index_sequence<TypeParam::size()>());
    using Component = typename TypeParam::value_type;

    for (std::size_t row = 0; row < TypeParam::rows(); row++) {
        for (std::size_t col = 0; col < TypeParam::cols(); col++) {
            SCOPED_TRACE(testing::Message() << "Row: " << row << ", Col: " << col);
            EXPECT_EQ(matrix(row, col), static_cast<Component>(row * TypeParam::cols() + col + 1));
        }
    }
}

TYPED_TEST(MatrixConstructionTest, CopyConstruction) {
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

TYPED_TEST(MatrixConstructionTest, MoveConstruction) {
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

TYPED_TEST(MatrixConstructionTest, VariadicStorageLayout) {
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

TEST(MatrixConstructorTest, MixedNumericTypes) {
    Matrix<2, 2, double> matrix { 1, 2.5f, -3.75, 4.125L };
    EXPECT_DOUBLE_EQ(matrix(0, 0), 1.0);
    EXPECT_DOUBLE_EQ(matrix(0, 1), 2.5);
    EXPECT_DOUBLE_EQ(matrix(1, 0), -3.75);
    EXPECT_DOUBLE_EQ(matrix(1, 1), 4.125);
}
