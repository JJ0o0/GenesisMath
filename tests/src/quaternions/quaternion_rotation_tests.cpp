#include <genesis/quaternions/quaternion.hpp>
#include <genesis/vectors/vector.hpp>

#include <gtest/gtest.h>

#include <stdexcept>
#include <numbers>

using namespace genesis::math;

TEST(QuaternionRotationTest, FromAxisAngle) {
    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 0.0f, 1.0f, 0.0f }, 
        std::numbers::pi_v<float> / 2.0f
    );

    EXPECT_NEAR(q.magnitude(), 1.0f, 1e-6f);
    EXPECT_NEAR(q.w, 0.707106781f, 1e-6f);
    EXPECT_NEAR(q.x, 0.0f, 1e-6f);
    EXPECT_NEAR(q.y, 0.707106781f, 1e-6f);
    EXPECT_NEAR(q.z, 0.0f, 1e-6f);
}

TEST(QuaternionRotationTest, FromNonUnitAxis) {
    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 0.0f, 5.0f, 0.0f }, 
        std::numbers::pi_v<float> / 2.0f
    );

    EXPECT_NEAR(q.magnitude(), 1.0f, 1e-6f);
    EXPECT_NEAR(q.w, 0.707106781f, 1e-6f);
    EXPECT_NEAR(q.x, 0.0f, 1e-6f);
    EXPECT_NEAR(q.y, 0.707106781f, 1e-6f);
    EXPECT_NEAR(q.z, 0.0f, 1e-6f);
}

TEST(QuaternionRotationTest, FromZeroAxis) {
    EXPECT_THROW((Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 0.0f, 0.0f, 0.0f }, 
        std::numbers::pi_v<float> / 2.0f
    )), std::domain_error);
}

TEST(QuaternionRotationTest, FromZeroAngle) {
    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 1.0f, 2.0f, 3.0f }, 
        0.0f
    );

    EXPECT_EQ(q, (Quaternion<float>::identity()));
}

TEST(QuaternionRotationTest, RotateIdentity) {
    const Quaternion<float> q = Quaternion<float>::identity();
    const Vector<3, float> vec3 { 1.0f, -2.0f, 3.0f };

    EXPECT_EQ(q.rotate(vec3), vec3);
}

TEST(QuaternionRotationTest, RotateAroundX) {
    const Vector<3, float> vec3 { 0.0f, 1.0f, 0.0f };

    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 1.0f, 0.0f, 0.0f },
        std::numbers::pi_v<float> / 2.0f
    );
    
    const Vector<3, float> rotated = q.rotate(vec3);
    EXPECT_NEAR(rotated.x, 0.0f, 1e-6f);
    EXPECT_NEAR(rotated.y, 0.0f, 1e-6f);
    EXPECT_NEAR(rotated.z, 1.0f, 1e-6f);
}

TEST(QuaternionRotationTest, RotateAroundY) {
    const Vector<3, float> vec3 { 0.0f, 0.0f, 1.0f };

    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 0.0f, 1.0f, 0.0f },
        std::numbers::pi_v<float> / 2.0f
    );
    
    const Vector<3, float> rotated = q.rotate(vec3);
    EXPECT_NEAR(rotated.x, 1.0f, 1e-6f);
    EXPECT_NEAR(rotated.y, 0.0f, 1e-6f);
    EXPECT_NEAR(rotated.z, 0.0f, 1e-6f);
}

TEST(QuaternionRotationTest, RotateAroundZ) {
    const Vector<3, float> vec3 { 1.0f, 0.0f, 0.0f };

    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 0.0f, 0.0f, 1.0f },
        std::numbers::pi_v<float> / 2.0f
    );
    
    const Vector<3, float> rotated = q.rotate(vec3);
    EXPECT_NEAR(rotated.x, 0.0f, 1e-6f);
    EXPECT_NEAR(rotated.y, 1.0f, 1e-6f);
    EXPECT_NEAR(rotated.z, 0.0f, 1e-6f);
}

TEST(QuaternionRotationTest, RotateNegativeAngle) {
    const Vector<3, float> vec3 { 1.0f, 0.0f, 0.0f };

    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 0.0f, 0.0f, 1.0f },
        -std::numbers::pi_v<float> / 2.0f
    );
    
    const Vector<3, float> rotated = q.rotate(vec3);
    EXPECT_NEAR(rotated.x, 0.0f, 1e-6f);
    EXPECT_NEAR(rotated.y, -1.0f, 1e-6f);
    EXPECT_NEAR(rotated.z, 0.0f, 1e-6f);
}

