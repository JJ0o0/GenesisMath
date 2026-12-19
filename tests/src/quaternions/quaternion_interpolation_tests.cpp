#include "genesis/vectors/vector3.hpp"
#include <genesis/quaternions/quaternion.hpp>
#include <genesis/utilities/constants.hpp>
#include <genesis/vectors/vector.hpp>

#include <quaternions/quaternion_helpers.hpp>

#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>

using namespace genesis::math;
using namespace genesis::math::tests;

TEST(QuaternionInterpolationTest, LerpMidpoint) {
    const Quaternion<float> a { 1.0f, 2.0f, 3.0f, 4.0f };
    const Quaternion<float> b { 5.0f, 6.0f, 7.0f, 8.0f };
    EXPECT_EQ(a.lerp(b, 0.5f), (Quaternion<float>{ 3.0f, 4.0f, 5.0f, 6.0f }));
}

TEST(QuaternionInterpolationTest, LerpEndpoints) {
    const Quaternion<float> a { 1.0f, 2.0f, 3.0f, 4.0f };
    const Quaternion<float> b { 5.0f, 6.0f, 7.0f, 8.0f };
    EXPECT_EQ(a.lerp(b, 0.0f), a);
    EXPECT_EQ(a.lerp(b, 1.0f), b);
}

TEST(QuaternionInterpolationTest, LerpExtrapolation) {
    const Quaternion<float> a { 1.0f, 2.0f, 3.0f, 4.0f };
    const Quaternion<float> b { 5.0f, 6.0f, 7.0f, 8.0f };
    EXPECT_EQ(a.lerp(b, -0.5f), (Quaternion<float>{ -1.0f, 0.0f, 1.0f, 2.0f }));
    EXPECT_EQ(a.lerp(b, 1.5f), (Quaternion<float>{ 7.0f, 8.0f, 9.0f, 10.0f }));
}

TEST(QuaternionInterpolationTest, NlerpMidpoint) {
    const Quaternion<float> a { 1.0f, 0.0f, 0.0f, 0.0f };
    const Quaternion<float> b { 0.0f, 0.0f, 0.0f, 1.0f };
    const Quaternion<float> nlerp = a.nlerp(b, 0.5f);
    const Quaternion<float> expected { 0.707106781f, 0.0f, 0.0f, 0.707106781f };

    expect_quaternion_near(nlerp, expected);
    EXPECT_NEAR(nlerp.magnitude(), 1.0f, 1e-6f);
}

TEST(QuaternionInterpolationTest, NlerpEndpoints) {
    const Quaternion<float> a { 1.0f, 0.0f, 0.0f, 0.0f };
    const Quaternion<float> b { 0.0f, 0.0f, 0.0f, 1.0f };

    expect_quaternion_near(a.nlerp(b, 0.0f), a);
    expect_quaternion_near(a.nlerp(b, 1.0f), b);
}

TEST(QuaternionInterpolationTest, NlerpPreservesUnitMagnitude) {
    const Quaternion<float> a { 1.0f, 0.0f, 0.0f, 0.0f };
    const Quaternion<float> b { 0.0f, 0.0f, 0.0f, 1.0f };

    const float factors[] {
        0.0f, 0.1f, 0.25f, 0.5f, 0.75f, 0.9f, 1.0f
    };

    for (float factor : factors) {
        const Quaternion<float> nlerp = a.nlerp(b, factor);
        EXPECT_NEAR(nlerp.magnitude(), 1.0f, 1e-6f) << "Interpolation factor: " << factor;
    }
}

TEST(QuaternionInterpolationTest, NlerpShortestPath) {
    const Quaternion<float> a { 1.0f, 0.0f, 0.0f, 0.0f };
    const Quaternion<float> b { -0.5f, 0.0f, 0.0f, -0.866025404f };
    const Quaternion<float> expected { 0.866025404f, 0.0f, 0.0f, 0.5f };
    const Quaternion<float> nlerp = a.nlerp(b, 0.5f);

    expect_quaternion_near(nlerp, expected);
    EXPECT_NEAR(nlerp.magnitude(), 1.0f, 1e-6f);
}

TEST(QuaternionInterpolationTest, SlerpMidpoint) {
    const Quaternion<float> a { 1.0f, 0.0f, 0.0f, 0.0f };
    const Quaternion<float> b { 0.0f, 0.0f, 0.0f, 1.0f };
    const Quaternion<float> expected { 0.707106781f, 0.0f, 0.0f, 0.707106781f };
    const Quaternion<float> slerp = a.slerp(b, 0.5f);

    expect_quaternion_near(slerp, expected);
    EXPECT_NEAR(slerp.magnitude(), 1.0f, 1e-6f);
}

