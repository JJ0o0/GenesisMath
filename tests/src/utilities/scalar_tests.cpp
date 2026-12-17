#include <genesis/utilities/scalar.hpp>

#include <utilities/utilities_helpers.hpp>

#include <gtest/gtest.h>
#include <initializer_list>

#include <limits>

using namespace genesis::math;
using namespace genesis::math::tests;

TEST(SaturateTest, Float) { check_saturation<float>(); }
TEST(SaturateTest, Double) { check_saturation<double>(); }
TEST(SaturateTest, LongDouble) { check_saturation<long double>(); }

TEST(SaturateTest, FiniteExtremes) {
    EXPECT_EQ(saturate(std::numeric_limits<float>::lowest()), 0.0f);
    EXPECT_EQ(saturate(std::numeric_limits<float>::max()), 1.0f);
}

TEST(SaturateTest, Idempotent) {
    for (const double value : { -2.0, 0.0, 0.25, 0.75, 1.0, 2.0 }) {
        EXPECT_EQ(saturate(saturate(value)), saturate(value));
    }
}
