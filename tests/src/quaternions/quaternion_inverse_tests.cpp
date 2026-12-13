#include <genesis/quaternions/quaternion.hpp>

#include <gtest/gtest.h>

#include <stdexcept>

using namespace genesis::math;

TEST(QuaternionInverseTest, Inverse) {
    const Quaternion<float> q { 1.0f, 2.0f, 2.0f, 4.0f };
    const Quaternion<float> inv_q = q.inverse();

    EXPECT_FLOAT_EQ(inv_q.w, 0.04f);
    EXPECT_FLOAT_EQ(inv_q.x, -0.08f);
    EXPECT_FLOAT_EQ(inv_q.y, -0.08f);
    EXPECT_FLOAT_EQ(inv_q.z, -0.16f);
}

TEST(QuaternionInverseTest, LeftInverse) {
    const Quaternion<float> q { 1.0f, 2.0f, 2.0f, 4.0f };
    const Quaternion<float> inv_q = q.inverse() * q;

    EXPECT_NEAR(inv_q.w, 1.0f, 1e-6f);
    EXPECT_NEAR(inv_q.x, 0.0f, 1e-6f);
    EXPECT_NEAR(inv_q.y, 0.0f, 1e-6f);
    EXPECT_NEAR(inv_q.z, 0.0f, 1e-6f);
}

TEST(QuaternionInverseTest, RightInverse) {
    const Quaternion<float> q { 1.0f, 2.0f, 2.0f, 4.0f };
    const Quaternion<float> inv_q = q * q.inverse();

    EXPECT_NEAR(inv_q.w, 1.0f, 1e-6f);
    EXPECT_NEAR(inv_q.x, 0.0f, 1e-6f);
    EXPECT_NEAR(inv_q.y, 0.0f, 1e-6f);
    EXPECT_NEAR(inv_q.z, 0.0f, 1e-6f);
}

TEST(QuaternionInverseTest, UnitQuaternionInverse) {
    const Quaternion<float> q { 0.5f, -0.5f, 0.5f, -0.5f };
    EXPECT_EQ(q.inverse(), q.conjugated());
}

TEST(QuaternionInverseTest, IdentityInverse) {
    const Quaternion<float> identity = Quaternion<float>::identity();
    EXPECT_EQ(identity.inverse(), identity);
}

TEST(QuaternionInverseTest, DoubleInverse) {
    const Quaternion<float> q { 1.0f, 2.0f, 2.0f, 4.0f };
    const Quaternion<float> inv_q = q.inverse().inverse();

    EXPECT_NEAR(inv_q.w, 1.0f, 1e-6f);
    EXPECT_NEAR(inv_q.x, 2.0f, 1e-6f);
    EXPECT_NEAR(inv_q.y, 2.0f, 1e-6f);
    EXPECT_NEAR(inv_q.z, 4.0f, 1e-6f);
}

TEST(QuaternionInverseTest, ZeroInverse) {
    const Quaternion<float> q { 0.0f, 0.0f, 0.0f, 0.0f };
    EXPECT_THROW(q.inverse(), std::domain_error);
}