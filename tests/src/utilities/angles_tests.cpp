#include <genesis/utilities/approx_equal.hpp>
#include <genesis/utilities/angles.hpp>

#include <utilities/utilities_helpers.hpp>

#include <gtest/gtest.h>

#include <initializer_list>
#include <numbers>
#include <limits>
#include <cmath>

using namespace genesis::math;
using namespace genesis::math::tests;

TEST(AngleConversionTest, Float) { check_conversions<float>(); }
TEST(AngleConversionTest, Double) { check_conversions<double>(); }
TEST(AngleConversionTest, LongDouble) { check_conversions<long double>(); }

TEST(AngleConversionTest, RoundTrip) {
    for (const double degrees : { -720.0, -37.5, 0.0, 37.5, 720.0 }) {
        EXPECT_TRUE(approx_equal(radians_to_degrees(degrees_to_radians(degrees)), degrees));
    }
    for (const double radians : { -9.0, -0.25, 0.0, 0.25, 9.0 }) {
        EXPECT_TRUE(approx_equal(degrees_to_radians(radians_to_degrees(radians)), radians));
    }
}

TEST(WrapAngleTest, Float) { check_wrap<float>(); }
TEST(WrapAngleTest, Double) { check_wrap<double>(); }
TEST(WrapAngleTest, LongDouble) { check_wrap<long double>(); }

TEST(WrapAngleTest, HalfOpenInterval) {
    constexpr double pi = std::numbers::pi_v<double>;
    const double below = std::nextafter(pi, 0.0);
    const double above = std::nextafter(pi, std::numeric_limits<double>::infinity());
    const double negative_below = std::nextafter(-pi, -std::numeric_limits<double>::infinity());

    EXPECT_EQ(wrap_angle(below), below);
    EXPECT_LT(wrap_angle(above), 0.0);
    EXPECT_GT(wrap_angle(negative_below), 0.0);

    for (const double value : { -100.0, -pi, negative_below, 0.0, below, pi, above, 100.0 }) {
        const double wrapped = wrap_angle(value);
        EXPECT_GE(wrapped, -pi);
        EXPECT_LT(wrapped, pi);
        EXPECT_EQ(wrap_angle(wrapped), wrapped);
    }
}

TEST(WrapAngleTest, NonFiniteInput) {
    constexpr double inf = std::numeric_limits<double>::infinity();
    constexpr double nan = std::numeric_limits<double>::quiet_NaN();
    EXPECT_TRUE(std::isnan(wrap_angle(inf)));
    EXPECT_TRUE(std::isnan(wrap_angle(-inf)));
    EXPECT_TRUE(std::isnan(wrap_angle(nan)));
}
