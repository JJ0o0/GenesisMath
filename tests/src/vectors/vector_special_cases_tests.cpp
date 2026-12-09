#include <vectors/traits/vector2_traits.hpp>
#include <vectors/traits/vector3_traits.hpp>
#include <vectors/traits/vector4_traits.hpp>
#include <vectors/vector_fixtures.hpp>

#include <cmath>

using namespace genesis::math;
using namespace genesis::math::tests;

TYPED_TEST_SUITE(VectorTest, VectorTypes);

template<typename T>
void ExpectMixedSignInfinity(const T& result) {
    EXPECT_TRUE(std::isinf(result.x));
    EXPECT_FALSE(std::signbit(result.x));
    EXPECT_TRUE(std::isinf(result.y));
    EXPECT_TRUE(std::signbit(result.y));

    constexpr int dimensions = VectorTraits<T>::dimensions;
    if constexpr (dimensions >= 3) {
        EXPECT_TRUE(std::isinf(result.z));
        EXPECT_FALSE(std::signbit(result.z));
    }

    if constexpr (dimensions >= 4) {
        EXPECT_TRUE(std::isinf(result.w));
        EXPECT_TRUE(std::signbit(result.w));
    }
}

template<typename T>
void ExpectAllNaN(const T& result) {
    EXPECT_TRUE(std::isnan(result.x));
    EXPECT_TRUE(std::isnan(result.y));

    constexpr int dimensions = VectorTraits<T>::dimensions;
    if constexpr (dimensions >= 3) {
        EXPECT_TRUE(std::isnan(result.z));
    }

    if constexpr (dimensions >= 4) {
        EXPECT_TRUE(std::isnan(result.w));
    }
}

TYPED_TEST(VectorTest, DivisionByZero) {
    const auto& mixed_sign_vector = VectorTraits<TypeParam>::mixed_sign_vector;

    const auto result = mixed_sign_vector / TypeParam{};
    const auto nan_result = TypeParam{} / TypeParam{};

    ExpectMixedSignInfinity(result);
    ExpectAllNaN(nan_result);
}

TYPED_TEST(VectorTest, CompoundDivisionByZero) {
    auto result = VectorTraits<TypeParam>::mixed_sign_vector;
    result /= TypeParam{};

    auto nan_result = TypeParam{};
    nan_result /= TypeParam{};

    ExpectMixedSignInfinity(result);
    ExpectAllNaN(nan_result);
}

TYPED_TEST(VectorTest, ScalarDivisionByZero) {
    const auto& mixed_sign_vector = VectorTraits<TypeParam>::mixed_sign_vector;

    const auto result = mixed_sign_vector / 0.0f;
    const auto nan_result = TypeParam{} / 0.0f;

    ExpectMixedSignInfinity(result);
    ExpectAllNaN(nan_result);
}

TYPED_TEST(VectorTest, CompoundScalarDivisionByZero) {
    auto result = VectorTraits<TypeParam>::mixed_sign_vector;
    result /= 0.0f;

    auto nan_result = TypeParam{};
    nan_result /= 0.0f;

    ExpectMixedSignInfinity(result);
    ExpectAllNaN(nan_result);
}

TYPED_TEST(VectorTest, MultiplicationByZeroScalar) {
    const auto& mixed_sign_vector = VectorTraits<TypeParam>::mixed_sign_vector;

    const auto result = mixed_sign_vector * 0.0f;
    EXPECT_EQ(result, TypeParam{});
}

TYPED_TEST(VectorTest, ReverseMultiplicationByZeroScalar) {
    const auto& mixed_sign_vector = VectorTraits<TypeParam>::mixed_sign_vector;

    const auto result = 0.0f * mixed_sign_vector;
    EXPECT_EQ(result, TypeParam{});
}

TYPED_TEST(VectorTest, CompoundMultiplicationByZeroScalar) {
    const auto& mixed_sign_vector = VectorTraits<TypeParam>::mixed_sign_vector;

    auto result = mixed_sign_vector;
    result *= 0.0f;
    
    EXPECT_EQ(result, TypeParam{});
}

#pragma endregion