TEST(QuaternionInterpolationTest, SlerpEndpoints) {
    const Quaternion<float> a { 1.0f, 0.0f, 0.0f, 0.0f };
    const Quaternion<float> b { 0.0f, 0.0f, 0.0f, 1.0f };
    expect_quaternion_near(a.slerp(b, 0.0f), a);
    expect_quaternion_near(a.slerp(b, 1.0f), b);
}

TEST(QuaternionInterpolationTest, SlerpPreservesUnitMagnitude) {
    const Quaternion<float> a { 1.0f, 0.0f, 0.0f, 0.0f };
    const Quaternion<float> b { 0.0f, 0.0f, 0.0f, 1.0f };

    const float factors[] {
        0.0f, 0.1f, 0.25f, 0.5f, 0.75f, 0.9f, 1.0f
    };

    for (float factor : factors) {
        const Quaternion<float> nlerp = a.slerp(b, factor);
        EXPECT_NEAR(nlerp.magnitude(), 1.0f, 1e-6f) << "Interpolation factor: " << factor;
    }
}

TEST(QuaternionInterpolationTest, SlerpShortestPath) {
    const Quaternion<float> a { 1.0f, 0.0f, 0.0f, 0.0f };
    const Quaternion<float> b { -0.5f, 0.0f, 0.0f, -0.866025404f };
    const Quaternion<float> expected { 0.965925826f, 0.0f, 0.0f, 0.258819045f };
    const Quaternion<float> slerp = a.slerp(b, 0.25f);

    expect_quaternion_near(slerp, expected);
    EXPECT_NEAR(slerp.magnitude(), 1.0f, 1e-6f);
}

TEST(QuaternionInterpolationTest, SlerpIdenticalQuaternions) {
    const Quaternion<float> q { 0.5f, -0.5f, 0.5f, -0.5f };
    
    const float factors[] {
        0.0f, 0.1f, 0.25f, 0.5f, 0.75f, 0.9f, 1.0f
    };

    for (float factor : factors) {
        const Quaternion<float> nlerp = q.slerp(q, factor);
        expect_quaternion_near(nlerp, q);
    }
}

TEST(QuaternionInterpolationTest, SlerpNearIdenticalQuaternions) {
    const Quaternion<float> a = Quaternion<float>::identity();

    const Quaternion<float> b = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 0.0f, 0.0f, 1.0f },
        0.01f
    );

    ASSERT_GT(a.dot(b), 0.9995f);

    const Quaternion<float> slerp = a.slerp(b, 0.5f);
    expect_quaternion_near(slerp, a.nlerp(b, 0.5f));
    EXPECT_NEAR(slerp.magnitude(), 1.0f, 1e-6f);
}

TEST(QuaternionInterpolationTest, SlerpOppositeQuaternions) {
    const Quaternion<float> a { 0.5f, -0.5f, 0.5f, -0.5f };
    const Quaternion<float> b = -a;

    ASSERT_FLOAT_EQ(a.dot(b), -1.0f);

    const float factors[] {
        0.0f, 0.1f, 0.25f, 0.5f, 0.75f, 0.9f, 1.0f
    };

    for (float factor : factors) {
        const Quaternion<float> slerp = a.slerp(b, factor);
        expect_quaternion_near(slerp, a);
        EXPECT_NEAR(slerp.magnitude(), 1.0f, 1e-6f);
    }
}

TEST(QuaternionInterpolationTest, SlerpConstantAngularVelocity) {
    const Quaternion<float> a { 1.0f, 0.0f, 0.0f, 0.0f };
    const Quaternion<float> b { 0.0f, 0.0f, 0.0f, 1.0f };

    const float factors[] {
       0.0f, 0.25f, 0.5f, 0.75f, 1.0f
    };

    for (float factor : factors) {
        const Quaternion<float> slerp = a.slerp(b, factor);
        const float expected_angle = factor * PI<float>;
        const float actual_angle = 2.0f * std::acos(std::clamp(slerp.w, -1.0f, 1.0f));
        EXPECT_NEAR(actual_angle, expected_angle, 1e-5f) << "Interpolation factor: " << factor;
    }
}

TEST(QuaternionInterpolationTest, SlerpNearThreshold) {
    const Quaternion<float> a = Quaternion<float>::identity();
    const Quaternion<float> b = Quaternion<float>::from_axis_angle(Vector3{0, 0, 1}, 0.08f);
    const float factor = 0.37f;
    ASSERT_LE(a.dot(b), 0.9995f);

    const Quaternion<float> slerp = a.slerp(b, factor);
    expect_quaternion_near(slerp, Quaternion<float>::from_axis_angle(Vector3{0, 0, 1}, 0.08f * factor));
    EXPECT_NEAR(slerp.magnitude(), 1.0f, 1e-6f);
}