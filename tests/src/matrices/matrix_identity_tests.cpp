#include <matrices/matrix_fixtures.hpp>
#include <matrices/matrix_helpers.hpp>

#include <cstddef>

using namespace genesis::math;
using namespace genesis::math::tests;

TYPED_TEST_SUITE(MatrixIdentityTest, SquareMatrixTypes);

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
