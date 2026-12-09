#include <vectors/traits/vector2_traits.hpp>
#include <vectors/traits/vector3_traits.hpp>
#include <vectors/traits/vector4_traits.hpp>
#include <vectors/vector_fixtures.hpp>

#include <type_traits>
#include <cstddef>

using namespace genesis::math;
using namespace genesis::math::tests;

TYPED_TEST_SUITE(VectorTest, VectorTypes);

TYPED_TEST(VectorTest, DefaultInitialization) {
    const TypeParam vector{};
    EXPECT_FLOAT_EQ(vector.x, 0.0f);
    EXPECT_FLOAT_EQ(vector.y, 0.0f);

    constexpr int dimensions = VectorTraits<TypeParam>::dimensions;
    if constexpr (dimensions >= 3) {
        EXPECT_FLOAT_EQ(vector.z, 0.0f);
    }

    if constexpr (dimensions >= 4) {
        EXPECT_FLOAT_EQ(vector.w, 0.0f);
    }
}

TYPED_TEST(VectorTest, IndexAccess) {
    static_assert(TypeParam::size() == VectorTraits<TypeParam>::dimensions);
    static_assert(std::is_same_v<float, typename TypeParam::value_type>);

    TypeParam v;
    for (std::size_t i = 0; i < TypeParam::size(); i++) {
        v[i] = static_cast<float>(i + 1);
    }

    EXPECT_FLOAT_EQ(v.x, 1.0f);
    EXPECT_FLOAT_EQ(v.y, 2.0f);

    if constexpr (TypeParam::size() >= 3) {
        EXPECT_FLOAT_EQ(v.z, 3.0f);
    }

    if constexpr (TypeParam::size() >= 4) {
        EXPECT_FLOAT_EQ(v.w, 4.0f);
    }

    const TypeParam& const_v = v;
    for (std::size_t i = 0; i < TypeParam::size(); i++) {
        EXPECT_FLOAT_EQ(const_v[i], static_cast<float>(i + 1));
    }

    static_assert(std::is_same_v<float&, decltype(v[0])>);
    static_assert(std::is_same_v<const float&, decltype(const_v[0])>);
}
