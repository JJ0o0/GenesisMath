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

TYPED_TEST(VectorTest, ApproximateEquality) {
    TypeParam a{};
    TypeParam b{};

    for (std::size_t i = 0; i < TypeParam::size(); i++) {
        a[i] = static_cast<float>(i + 1);
        b[i] = a[i] + 0.0625f;
    }

    EXPECT_NE(a, b);
    EXPECT_TRUE(a.approx_equal(a));

    EXPECT_TRUE(a.approx_equal(b, 0.125f, 0.0f));
    EXPECT_TRUE(b.approx_equal(a, 0.125f, 0.0f));

    EXPECT_FALSE(a.approx_equal(b, 0.03125f, 0.0f));

    b[TypeParam::size() - 1] = 100.0f;

    EXPECT_FALSE(a.approx_equal(b, 0.125f, 0.0f));
}
