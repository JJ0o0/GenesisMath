#include <genesis/quaternions/quaternion.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;

TEST(QuaternionNormalizationTest, Normalized) {
    const Quaternion<float> q { 1.0f, 2.0f, 2.0f, 4.0f };
    const Quaternion<float> q_normalized = q.normalized();

    EXPECT_FLOAT_EQ(q_normalized.magnitude(), 1.0f);
    EXPECT_FLOAT_EQ(q_normalized.w, 0.2f);
    EXPECT_FLOAT_EQ(q_normalized.x, 0.4f);
    EXPECT_FLOAT_EQ(q_normalized.y, 0.4f);
    EXPECT_FLOAT_EQ(q_normalized.z, 0.8f);
}

TEST(QuaternionNormalizationTest, Normalize) {
    Quaternion<float> q { 1.0f, 2.0f, 2.0f, 4.0f };

    Quaternion<float>& ref = q.normalize();
    EXPECT_EQ(&ref, &q);

    EXPECT_FLOAT_EQ(q.magnitude(), 1.0f);
    EXPECT_FLOAT_EQ(q.w, 0.2f);
    EXPECT_FLOAT_EQ(q.x, 0.4f);
    EXPECT_FLOAT_EQ(q.y, 0.4f);
    EXPECT_FLOAT_EQ(q.z, 0.8f);
}

TEST(QuaternionNormalizationTest, ZeroNormalized) {
    const Quaternion<float> q { 0.0f, 0.0f, 0.0f, 0.0f };
    const Quaternion<float> q_normalized = q.normalized();

    EXPECT_EQ(q_normalized, q);
}

TEST(QuaternionNormalizationTest, ZeroNormalize) {
    Quaternion<float> q { 0.0f, 0.0f, 0.0f, 0.0f };

    Quaternion<float>& ref = q.normalize();
    EXPECT_EQ(&ref, &q);

    EXPECT_EQ(q, (Quaternion<float>{ 0.0f, 0.0f, 0.0f, 0.0f }));
}

TEST(QuaternionNormalizationTest, AlreadyNormalized) {
    Quaternion<float> q { 0.5f, 0.5f, 0.5f, 0.5f };

    EXPECT_FLOAT_EQ(q.magnitude(), 1.0f);
    EXPECT_EQ(q.normalized(), q);

    q.normalize();
    EXPECT_EQ(q, (Quaternion<float>{ 0.5f, 0.5f, 0.5f, 0.5f }));
}