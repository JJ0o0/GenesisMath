#include <vectors/traits/vector2_traits.hpp>
#include <vectors/traits/vector3_traits.hpp>
#include <vectors/traits/vector4_traits.hpp>
#include <vectors/vector_fixtures.hpp>
#include <vectors/vector_matchers.hpp>

using namespace genesis::math;
using namespace genesis::math::tests;

TYPED_TEST_SUITE(VectorTest, VectorTypes);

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
