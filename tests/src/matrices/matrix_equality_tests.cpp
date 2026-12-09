#include <matrices/matrix_fixtures.hpp>
#include <matrices/matrix_helpers.hpp>

#include <limits>
#include <cmath>

using namespace genesis::math;
using namespace genesis::math::tests;

TYPED_TEST_SUITE(MatrixEqualityTest, MatrixTypes);
TYPED_TEST_SUITE(MatrixFloatingPointTest, FloatingPointMatrixTypes);

TYPED_TEST(MatrixEqualityTest, Equality) {
    TypeParam a;
    TypeParam b;

    fill_sequential(a);
    fill_sequential(b);

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    EXPECT_TRUE(a.strict_equal(b));
}

TYPED_TEST(MatrixEqualityTest, Inequality) {
    TypeParam a;
    TypeParam b;

    fill_sequential(a);
    fill_sequential(b);

    b(TypeParam::rows() - 1, TypeParam::cols() - 1) = 100;

    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
    EXPECT_FALSE(a.strict_equal(b));
}

TYPED_TEST(MatrixEqualityTest, SelfEquality) {
    TypeParam matrix;
    fill_sequential(matrix);

    EXPECT_TRUE(matrix == matrix);
    EXPECT_FALSE(matrix != matrix);
    EXPECT_TRUE(matrix.strict_equal(matrix));
}

TYPED_TEST(MatrixEqualityTest, CrossLayoutEquality) {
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

TYPED_TEST(MatrixEqualityTest, CrossLayoutInequality) {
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

TEST(MatrixApproximateEqualityTest, CrossLayout) {
    const Matrix<2, 3, float, MatrixLayout::ColumnMajor> a {
        1, 2, 3,
        4, 5, 6
    };

    Matrix<2, 3, float, MatrixLayout::RowMajor> b {
        1.0625f, 2.0625f, 3.0625f,
        4.0625f, 5.0625f, 6.0625f
    };

    EXPECT_TRUE(a.approx_equal(a));

    EXPECT_TRUE(a.approx_equal(b, 0.125f, 0.0f));
    EXPECT_TRUE(b.approx_equal(a, 0.125f, 0.0f));

    EXPECT_FALSE(a.approx_equal(b, 0.03125f, 0.0f));

    b(1, 2) = 100.0f;

    EXPECT_FALSE(a.approx_equal(b, 0.125f, 0.0f));
}