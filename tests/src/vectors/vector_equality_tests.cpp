#include <vectors/traits/vector2_traits.hpp>
#include <vectors/traits/vector3_traits.hpp>
#include <vectors/traits/vector4_traits.hpp>
#include <vectors/vector_fixtures.hpp>

using namespace genesis::math;
using namespace genesis::math::tests;

TYPED_TEST_SUITE(VectorTest, VectorTypes);

TYPED_TEST(VectorTest, Equality) {
    const auto& cases = VectorTraits<TypeParam>::equality_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        EXPECT_EQ(c.a == c.b, c.expected);

        index++;
    }
}

TYPED_TEST(VectorTest, Inequality) {
    const auto& cases = VectorTraits<TypeParam>::equality_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        EXPECT_EQ(c.a != c.b, !c.expected);

        index++;
    }
}
