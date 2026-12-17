#pragma once

#include <genesis/vectors/vector3.hpp>
#include <gtest/gtest.h>

namespace genesis::math::tests {
    inline void expect_vector3(const Vector3& actual, const Vector3& expected) {
        EXPECT_NEAR(actual.x, expected.x, 1e-5f);
        EXPECT_NEAR(actual.y, expected.y, 1e-5f);
        EXPECT_NEAR(actual.z, expected.z, 1e-5f);
    }
}