TEST(QuaternionRotationTest, RotateNonUnitQuaternion) {
    const Vector<3, float> vec3 { 1.0f, 0.0f, 0.0f };

    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 0.0f, 0.0f, 1.0f },
        std::numbers::pi_v<float> / 2.0f
    ) * 3.0f;
    
    const Vector<3, float> rotated = q.rotate(vec3);
    EXPECT_NEAR(rotated.x, 0.0f, 1e-6f);
    EXPECT_NEAR(rotated.y, 1.0f, 1e-6f);
    EXPECT_NEAR(rotated.z, 0.0f, 1e-6f);
}

TEST(QuaternionRotationTest, RotateZeroQuaternion) {
    const Vector<3, float> vec3 { 1.0f, 2.0f, 3.0f };
    const Quaternion<float> q = { 0.0f, 0.0f, 0.0f, 0.0f };
    
    EXPECT_THROW(q.rotate(vec3), std::domain_error);
}

TEST(QuaternionRotationTest, RotationPreservesMagnitude) {
    const Vector<3, float> vec3 { 3.0f, 4.0f, 12.0f };

    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 1.0f, 2.0f, 3.0f },
        std::numbers::pi_v<float> / 3.0f
    ) * 3.0f;
    
    const Vector<3, float> rotated = q.rotate(vec3);
    EXPECT_NEAR(vec3.magnitude(), 13.0f, 1e-6f);
    EXPECT_NEAR(rotated.magnitude(), 13.0f, 1e-5f);
}

TEST(QuaternionRotationTest, RotationComposition) {
    const Vector<3, float> vec3 { 1.0f, 0.0f, 0.0f };

    const Quaternion<float> q1 = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 0.0f, 0.0f, 1.0f },
        std::numbers::pi_v<float> / 2.0f
    );

    const Quaternion<float> q2 = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 1.0f, 0.0f, 0.0f },
        std::numbers::pi_v<float> / 2.0f
    );

    const Vector<3, float> first = q1.rotate(vec3);
    const Vector<3, float> sequential = q2.rotate(first);

    const Quaternion<float> composed = q2 * q1;
    const Vector<3, float> rotated = composed.rotate(vec3);

    EXPECT_NEAR(first.x, 0.0f, 1e-6f);
    EXPECT_NEAR(first.y, 1.0f, 1e-6f);
    EXPECT_NEAR(first.z, 0.0f, 1e-6f);

    EXPECT_NEAR(sequential.x, 0.0f, 1e-6f);
    EXPECT_NEAR(sequential.y, 0.0f, 1e-6f);
    EXPECT_NEAR(sequential.z, 1.0f, 1e-6f);

    EXPECT_NEAR(rotated.x, 0.0f, 1e-6f);
    EXPECT_NEAR(rotated.y, 0.0f, 1e-6f);
    EXPECT_NEAR(rotated.z, 1.0f, 1e-6f);
}

TEST(QuaternionRotationTest, InverseRotation) {
    const Vector<3, float> vec3 { 1.0f, 2.0f, 3.0f };

    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 0.0f, 1.0f, 0.0f },
        std::numbers::pi_v<float> / 2.0f
    );

    const Vector<3, float> rotated = q.rotate(vec3);
    const Quaternion<float> inversed = q.inverse();
    const Vector<3, float> rotated_again = inversed.rotate(rotated);

    EXPECT_NEAR(rotated.x, 3.0f, 1e-6f);
    EXPECT_NEAR(rotated.y, 2.0f, 1e-6f);
    EXPECT_NEAR(rotated.z, -1.0f, 1e-6f);

    EXPECT_NEAR(rotated_again.x, 1.0f, 1e-6f);
    EXPECT_NEAR(rotated_again.y, 2.0f, 1e-6f);
    EXPECT_NEAR(rotated_again.z, 3.0f, 1e-6f);
}

TEST(QuaternionRotationTest, NegatedQuaternionRotation) {
    const Vector<3, float> vec3 { 1.0f, 2.0f, 3.0f };

    const Quaternion<float> q = Quaternion<float>::from_axis_angle(
        Vector<3, float>{ 0.0f, 1.0f, 0.0f },
        std::numbers::pi_v<float> / 2.0f
    );

    const Quaternion<float> neg_q = -q;
    const Vector<3, float> rotated = q.rotate(vec3);
    const Vector<3, float> neg_rotated = neg_q.rotate(vec3);

    EXPECT_NEAR(rotated.x, 3.0f, 1e-6f);
    EXPECT_NEAR(rotated.y, 2.0f, 1e-6f);
    EXPECT_NEAR(rotated.z, -1.0f, 1e-6f);

    EXPECT_NEAR(neg_rotated.x, 3.0f, 1e-6f);
    EXPECT_NEAR(neg_rotated.y, 2.0f, 1e-6f);
    EXPECT_NEAR(neg_rotated.z, -1.0f, 1e-6f);
}