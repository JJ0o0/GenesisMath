#include <genesis/quaternions/quaternion.hpp>

#include <gtest/gtest.h>
#include <stdexcept>

using namespace genesis::math;

TEST(QuaternionAccessTest, IndexReadAccess) {
    const Quaternion<float> q { 1.0f, 2.0f, 3.0f, 4.0f };
    EXPECT_FLOAT_EQ(q[0], 1.0f);
    EXPECT_FLOAT_EQ(q[1], 2.0f);
    EXPECT_FLOAT_EQ(q[2], 3.0f);
    EXPECT_FLOAT_EQ(q[3], 4.0f);
}

TEST(QuaternionAccessTest, IndexWriteAccess) {
    Quaternion<float> q {};
    q[0] = 2.5f;
    q[1] = -3.0f;
    q[2] = 4.5f;
    q[3] = -5.0f;

    EXPECT_FLOAT_EQ(q.w, 2.5f);
    EXPECT_FLOAT_EQ(q.x, -3.0f);
    EXPECT_FLOAT_EQ(q.y, 4.5f);
    EXPECT_FLOAT_EQ(q.z, -5.0f);
}

TEST(QuaternionAccessTest, AtReadAccess) {
    const Quaternion<float> q { 2.0f, -3.0f, 4.0f, -5.0f };
    EXPECT_FLOAT_EQ(q.at(0), 2.0f);
    EXPECT_FLOAT_EQ(q.at(1), -3.0f);
    EXPECT_FLOAT_EQ(q.at(2), 4.0f);
    EXPECT_FLOAT_EQ(q.at(3), -5.0f);
}

TEST(QuaternionAccessTest, AtWriteAccess) {
    Quaternion<float> q {};
    q.at(0) = 3.5f;
    q.at(1) = -4.0f;
    q.at(2) = 5.5f;
    q.at(3) = -6.0f;

    EXPECT_FLOAT_EQ(q.w, 3.5f);
    EXPECT_FLOAT_EQ(q.x, -4.0f);
    EXPECT_FLOAT_EQ(q.y, 5.5f);
    EXPECT_FLOAT_EQ(q.z, -6.0f);
}

TEST(QuaternionAccessTest, AtOutOfRange) {
    const Quaternion<float> const_q {};
    Quaternion<float> q {};

    EXPECT_THROW(const_q.at(4), std::out_of_range);
    EXPECT_THROW(const_q.at(100), std::out_of_range);
    EXPECT_THROW(q.at(4), std::out_of_range);
    EXPECT_THROW(q.at(100), std::out_of_range);
}

TEST(QuaternionAccessDeathTest, IndexOutOfRange) {
    const Quaternion<float> const_q {};
    Quaternion<float> q {};

    EXPECT_DEATH(const_q[4], ".*");
    EXPECT_DEATH(const_q[100], ".*");
    EXPECT_DEATH(q[4], ".*");
    EXPECT_DEATH(q[100], ".*");
}