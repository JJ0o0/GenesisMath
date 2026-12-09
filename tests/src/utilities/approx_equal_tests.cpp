#include <genesis/utilities/approx_equal.hpp>

#include <gtest/gtest.h>

#include <limits>

using namespace genesis::math;

using FloatingPointTypes = testing::Types<
    float,
    double,
    long double
>;

template<typename T>
class ApproxEqualTest : public testing::Test {};

TYPED_TEST_SUITE(ApproxEqualTest, FloatingPointTypes);

TYPED_TEST(ApproxEqualTest, ExactEquality) {
    using T = TypeParam;

    EXPECT_TRUE(approx_equal(T{1}, T{1}));
    EXPECT_TRUE(approx_equal(T{-1}, T{-1}));
    EXPECT_TRUE(approx_equal(T{}, -T{}));

    EXPECT_FALSE(approx_equal(T{1}, T{2}, T{}, T{}));
}

TYPED_TEST(ApproxEqualTest, AbsoluteTolerance) {
    using T = TypeParam;

    constexpr T tolerance = T{0.125};

    EXPECT_TRUE(approx_equal(
        T{}, T{0.0625}, tolerance, T{}
    ));

    EXPECT_TRUE(approx_equal(
        T{}, T{0.125}, tolerance, T{}
    ));

    EXPECT_FALSE(approx_equal(
        T{}, T{0.25}, tolerance, T{}
    ));

    EXPECT_TRUE(approx_equal(
        T{-0.0625}, T{0.0625}, tolerance, T{}
    ));

    EXPECT_FALSE(approx_equal(
        T{-0.125}, T{0.125}, tolerance, T{}
    ));
}

TYPED_TEST(ApproxEqualTest, RelativeTolerance) {
    using T = TypeParam;

    constexpr T tolerance = T{0.125};

    EXPECT_TRUE(approx_equal(
        T{1024}, T{960}, T{}, tolerance
    ));

    EXPECT_TRUE(approx_equal(
        T{1024}, T{896}, T{}, tolerance
    ));

    EXPECT_FALSE(approx_equal(
        T{1024}, T{768}, T{}, tolerance
    ));

    EXPECT_TRUE(approx_equal(
        T{-1024}, T{-960}, T{}, tolerance
    ));
}

TYPED_TEST(ApproxEqualTest, DefaultTolerances) {
    using T = TypeParam;

    constexpr T epsilon = std::numeric_limits<T>::epsilon();

    EXPECT_TRUE(approx_equal(T{1}, T{1} + epsilon));

    EXPECT_FALSE(approx_equal(
        T{1}, T{1} + T{32} * epsilon
    ));
}

TYPED_TEST(ApproxEqualTest, NonFiniteValues) {
    using T = TypeParam;

    constexpr T inf = std::numeric_limits<T>::infinity();
    constexpr T nan = std::numeric_limits<T>::quiet_NaN();

    EXPECT_TRUE(approx_equal(inf, inf));
    EXPECT_TRUE(approx_equal(-inf, -inf));

    EXPECT_FALSE(approx_equal(inf, -inf));
    EXPECT_FALSE(approx_equal(inf, T{1}));
    EXPECT_FALSE(approx_equal(T{1}, inf));

    EXPECT_FALSE(approx_equal(nan, nan));
    EXPECT_FALSE(approx_equal(nan, T{1}));
    EXPECT_FALSE(approx_equal(T{1}, nan));
}

TYPED_TEST(ApproxEqualTest, InvalidTolerances) {
    using T = TypeParam;

    constexpr T inf = std::numeric_limits<T>::infinity();
    constexpr T nan = std::numeric_limits<T>::quiet_NaN();

    EXPECT_FALSE(approx_equal(T{1}, T{1}, T{-1}, T{}));
    EXPECT_FALSE(approx_equal(T{1}, T{1}, T{}, T{-1}));

    EXPECT_FALSE(approx_equal(T{1}, T{1}, inf, T{}));
    EXPECT_FALSE(approx_equal(T{1}, T{1}, T{}, inf));

    EXPECT_FALSE(approx_equal(T{1}, T{1}, nan, T{}));
    EXPECT_FALSE(approx_equal(T{1}, T{1}, T{}, nan));
}

TYPED_TEST(ApproxEqualTest, ExtremeValues) {
    using T = TypeParam;

    constexpr T max = std::numeric_limits<T>::max();

    EXPECT_FALSE(approx_equal(max, -max, max, T{}));
    EXPECT_FALSE(approx_equal(max, -max, T{}, T{1}));

    EXPECT_TRUE(approx_equal(max, -max, T{}, T{2}));

    EXPECT_TRUE(approx_equal(max, T{}, max, T{}));
    EXPECT_TRUE(approx_equal(max, max / T{2}, T{}, T{0.5}));

    EXPECT_TRUE(approx_equal(max, -max, T{}, max));
}

TYPED_TEST(ApproxEqualTest, Symmetry) {
    using T = TypeParam;

    constexpr T a = T{1024};
    constexpr T b = T{960};
    constexpr T tolerance = T{0.125};

    EXPECT_EQ(
        approx_equal(a, b, T{}, tolerance),
        approx_equal(b, a, T{}, tolerance)
    );

    EXPECT_EQ(
        approx_equal(a, -b, T{}, tolerance),
        approx_equal(-b, a, T{}, tolerance)
    );
}

template<typename T>
constexpr bool check_constexpr_approx_equal() {
    constexpr T max = std::numeric_limits<T>::max();

    return (
        approx_equal(T{1}, T{1})
        && approx_equal(T{}, T{0.125}, T{0.125}, T{})
        && !approx_equal(T{}, T{0.25}, T{0.125}, T{})
        && approx_equal(T{1024}, T{896}, T{}, T{0.125})
        && !approx_equal(T{1024}, T{768}, T{}, T{0.125})
        && !approx_equal(max, -max, max, T{})
        && approx_equal(max, -max, T{}, T{2})
        && !approx_equal(T{1}, T{1}, T{-1}, T{})
    );
}

static_assert(
    check_constexpr_approx_equal<float>(),
    "Float approximate comparison must support constant evaluation"
);

static_assert(
    check_constexpr_approx_equal<double>(),
    "Double approximate comparison must support constant evaluation"
);

static_assert(
    check_constexpr_approx_equal<long double>(),
    "Long double approximate comparison must support constant evaluation"
);

static_assert(
    noexcept(approx_equal(1.0f, 1.0f))
    && noexcept(approx_equal(1.0, 1.0))
    && noexcept(approx_equal(1.0L, 1.0L)),
    "Approximate comparison must be noexcept"
);

template<typename T>
concept HasApproxEqual = requires(T a, T b) {
    { approx_equal(a, b) } noexcept -> std::same_as<bool>;
};

static_assert(
    HasApproxEqual<float>
    && HasApproxEqual<double>
    && HasApproxEqual<long double>,
    "Approximate comparison must support floating-point types"
);

static_assert(
    !HasApproxEqual<int>
    && !HasApproxEqual<unsigned int>
    && !HasApproxEqual<bool>,
    "Approximate comparison must reject integral types"
);