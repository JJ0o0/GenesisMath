#include <genesis/vectors/vector2.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector4.hpp>
#include <genesis/vectors/vector.hpp>

#include <gtest/gtest.h>

#include <limits>

using namespace genesis::math;

TEST(VectorIntegralTest, Arithmetic) {
    const Vector3i a {8, 12, 20};
    const Vector3i b {2, 3, 4};

    EXPECT_EQ(a + b, (Vector3i{10, 15, 24}));
    EXPECT_EQ(a - b, (Vector3i{6, 9, 16}));
    EXPECT_EQ(a * b, (Vector3i{16, 36, 80}));
    EXPECT_EQ(a / b, (Vector3i{4, 4, 5}));
    EXPECT_EQ(a * 2, (Vector3i{16, 24, 40}));
    EXPECT_EQ(2 * a, (Vector3i{16, 24, 40}));
    EXPECT_EQ(a / 3, (Vector3i{2, 4, 6}));
    EXPECT_EQ(-a, (Vector3i{-8, -12, -20}));
    EXPECT_EQ(a / -1, (Vector3i{-8, -12, -20}));
    EXPECT_EQ((Vector2i{std::numeric_limits<int>::min(), 8} / 2), (Vector2i{std::numeric_limits<int>::min() / 2, 4}));
}

TEST(VectorIntegralTest, Geometry) {
    const Vector2i a {3, 4};
    const Vector2i b {6, 8};

    EXPECT_DOUBLE_EQ(a.magnitude_squared(), 25.0);
    EXPECT_DOUBLE_EQ(a.magnitude(), 5.0);
    EXPECT_DOUBLE_EQ(a.distance_squared(b), 25.0);
    EXPECT_DOUBLE_EQ(a.distance(b), 5.0);
    EXPECT_DOUBLE_EQ(a.dot(b), 50.0);

    const Vector2d normalized = a.normalized();
    EXPECT_DOUBLE_EQ(normalized.x, 0.6);
    EXPECT_DOUBLE_EQ(normalized.y, 0.8);
}

TEST(VectorIntegralTest, GeometryPromotion) {
    const Vector2i a {50000, 50000};

    const Vector<2, unsigned int> b {1, 2};
    const Vector<2, unsigned int> c {4, 6};

    const Vector<3, unsigned int> d {0, 1, 0};
    const Vector<3, unsigned int> e {1, 0, 0};

    EXPECT_DOUBLE_EQ(a.magnitude_squared(), 5000000000.0);
    EXPECT_DOUBLE_EQ(a.dot(a), 5000000000.0);
    EXPECT_DOUBLE_EQ(b.distance_squared(c), 25.0);
    EXPECT_DOUBLE_EQ(c.distance_squared(b), 25.0);
    EXPECT_EQ(d.cross(e), (Vector3d{0.0, 0.0, -1.0}));
}

TEST(VectorIntegralDeathTest, DivisionByZero) {
    const Vector3i a {8, 12, 20};
    const Vector3i b {2, 0, 4};

    EXPECT_DEATH(a / 0, ".*");
    EXPECT_DEATH(a / b, ".*");

    Vector3i copy = a;
    EXPECT_DEATH(copy /= 0, ".*");
    EXPECT_DEATH(copy /= b, ".*");
}

TEST(VectorIntegralDeathTest, DivisionOverflow) {
    constexpr int min = std::numeric_limits<int>::min();

    const Vector3i a {8, min, 20};
    const Vector3i b {2, -1, 4};

    EXPECT_DEATH(a / -1, ".*");
    EXPECT_DEATH(a / b, ".*");

    Vector3i copy = a;
    EXPECT_DEATH(copy /= -1, ".*");
    EXPECT_DEATH(copy /= b, ".*");
}