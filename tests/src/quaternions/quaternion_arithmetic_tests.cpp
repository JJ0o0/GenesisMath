#include <genesis/quaternions/quaternion.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;

TEST(QuaternionArithmeticTest, Addition) {
    const Quaternion<float> a { 1.0f, 2.0f, 3.0f, 4.0f };
    const Quaternion<float> b { 5.0f, -2.0f, 1.0f, -3.0f };
    const Quaternion<float> sum = a + b;
    EXPECT_FLOAT_EQ(sum.w, 6.0f);
    EXPECT_FLOAT_EQ(sum.x, 0.0f);
    EXPECT_FLOAT_EQ(sum.y, 4.0f);
    EXPECT_FLOAT_EQ(sum.z, 1.0f);
}

TEST(QuaternionArithmeticTest, Subtraction) {
    const Quaternion<float> a { 1.0f, 2.0f, 3.0f, 4.0f };
    const Quaternion<float> b { 5.0f, -2.0f, 1.0f, -3.0f };
    const Quaternion<float> sub = a - b;
    EXPECT_FLOAT_EQ(sub.w, -4.0f);
    EXPECT_FLOAT_EQ(sub.x, 4.0f);
    EXPECT_FLOAT_EQ(sub.y, 2.0f);
    EXPECT_FLOAT_EQ(sub.z, 7.0f);
}

TEST(QuaternionArithmeticTest, ScalarMultiplication) {
    const Quaternion<float> q { 1.0f, -2.0f, 3.0f, -4.0f };
    const Quaternion<float> mult = q * 2.5f;
    EXPECT_FLOAT_EQ(mult.w, 2.5f);
    EXPECT_FLOAT_EQ(mult.x, -5.0f);
    EXPECT_FLOAT_EQ(mult.y, 7.5f);
    EXPECT_FLOAT_EQ(mult.z, -10.0f);
}

TEST(QuaternionArithmeticTest, ReverseScalarMultiplication) {
    const Quaternion<float> q { 1.0f, -2.0f, 3.0f, -4.0f };
    const Quaternion<float> mult = 2.5f * q;
    EXPECT_FLOAT_EQ(mult.w, 2.5f);
    EXPECT_FLOAT_EQ(mult.x, -5.0f);
    EXPECT_FLOAT_EQ(mult.y, 7.5f);
    EXPECT_FLOAT_EQ(mult.z, -10.0f);
}

TEST(QuaternionArithmeticTest, ScalarDivision) {
    const Quaternion<float> q { 2.0f, -4.0f, 6.0f, -8.0f };
    const Quaternion<float> div = q / 2.0f;
    EXPECT_FLOAT_EQ(div.w, 1.0f);
    EXPECT_FLOAT_EQ(div.x, -2.0f);
    EXPECT_FLOAT_EQ(div.y, 3.0f);
    EXPECT_FLOAT_EQ(div.z, -4.0f);
}

TEST(QuaternionArithmeticTest, UnaryNegation) {
    const Quaternion<float> q { 1.0f, -2.0f, 3.0f, -4.0f };
    const Quaternion<float> negation = -q;
    EXPECT_FLOAT_EQ(negation.w, -1.0f);
    EXPECT_FLOAT_EQ(negation.x, 2.0f);
    EXPECT_FLOAT_EQ(negation.y, -3.0f);
    EXPECT_FLOAT_EQ(negation.z, 4.0f);
}

TEST(QuaternionArithmeticTest, CompoundAddition) {
    Quaternion<float> a { 1.0f, 2.0f, 3.0f, 4.0f };
    const Quaternion<float> b { 5.0f, -2.0f, 1.0f, -3.0f };
    
    Quaternion<float>& ref = a += b;
    EXPECT_EQ(&ref, &a);

    EXPECT_FLOAT_EQ(a.w, 6.0f);
    EXPECT_FLOAT_EQ(a.x, 0.0f);
    EXPECT_FLOAT_EQ(a.y, 4.0f);
    EXPECT_FLOAT_EQ(a.z, 1.0f);
}

TEST(QuaternionArithmeticTest, CompoundSubtraction) {
    Quaternion<float> a { 1.0f, 2.0f, 3.0f, 4.0f };
    const Quaternion<float> b { 5.0f, -2.0f, 1.0f, -3.0f };
    
    Quaternion<float>& ref = a -= b;
    EXPECT_EQ(&ref, &a);

    EXPECT_FLOAT_EQ(a.w, -4.0f);
    EXPECT_FLOAT_EQ(a.x, 4.0f);
    EXPECT_FLOAT_EQ(a.y, 2.0f);
    EXPECT_FLOAT_EQ(a.z, 7.0f);
}

TEST(QuaternionArithmeticTest, CompoundScalarMultiplication) {
    Quaternion<float> q { 1.0f, -2.0f, 3.0f, -4.0f };
    
    Quaternion<float>& ref = q *= 2.5f;
    EXPECT_EQ(&ref, &q);

    EXPECT_FLOAT_EQ(q.w, 2.5f);
    EXPECT_FLOAT_EQ(q.x, -5.0f);
    EXPECT_FLOAT_EQ(q.y, 7.5f);
    EXPECT_FLOAT_EQ(q.z, -10.0f);
}

TEST(QuaternionArithmeticTest, CompoundScalarDivision) {
    Quaternion<float> q { 2.0f, -4.0f, 6.0f, -8.0f };
    
    Quaternion<float>& ref = q /= 2.0f;
    EXPECT_EQ(&ref, &q);

    EXPECT_FLOAT_EQ(q.w, 1.0f);
    EXPECT_FLOAT_EQ(q.x, -2.0f);
    EXPECT_FLOAT_EQ(q.y, 3.0f);
    EXPECT_FLOAT_EQ(q.z, -4.0f);
}