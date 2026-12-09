#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <genesis/vectors/vector2.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector4.hpp>

#include <vectors/vector_cases.hpp>
#include <vectors/vector_traits.hpp>
#include <vectors/vector_matchers.hpp>
#include <vectors/traits/vector2_traits.hpp>
#include <vectors/traits/vector3_traits.hpp>
#include <vectors/traits/vector4_traits.hpp>

#include <type_traits>
#include <cmath>

using namespace genesis::math;
using namespace genesis::math::tests;
using VectorTypes = testing::Types<Vector2, Vector3, Vector4>;

template<typename T>
class VectorTest : public testing::Test {};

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

#pragma region ArithmeticOperations

TYPED_TEST(VectorTest, Sum) {
    const auto& cases = VectorTraits<TypeParam>::arithmetic_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        
        const auto result = c.a + c.b;
        EXPECT_THAT(result, VectorNear(c.expected_sum, 1e-6f));

        index++;
    }
}

TYPED_TEST(VectorTest, CompoundSum) {
    const auto& cases = VectorTraits<TypeParam>::arithmetic_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);

        auto result = c.a;
        result += c.b;
        EXPECT_THAT(result, VectorNear(c.expected_sum, 1e-6f));

        index++;
    }
}

TYPED_TEST(VectorTest, Subtraction) {
    const auto& cases = VectorTraits<TypeParam>::arithmetic_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        
        const auto result = c.a - c.b;
        EXPECT_THAT(result, VectorNear(c.expected_subtraction, 1e-6f));

        index++;
    }
}

TYPED_TEST(VectorTest, CompoundSubtraction) {
    const auto& cases = VectorTraits<TypeParam>::arithmetic_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);

        auto result = c.a;
        result -= c.b;
        EXPECT_THAT(result, VectorNear(c.expected_subtraction, 1e-6f));

        index++;
    }
}

TYPED_TEST(VectorTest, Multiplication) {
    const auto& cases = VectorTraits<TypeParam>::arithmetic_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        
        const auto result = c.a * c.b;
        EXPECT_THAT(result, VectorNear(c.expected_multiplication, 1e-6f));

        index++;
    }
}

TYPED_TEST(VectorTest, CompoundMultiplication) {
    const auto& cases = VectorTraits<TypeParam>::arithmetic_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);

        auto result = c.a;
        result *= c.b;
        EXPECT_THAT(result, VectorNear(c.expected_multiplication, 1e-6f));

        index++;
    }
}

TYPED_TEST(VectorTest, Division) {
    const auto& cases = VectorTraits<TypeParam>::arithmetic_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        
        const auto result = c.a / c.b;
        EXPECT_THAT(result, VectorNear(c.expected_division, 1e-6f));

        index++;
    }
}

TYPED_TEST(VectorTest, CompoundDivision) {
    const auto& cases = VectorTraits<TypeParam>::arithmetic_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);

        auto result = c.a;
        result /= c.b;
        EXPECT_THAT(result, VectorNear(c.expected_division, 1e-6f));

        index++;
    }
}

#pragma endregion

#pragma region SequentialArithmeticOperations

TYPED_TEST(VectorTest, SequentialCompoundSum) {
    const auto& cases = VectorTraits<TypeParam>::sequential_arithmetic_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        
        auto result = c.input;
        result += c.a;
        result += c.b;
        EXPECT_THAT(result, VectorNear(c.expected_sum, 1e-6f));

        index++;
    }
}

TYPED_TEST(VectorTest, SequentialCompoundSubtraction) {
    const auto& cases = VectorTraits<TypeParam>::sequential_arithmetic_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        
        auto result = c.input;
        result -= c.a;
        result -= c.b;
        EXPECT_THAT(result, VectorNear(c.expected_subtraction, 1e-6f));

        index++;
    }
}

TYPED_TEST(VectorTest, SequentialCompoundMultiplication) {
    const auto& cases = VectorTraits<TypeParam>::sequential_arithmetic_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        
        auto result = c.input;
        result *= c.a;
        result *= c.b;
        EXPECT_THAT(result, VectorNear(c.expected_multiplication, 1e-6f));

        index++;
    }
}

TYPED_TEST(VectorTest, SequentialCompoundDivision) {
    const auto& cases = VectorTraits<TypeParam>::sequential_arithmetic_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        
        auto result = c.input;
        result /= c.a;
        result /= c.b;
        EXPECT_THAT(result, VectorNear(c.expected_division, 1e-6f));

        index++;
    }
}

#pragma endregion

#pragma region ScalarArithmeticOperations

TYPED_TEST(VectorTest, ScalarMultiplication) {
    const auto& cases = VectorTraits<TypeParam>::scalar_arithmetic_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        
        const auto result = c.input * c.scalar;
        EXPECT_THAT(result, VectorNear(c.expected_multiplication, 1e-6f));

        index++;
    }
}

TYPED_TEST(VectorTest, ReverseScalarMultiplication) {
    const auto& cases = VectorTraits<TypeParam>::scalar_arithmetic_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        
        const auto result = c.scalar * c.input;
        EXPECT_THAT(result, VectorNear(c.expected_multiplication, 1e-6f));

        index++;
    }
}

TYPED_TEST(VectorTest, CompoundScalarMultiplication) {
    const auto& cases = VectorTraits<TypeParam>::scalar_arithmetic_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        
        auto result = c.input;
        result *= c.scalar;
        EXPECT_THAT(result, VectorNear(c.expected_multiplication, 1e-6f));

        index++;
    }
}

TYPED_TEST(VectorTest, ScalarDivision) {
    const auto& cases = VectorTraits<TypeParam>::scalar_arithmetic_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        
        const auto result = c.input / c.scalar;
        EXPECT_THAT(result, VectorNear(c.expected_division, 1e-6f));

        index++;
    }
}

TYPED_TEST(VectorTest, CompoundScalarDivision) {
    const auto& cases = VectorTraits<TypeParam>::scalar_arithmetic_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        
        auto result = c.input;
        result /= c.scalar;

        EXPECT_THAT(result, VectorNear(c.expected_division, 1e-6f));

        index++;
    }
}

#pragma endregion

#pragma region Negation

TYPED_TEST(VectorTest, UnaryNegation) {
    const auto& cases = VectorTraits<TypeParam>::negation_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        EXPECT_EQ(-c.input, c.expected);

        index++;
    }
}

TYPED_TEST(VectorTest, DoubleNegation) {
    const auto& cases = VectorTraits<TypeParam>::negation_cases;

    int index = 0;
    for (const auto& c : cases) {
        SCOPED_TRACE(testing::Message() << "Case: " << index);
        EXPECT_EQ(-(-c.input), c.input);

        index++;
    }
}

#pragma endregion

#pragma region Equality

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

#pragma endregion

#pragma region Magnitude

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

#pragma endregion

#pragma region Distance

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

#pragma endregion

#pragma region DotProduct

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

#pragma endregion

#pragma region Normalization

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

#pragma endregion

#pragma region SpecialCases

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