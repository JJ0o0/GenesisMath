#include <matrices/matrix_fixtures.hpp>
#include <matrices/matrix_helpers.hpp>

#include <cstddef>
#include <type_traits>

using namespace genesis::math;
using namespace genesis::math::tests;

TYPED_TEST_SUITE(MatrixTransposeTest, MatrixTypes);
TYPED_TEST_SUITE(SquareMatrixTest, SquareMatrixTypes);

TYPED_TEST(MatrixTransposeTest, Transposed) {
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

TYPED_TEST(SquareMatrixTest, Transpose) {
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
