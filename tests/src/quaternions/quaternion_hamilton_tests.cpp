#include <genesis/quaternions/quaternion.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;

TEST(QuaternionHamiltonTest, Multiplication) {
    const Quaternion<float> a { 1.0f, 2.0f, 3.0f, 4.0f };
    const Quaternion<float> b { 5.0f, 6.0f, 7.0f, 8.0f };
    const Quaternion<float> mult = a * b;

    EXPECT_FLOAT_EQ(mult.w, -60.0f);
    EXPECT_FLOAT_EQ(mult.x, 12.0f);
    EXPECT_FLOAT_EQ(mult.y, 30.0f);
    EXPECT_FLOAT_EQ(mult.z, 24.0f);
}

TEST(QuaternionHamiltonTest, CompoundMultiplication) {
    Quaternion<float> a { 1.0f, 2.0f, 3.0f, 4.0f };
    const Quaternion<float> b { 5.0f, 6.0f, 7.0f, 8.0f };

    Quaternion<float>& ref = a *= b;
    EXPECT_EQ(&ref, &a);

    EXPECT_FLOAT_EQ(a.w, -60.0f);
    EXPECT_FLOAT_EQ(a.x, 12.0f);
    EXPECT_FLOAT_EQ(a.y, 30.0f);
    EXPECT_FLOAT_EQ(a.z, 24.0f);
}

TEST(QuaternionHamiltonTest, NonCommutativity) {
    const Quaternion<float> a { 1.0f, 2.0f, 3.0f, 4.0f };
    const Quaternion<float> b { 5.0f, 6.0f, 7.0f, 8.0f };

    const Quaternion<float> ab = a * b;
    const Quaternion<float> ba = b * a;

    EXPECT_FLOAT_EQ(ab.w, -60.0f);
    EXPECT_FLOAT_EQ(ab.x, 12.0f);
    EXPECT_FLOAT_EQ(ab.y, 30.0f);
    EXPECT_FLOAT_EQ(ab.z, 24.0f);

    EXPECT_FLOAT_EQ(ba.w, -60.0f);
    EXPECT_FLOAT_EQ(ba.x, 20.0f);
    EXPECT_FLOAT_EQ(ba.y, 14.0f);
    EXPECT_FLOAT_EQ(ba.z, 32.0f);
}

TEST(QuaternionHamiltonTest, LeftIdentity) {
    const Quaternion<float> q { 1.0f, 2.0f, 3.0f, 4.0f };
    const Quaternion<float> identity = Quaternion<float>::identity();
    const Quaternion<float> mult = identity * q;

    EXPECT_FLOAT_EQ(mult.w, 1.0f);
    EXPECT_FLOAT_EQ(mult.x, 2.0f);
    EXPECT_FLOAT_EQ(mult.y, 3.0f);
    EXPECT_FLOAT_EQ(mult.z, 4.0f);
}

TEST(QuaternionHamiltonTest, RightIdentity) {
    const Quaternion<float> q { 1.0f, 2.0f, 3.0f, 4.0f };
    const Quaternion<float> identity = Quaternion<float>::identity();
    const Quaternion<float> mult = q * identity;

    EXPECT_FLOAT_EQ(mult.w, 1.0f);
    EXPECT_FLOAT_EQ(mult.x, 2.0f);
    EXPECT_FLOAT_EQ(mult.y, 3.0f);
    EXPECT_FLOAT_EQ(mult.z, 4.0f);
}

TEST(QuaternionHamiltonTest, ZeroMultiplication) {
    const Quaternion<float> q { 1.0f, 2.0f, 3.0f, 4.0f };
    const Quaternion<float> z { 0.0f, 0.0f, 0.0f, 0.0f };

    const Quaternion<float> qz = q * z;
    const Quaternion<float> zq = z * q;

    EXPECT_FLOAT_EQ(qz.w, 0.0f);
    EXPECT_FLOAT_EQ(qz.x, 0.0f);
    EXPECT_FLOAT_EQ(qz.y, 0.0f);
    EXPECT_FLOAT_EQ(qz.z, 0.0f);

    EXPECT_FLOAT_EQ(zq.w, 0.0f);
    EXPECT_FLOAT_EQ(zq.x, 0.0f);
    EXPECT_FLOAT_EQ(zq.y, 0.0f);
    EXPECT_FLOAT_EQ(zq.z, 0.0f);
}

TEST(QuaternionHamiltonTest, SelfMultiplication) {
    Quaternion<float> q { 1.0f, 2.0f, 3.0f, 4.0f };

    Quaternion<float>& ref = q *= q;
    EXPECT_EQ(&ref, &q);

    EXPECT_FLOAT_EQ(q.w, -28.0f);
    EXPECT_FLOAT_EQ(q.x, 4.0f);
    EXPECT_FLOAT_EQ(q.y, 6.0f);
    EXPECT_FLOAT_EQ(q.z, 8.0f);
}

TEST(QuaternionHamiltonTest, Associativity) {
    const Quaternion<float> a { 1.0f, 2.0f, 3.0f, 4.0f };
    const Quaternion<float> b { 5.0f, 6.0f, 7.0f, 8.0f };
    const Quaternion<float> c { 2.0f, -1.0f, 3.0f, -2.0f };

    const Quaternion<float> left = (a * b) * c;
    const Quaternion<float> right = a * (b * c);

    EXPECT_FLOAT_EQ(left.w, -150.0f);
    EXPECT_FLOAT_EQ(left.x, -48.0f);
    EXPECT_FLOAT_EQ(left.y, -120.0f);
    EXPECT_FLOAT_EQ(left.z, 234.0f);

    EXPECT_FLOAT_EQ(right.w, -150.0f);
    EXPECT_FLOAT_EQ(right.x, -48.0f);
    EXPECT_FLOAT_EQ(right.y, -120.0f);
    EXPECT_FLOAT_EQ(right.z, 234.0f);
}

TEST(QuaternionHamiltonTest, BasisMultiplication) {
    const Quaternion<float> i { 0.0f, 1.0f, 0.0f, 0.0f };
    const Quaternion<float> j { 0.0f, 0.0f, 1.0f, 0.0f };
    const Quaternion<float> k { 0.0f, 0.0f, 0.0f, 1.0f };

    EXPECT_EQ(i * i, (Quaternion<float>{ -1.0f, 0.0f, 0.0f, 0.0f }));
    EXPECT_EQ(j * j, (Quaternion<float>{ -1.0f, 0.0f, 0.0f, 0.0f }));
    EXPECT_EQ(k * k, (Quaternion<float>{ -1.0f, 0.0f, 0.0f, 0.0f }));
    EXPECT_EQ(i * j, (Quaternion<float>{ 0.0f, 0.0f, 0.0f, 1.0f }));
    EXPECT_EQ(k * i, (Quaternion<float>{ 0.0f, 0.0f, 1.0f, 0.0f }));
    EXPECT_EQ(j * k, (Quaternion<float>{ 0.0f, 1.0f, 0.0f, 0.0f }));
    EXPECT_EQ(j * i, (Quaternion<float>{ 0.0f, 0.0f, 0.0f, -1.0f }));
    EXPECT_EQ(i * k, (Quaternion<float>{ 0.0f, 0.0f, -1.0f, 0.0f }));
    EXPECT_EQ(k * j, (Quaternion<float>{ 0.0f, -1.0f, 0.0f, 0.0f }));
}