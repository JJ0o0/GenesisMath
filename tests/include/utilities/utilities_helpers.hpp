#pragma once

#include <genesis/vectors/vector.hpp>

#include <gtest/gtest.h>

#include <numbers>

namespace genesis::math::tests {
    template<typename T>
    void check_conversions() {
        constexpr T pi = std::numbers::pi_v<T>;
        EXPECT_EQ(degrees_to_radians(T{0}), T{0});
        EXPECT_TRUE(approx_equal(degrees_to_radians(T{90}), pi / T{2}));
        EXPECT_TRUE(approx_equal(degrees_to_radians(T{180}), pi));
        EXPECT_TRUE(approx_equal(degrees_to_radians(T{-90}), -pi / T{2}));
        EXPECT_TRUE(approx_equal(degrees_to_radians(T{720}), T{4} * pi));

        EXPECT_EQ(radians_to_degrees(T{0}), T{0});
        EXPECT_TRUE(approx_equal(radians_to_degrees(pi / T{2}), T{90}));
        EXPECT_TRUE(approx_equal(radians_to_degrees(pi), T{180}));
        EXPECT_TRUE(approx_equal(radians_to_degrees(-pi / T{2}), T{-90}));
        EXPECT_TRUE(approx_equal(radians_to_degrees(T{4} * pi), T{720}));
    }

    template<typename T>
    void check_wrap() {
        constexpr T pi = std::numbers::pi_v<T>;
        constexpr T two_pi = T{2} * pi;
        EXPECT_EQ(wrap_angle(T{0}), T{0});
        EXPECT_EQ(wrap_angle(pi), -pi);
        EXPECT_EQ(wrap_angle(-pi), -pi);
        EXPECT_EQ(wrap_angle(two_pi), T{0});
        EXPECT_EQ(wrap_angle(-two_pi), T{0});
        EXPECT_TRUE(approx_equal(wrap_angle(pi / T{4}), pi / T{4}));
        EXPECT_TRUE(approx_equal(wrap_angle(-pi / T{4}), -pi / T{4}));
        EXPECT_TRUE(approx_equal(wrap_angle(T{3} * pi / T{2}), -pi / T{2}));
        EXPECT_TRUE(approx_equal(wrap_angle(-T{3} * pi / T{2}), pi / T{2}));
        EXPECT_TRUE(approx_equal(wrap_angle(T{9} * pi / T{2}), pi / T{2}));
        EXPECT_TRUE(approx_equal(wrap_angle(-T{9} * pi / T{2}), -pi / T{2}));
    }

    template<std::size_t N, Numeric T>
    void expect_vector(
        const std::optional<Vector<N, T>>& actual,
        const Vector<N, T>& expected
    ) {
        ASSERT_TRUE(actual.has_value());
        for (std::size_t i = 0; i < N; ++i) {
            EXPECT_TRUE(approx_equal((*actual)[i], expected[i])) << "component " << i;
        }
    }

    template<std::floating_point T>
    void check_angles() {
        using V = Vector<2, T>;
        constexpr T pi = std::numbers::pi_v<T>;
        const auto zero = angle_between(V{ 1, 0 }, V{ 3, 0 });
        const auto right = angle_between(V{ 3, 0 }, V{ 0, 7 });
        const auto straight = angle_between(V{ 1, 0 }, V{ -3, 0 });
        const auto acute = angle_between(V{ 1, 0 }, V{ 1, 1 });
        ASSERT_TRUE(zero && right && straight && acute);
        EXPECT_EQ(*zero, T{0});
        EXPECT_TRUE(approx_equal(*right, pi / T{2}));
        EXPECT_TRUE(approx_equal(*straight, pi));
        EXPECT_TRUE(approx_equal(*acute, pi / T{4}));
    }

    template<std::floating_point T>
    void check_refraction() {
        using V = Vector<2, T>;
        const V incident { T{3}, T{-4} };
        const V normal { T{0}, T{2} };
        // sin(theta2) = eta * sin(theta1) = 0.5 * 0.6 = 0.3.
        const V expected { T{3} / T{10}, -std::sqrt(T{91} / T{100}) };
        const auto result = refract(incident, normal, T{0.5});
        expect_vector(result, expected);
        ASSERT_TRUE(result.has_value());
        EXPECT_TRUE(approx_equal(result->magnitude(), T{1}));
    }

    template<typename T>
    void check_saturation() {
        EXPECT_EQ(saturate(T{-100}), T{0});
        EXPECT_EQ(saturate(T{0}), T{0});
        EXPECT_EQ(saturate(T{0.25}), T{0.25});
        EXPECT_EQ(saturate(T{0.75}), T{0.75});
        EXPECT_EQ(saturate(T{1}), T{1});
        EXPECT_EQ(saturate(T{100}), T{1});
    }
}