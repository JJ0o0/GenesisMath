#pragma once

#include <genesis/quaternions/quaternion.hpp>

#include <gtest/gtest.h>
#include <concepts>

namespace genesis::math::tests {
    template<std::floating_point T>
    void expect_quaternion_near(
        const Quaternion<T>& actual,
        const Quaternion<T>& expected,
        T tolerance = static_cast<T>(1e-6L)
    ) {
        EXPECT_NEAR(actual.w, expected.w, tolerance);
        EXPECT_NEAR(actual.x, expected.x, tolerance);
        EXPECT_NEAR(actual.y, expected.y, tolerance);
        EXPECT_NEAR(actual.z, expected.z, tolerance);
    }

    template<std::floating_point T>
    void expect_equivalent_rotation(
        const Quaternion<T>& actual,
        const Quaternion<T>& expected,
        T tolerance = static_cast<T>(1e-6L)
    ) {
        if (actual.dot(expected) < T{}) {
            expect_quaternion_near(actual, -expected, tolerance);
        } else {
            expect_quaternion_near(actual, expected, tolerance);
        }
    }
}