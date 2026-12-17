#include <genesis/utilities/interpolation.hpp>
#include <genesis/utilities/approx_equal.hpp>

#include <gtest/gtest.h>

#include <initializer_list>
#include <cmath>

using namespace genesis::math;

TEST(InverseLerpTest, EndpointsAndInterior) {
    EXPECT_EQ(inverse_lerp(20.0f, 60.0f, 20.0f), 0.0f);
    EXPECT_EQ(inverse_lerp(20.0f, 60.0f, 30.0f), 0.25f);
    EXPECT_EQ(inverse_lerp(20.0f, 60.0f, 40.0f), 0.5f);
    EXPECT_EQ(inverse_lerp(20.0f, 60.0f, 60.0f), 1.0f);
}

TEST(InverseLerpTest, Extrapolation) {
    EXPECT_EQ(inverse_lerp(0.0, 10.0, -5.0), -0.5);
    EXPECT_EQ(inverse_lerp(0.0, 10.0, 15.0), 1.5);
}

TEST(InverseLerpTest, ReversedRange) {
    EXPECT_EQ(inverse_lerp(60.0, 20.0, 60.0), 0.0);
    EXPECT_EQ(inverse_lerp(60.0, 20.0, 30.0), 0.75);
    EXPECT_EQ(inverse_lerp(60.0, 20.0, 20.0), 1.0);
}

TEST(InverseLerpTest, DegenerateRange) {
    EXPECT_EQ(inverse_lerp(5.0, 5.0, 5.0), 0.0);
    EXPECT_EQ(inverse_lerp(5.0, 5.0, -10.0), 0.0);
    EXPECT_EQ(inverse_lerp(5.0, 5.0, 15.0), 0.0);
}

TEST(InverseLerpTest, InvertsLinearInterpolation) {
    for (const double t : { -0.5, 0.0, 0.25, 0.5, 1.0, 1.5 }) {
        EXPECT_TRUE(approx_equal(inverse_lerp(-3.0, 5.0, std::lerp(-3.0, 5.0, t)), t));
    }
}

TEST(RemapTest, EndpointsAndInterior) {
    EXPECT_EQ(remap(20.0, 20.0, 60.0, 0.0, 100.0), 0.0);
    EXPECT_EQ(remap(30.0, 20.0, 60.0, 0.0, 100.0), 25.0);
    EXPECT_EQ(remap(60.0, 20.0, 60.0, 0.0, 100.0), 100.0);
    EXPECT_EQ(remap(0.0, -1.0, 1.0, 10.0, 30.0), 20.0);
}

TEST(RemapTest, Extrapolation) {
    EXPECT_EQ(remap(-5.0, 0.0, 10.0, 0.0, 100.0), -50.0);
    EXPECT_EQ(remap(15.0, 0.0, 10.0, 0.0, 100.0), 150.0);
}

TEST(RemapTest, ReversedRanges) {
    EXPECT_EQ(remap(2.0, 8.0, 0.0, 0.0, 100.0), 75.0);
    EXPECT_EQ(remap(2.0, 0.0, 8.0, 100.0, 0.0), 75.0);
    EXPECT_EQ(remap(2.0, 8.0, 0.0, 100.0, 0.0), 25.0);
}

TEST(RemapTest, DegenerateSourceOrDestination) {
    EXPECT_EQ(remap(100.0, 3.0, 3.0, -7.0, 9.0), -7.0);
    EXPECT_EQ(remap(-100.0, 3.0, 3.0, -7.0, 9.0), -7.0);
    EXPECT_EQ(remap(0.5, 0.0, 1.0, 7.0, 7.0), 7.0);
}

TEST(SmoothstepTest, CubicValues) {
    EXPECT_EQ(smoothstep(0.0, 1.0, 0.0), 0.0);
    EXPECT_EQ(smoothstep(0.0, 1.0, 0.25), 0.15625);
    EXPECT_EQ(smoothstep(0.0, 1.0, 0.5), 0.5);
    EXPECT_EQ(smoothstep(0.0, 1.0, 0.75), 0.84375);
    EXPECT_EQ(smoothstep(0.0, 1.0, 1.0), 1.0);
}

TEST(SmoothstepTest, NonUnitAndReversedRanges) {
    EXPECT_EQ(smoothstep(20.0, 60.0, 30.0), 0.15625);
    EXPECT_EQ(smoothstep(60.0, 20.0, 30.0), 0.84375);
}

TEST(SmoothstepTest, ClampingAndDegenerateRange) {
    EXPECT_EQ(smoothstep(0.0, 1.0, -10.0), 0.0);
    EXPECT_EQ(smoothstep(0.0, 1.0, 10.0), 1.0);
    EXPECT_EQ(smoothstep(1.0, 0.0, 2.0), 0.0);
    EXPECT_EQ(smoothstep(1.0, 0.0, -1.0), 1.0);
    EXPECT_EQ(smoothstep(2.0, 2.0, 10.0), 0.0);
}

TEST(SmootherstepTest, QuinticValues) {
    EXPECT_EQ(smootherstep(0.0, 1.0, 0.0), 0.0);
    EXPECT_EQ(smootherstep(0.0, 1.0, 0.25), 0.103515625);
    EXPECT_EQ(smootherstep(0.0, 1.0, 0.5), 0.5);
    EXPECT_EQ(smootherstep(0.0, 1.0, 0.75), 0.896484375);
    EXPECT_EQ(smootherstep(0.0, 1.0, 1.0), 1.0);
}

TEST(SmootherstepTest, NonUnitAndReversedRanges) {
    EXPECT_EQ(smootherstep(20.0, 60.0, 30.0), 0.103515625);
    EXPECT_EQ(smootherstep(60.0, 20.0, 30.0), 0.896484375);
}

TEST(SmootherstepTest, ClampingAndDegenerateRange) {
    EXPECT_EQ(smootherstep(0.0, 1.0, -10.0), 0.0);
    EXPECT_EQ(smootherstep(0.0, 1.0, 10.0), 1.0);
    EXPECT_EQ(smootherstep(1.0, 0.0, 2.0), 0.0);
    EXPECT_EQ(smootherstep(1.0, 0.0, -1.0), 1.0);
    EXPECT_EQ(smootherstep(2.0, 2.0, 10.0), 0.0);
}

TEST(InterpolationTest, MonotonicAndSymmetric) {
    double previous_smooth = 0.0;
    double previous_smoother = 0.0;
    for (int i = 0; i <= 16; ++i) {
        const double t = i / 16.0;
        const double s = smoothstep(0.0, 1.0, t);
        const double ss = smootherstep(0.0, 1.0, t);
        EXPECT_GE(s, previous_smooth);
        EXPECT_GE(ss, previous_smoother);
        EXPECT_TRUE(approx_equal(s + smoothstep(0.0, 1.0, 1.0 - t), 1.0));
        EXPECT_TRUE(approx_equal(ss + smootherstep(0.0, 1.0, 1.0 - t), 1.0));
        previous_smooth = s;
        previous_smoother = ss;
    }
}
