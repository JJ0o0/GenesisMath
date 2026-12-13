#include <genesis/quaternions/quaternion.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;

TEST(QuaternionGeometryTest, Conjugate) {
    const Quaternion<float> q { 1.0f, -2.0f, 3.0f, -4.0f };
    EXPECT_EQ(q.conjugated(), (Quaternion<float>{ 1.0f, 2.0f, -3.0f, 4.0f }));
}

TEST(QuaternionGeometryTest, DoubleConjugate) {
    const Quaternion<float> q { 1.0f, -2.0f, 3.0f, -4.0f };
    const Quaternion<float> conjugated = q.conjugated();
    EXPECT_EQ(conjugated.conjugated(), q);
}

TEST(QuaternionGeometryTest, MagnitudeSquared) {
    const Quaternion<float> q { 1.0f, -2.0f, 3.0f, -4.0f };
    EXPECT_FLOAT_EQ(q.magnitude_squared(), 30.0f);
}

TEST(QuaternionGeometryTest, Magnitude) {
    const Quaternion<float> q { 1.0f, -2.0f, 3.0f, -4.0f };
    EXPECT_FLOAT_EQ(q.magnitude(), 5.477225575f);
}

TEST(QuaternionGeometryTest, ZeroMagnitude) {
    const Quaternion<float> q { 0.0f, 0.0f, 0.0f, 0.0f };
    EXPECT_FLOAT_EQ(q.magnitude_squared(), 0.0f);
    EXPECT_FLOAT_EQ(q.magnitude(), 0.0f);
}

TEST(QuaternionGeometryTest, DotProduct) {
    const Quaternion<float> a { 1.0f, -2.0f, 3.0f, -4.0f };
    const Quaternion<float> b { 5.0f, 6.0f, -7.0f, -8.0f };
    EXPECT_FLOAT_EQ(a.dot(b), 4.0f);
}

TEST(QuaternionGeometryTest, DotCommutativity) {
    const Quaternion<float> a { 1.0f, -2.0f, 3.0f, -4.0f };
    const Quaternion<float> b { 5.0f, 6.0f, -7.0f, -8.0f };
    EXPECT_FLOAT_EQ(a.dot(b), 4.0f);
    EXPECT_FLOAT_EQ(b.dot(a), 4.0f);
}

TEST(QuaternionGeometryTest, ConjugateProduct) {
    const Quaternion<float> q { 1.0f, -2.0f, 3.0f, -4.0f };
    EXPECT_EQ(q * q.conjugated(), (Quaternion<float>{ 30.0f, 0.0f, 0.0f, 0.0f }));
    EXPECT_EQ(q.conjugated() * q, (Quaternion<float>{ 30.0f, 0.0f, 0.0f, 0.0f }));
}