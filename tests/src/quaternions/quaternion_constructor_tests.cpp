#include <genesis/quaternions/quaternion.hpp>

#include <gtest/gtest.h>

using namespace genesis::math;

TEST(QuaternionConstructorTest, DefaultConstruction) {
    const Quaternion<float> q{};
    EXPECT_FLOAT_EQ(q.w, 1.0f);
    EXPECT_FLOAT_EQ(q.x, 0.0f);
    EXPECT_FLOAT_EQ(q.y, 0.0f);
    EXPECT_FLOAT_EQ(q.z, 0.0f);
}

TEST(QuaternionConstructorTest, ComponentConstruction) {
    const Quaternion<float> q { 1.5f, -2.0f, 3.5f, -4.0f };
    EXPECT_FLOAT_EQ(q.w, 1.5f);
    EXPECT_FLOAT_EQ(q.x, -2.0f);
    EXPECT_FLOAT_EQ(q.y, 3.5f);
    EXPECT_FLOAT_EQ(q.z, -4.0f);
}

TEST(QuaternionConstructorTest, DoubleConstruction) {
    const Quaternion<double> q { 1.123456789, -2.987654321, 3.141592653589793, -0.000000123456789 };
    EXPECT_DOUBLE_EQ(q.w, 1.123456789);
    EXPECT_DOUBLE_EQ(q.x, -2.987654321);
    EXPECT_DOUBLE_EQ(q.y, 3.141592653589793);
    EXPECT_DOUBLE_EQ(q.z, -0.000000123456789);
}

TEST(QuaternionConstructorTest, Identity) {
    const Quaternion<float> q = Quaternion<float>::identity();
    EXPECT_FLOAT_EQ(q.w, 1.0f);
    EXPECT_FLOAT_EQ(q.x, 0.0f);
    EXPECT_FLOAT_EQ(q.y, 0.0f);
    EXPECT_FLOAT_EQ(q.z, 0.0f);
}