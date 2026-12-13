#include <genesis/quaternions/quaternion.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;

TEST(QuaternionEqualityTest, Equality) {
    const Quaternion<float> a { 1.0f, -2.0f, 3.0f, -4.0f };
    const Quaternion<float> b { 1.0f, -2.0f, 3.0f, -4.0f };

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
}

TEST(QuaternionEqualityTest, Inequality) {
    const Quaternion<float> a { 1.0f, -2.0f, 3.0f, -4.0f };
    const Quaternion<float> b { 2.0f, -2.0f, 3.0f, -4.0f };
    const Quaternion<float> c { 1.0f, -3.0f, 3.0f, -4.0f };
    const Quaternion<float> d { 1.0f, -2.0f, 4.0f, -4.0f };
    const Quaternion<float> e { 1.0f, -2.0f, 3.0f, -5.0f };

    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);

    EXPECT_FALSE(a == c);
    EXPECT_TRUE(a != c);

    EXPECT_FALSE(a == d);
    EXPECT_TRUE(a != d);

    EXPECT_FALSE(a == e);
    EXPECT_TRUE(a != e);
}

TEST(QuaternionEqualityTest, NegatedQuaternionInequality) {
    const Quaternion<float> q { 0.5f, 0.5f, 0.5f, 0.5f };
    const Quaternion<float> q_neg = -q;

    EXPECT_FALSE(q == q_neg);
    EXPECT_TRUE(q != q_neg);
}

TEST(QuaternionEqualityTest, ApproximateEquality) {
    const Quaternion<float> a { 1.0f, -2.0f, 3.0f, -4.0f };
    const Quaternion<float> b { 1.0000001f, -2.0000002f, 3.0000002f, -4.0000005f };

    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a.approx_equal(b));
}

TEST(QuaternionEqualityTest, AbsoluteTolerance) {
    const Quaternion<float> a { 0.0f, 0.0f, 0.0f, 0.0f };
    const Quaternion<float> b { 0.0001f, -0.0001f, 0.0002f, -0.0002f };

    EXPECT_TRUE(a.approx_equal(b, 0.001f, 0.0f));
    EXPECT_FALSE(a.approx_equal(b, 0.00001f, 0.0f));
}

TEST(QuaternionEqualityTest, RelativeTolerance) {
    const Quaternion<float> a { 1000.0f, -2000.0f, 3000.0f, -4000.0f };
    const Quaternion<float> b { 1001.0f, -2002.0f, 3003.0f, -4004.0f };

    EXPECT_TRUE(a.approx_equal(b, 0.0f, 0.002f));
    EXPECT_FALSE(a.approx_equal(b, 0.0f, 0.0001f));
}

TEST(QuaternionEqualityTest, ApproximateInequality) {
    const Quaternion<float> a { 1.0f, 2.0f, 3.0f, 4.0f };
    const Quaternion<float> b { 1.01f, 2.0f, 3.0f, 4.0f };
    const Quaternion<float> c { 1.0f, 2.01f, 3.0f, 4.0f };
    const Quaternion<float> d { 1.0f, 2.0f, 3.01f, 4.0f };
    const Quaternion<float> e { 1.0f, 2.0f, 3.0f, 4.01f };

    EXPECT_FALSE(a.approx_equal(-a));
    EXPECT_FALSE(a.approx_equal(b));
    EXPECT_FALSE(a.approx_equal(c));
    EXPECT_FALSE(a.approx_equal(d));
    EXPECT_FALSE(a.approx_equal(e));
}