#include <vectors/traits/vector2_traits.hpp>
#include <vectors/traits/vector3_traits.hpp>
#include <vectors/traits/vector4_traits.hpp>
#include <vectors/vector_fixtures.hpp>
#include <vectors/vector_matchers.hpp>

using namespace genesis::math;
using namespace genesis::math::tests;

TYPED_TEST_SUITE(VectorTest, VectorTypes);

TYPED_TEST(VectorTest, Normalized) {
    const auto& cases = VectorTraits<TypeParam>::normalization_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        EXPECT_THAT(c.input.normalized(), VectorNear(c.expected, 1e-6f));

        index++;
    }
}

TYPED_TEST(VectorTest, Normalize) {
    const auto& cases = VectorTraits<TypeParam>::normalization_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);

        auto copy = c.input;
        copy.normalize();

        EXPECT_THAT(copy, VectorNear(c.expected, 1e-6f));

        index++;
    }
}

TYPED_TEST(VectorTest, NormalizedUnitMagnitude) {
    const auto& cases = VectorTraits<TypeParam>::normalization_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);

        const auto normalized = c.input.normalized();
        const auto mag = normalized.magnitude();
        const auto expected_mag = (c.input == TypeParam{}) ? 0.0f : 1.0f;
        EXPECT_NEAR(mag, expected_mag, 1e-6f);

        index++;
    }
}

TYPED_TEST(VectorTest, NormalizationIdempotence) {
    const auto& cases = VectorTraits<TypeParam>::normalization_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);

        const auto normalized_once = c.input.normalized();
        const auto normalized_twice = normalized_once.normalized();
        EXPECT_THAT(normalized_twice, VectorNear(normalized_once, 1e-6f));

        index++;
    }
}

TYPED_TEST(VectorTest, NormalizedPreservesOriginal) {
    const auto& cases = VectorTraits<TypeParam>::normalization_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);

        auto copy = c.input;
        static_cast<void>(copy.normalized());

        EXPECT_EQ(copy, c.input);

        index++;
    }
}
