#include <vectors/traits/vector2_traits.hpp>
#include <vectors/traits/vector3_traits.hpp>
#include <vectors/traits/vector4_traits.hpp>
#include <vectors/vector_fixtures.hpp>

using namespace genesis::math;
using namespace genesis::math::tests;

TYPED_TEST_SUITE(VectorTest, VectorTypes);

TYPED_TEST(VectorTest, MagnitudeSquared) {
    const auto& cases = VectorTraits<TypeParam>::magnitude_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        EXPECT_FLOAT_EQ(c.input.magnitude_squared(), c.expected_magnitude_squared);

        index++;
    }
}

TYPED_TEST(VectorTest, Magnitude) {
    const auto& cases = VectorTraits<TypeParam>::magnitude_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        EXPECT_NEAR(c.input.magnitude(), c.expected_magnitude, 1e-6f);

        index++;
    }
}

TYPED_TEST(VectorTest, DistanceSquared) {
    const auto& cases = VectorTraits<TypeParam>::distance_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        EXPECT_FLOAT_EQ(c.a.distance_squared(c.b), c.expected_distance_squared);

        index++;
    }
}

TYPED_TEST(VectorTest, Distance) {
    const auto& cases = VectorTraits<TypeParam>::distance_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        EXPECT_NEAR(c.a.distance(c.b), c.expected_distance, 1e-6f);

        index++;
    }
}

TYPED_TEST(VectorTest, DistanceSquaredSymmetry) {
    const auto& cases = VectorTraits<TypeParam>::distance_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        EXPECT_FLOAT_EQ(c.a.distance_squared(c.b), c.b.distance_squared(c.a));

        index++;
    }
}

TYPED_TEST(VectorTest, DistanceSymmetry) {
    const auto& cases = VectorTraits<TypeParam>::distance_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        EXPECT_NEAR(c.a.distance(c.b), c.b.distance(c.a), 1e-6f);

        index++;
    }
}

TYPED_TEST(VectorTest, DistanceSquaredTranslationInvariance) {
    const auto& cases = VectorTraits<TypeParam>::distance_cases;
    const auto& t = VectorTraits<TypeParam>::translation;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);

        const auto translated_a = c.a + t;
        const auto translated_b = c.b + t;
        EXPECT_FLOAT_EQ(translated_a.distance_squared(translated_b), c.a.distance_squared(c.b));

        index++;
    }
}

TYPED_TEST(VectorTest, DistanceTranslationInvariance) {
    const auto& cases = VectorTraits<TypeParam>::distance_cases;
    const auto& t = VectorTraits<TypeParam>::translation;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);

        const auto translated_a = c.a + t;
        const auto translated_b = c.b + t;
        EXPECT_NEAR(translated_a.distance(translated_b), c.a.distance(c.b), 1e-6f);

        index++;
    }
}

TYPED_TEST(VectorTest, DotProduct) {
    const auto& cases = VectorTraits<TypeParam>::dot_product_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        EXPECT_FLOAT_EQ(c.a.dot(c.b), c.expected);

        index++;
    }
}

TYPED_TEST(VectorTest, DotProductCommutativity) {
    const auto& cases = VectorTraits<TypeParam>::dot_product_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        EXPECT_FLOAT_EQ(c.a.dot(c.b), c.b.dot(c.a));

        index++;
    }
}

TYPED_TEST(VectorTest, SelfDotEqualsMagnitudeSquared) {
    const auto& cases = VectorTraits<TypeParam>::dot_product_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        EXPECT_FLOAT_EQ(c.a.dot(c.a), c.a.magnitude_squared());

        index++;
    }
}
