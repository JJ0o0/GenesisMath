#include <matrices/matrix_fixtures.hpp>
#include <matrices/matrix_helpers.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;
using namespace genesis::math::tests;

TYPED_TEST_SUITE(SquareMatrixTest, SquareMatrixTypes);

TYPED_TEST(SquareMatrixTest, Trace) {
    using Component = typename TypeParam::value_type;
    constexpr std::size_t n = TypeParam::rows();

    TypeParam a;
    fill_sequential(a);

    const Component expected = static_cast<Component>(n * ((n * n) + 1) / 2);
    const Component result = a.trace();
    EXPECT_EQ(result, expected);
}