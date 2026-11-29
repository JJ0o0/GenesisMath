#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <genesis/vectors/vector2.hpp>
#include <cmath>

using namespace genesis::math;

struct Vector2ArithmeticCase {
    Vector2 a;
    Vector2 b;
    Vector2 expected_sum;
    Vector2 expected_subtraction;
    Vector2 expected_multiplication;
    Vector2 expected_division;
};

struct Vector2SequentialArithmeticCase {
    Vector2 input;
    Vector2 a;
    Vector2 b;
    Vector2 expected_sum;
    Vector2 expected_subtraction;
    Vector2 expected_multiplication;
    Vector2 expected_division;
};

struct Vector2ScalarArithmeticCase {
    Vector2 input;
    float scalar;
    Vector2 expected_multiplication;
    Vector2 expected_division;
};

struct Vector2NegationCase {
    Vector2 input;
    Vector2 expected;
};

struct Vector2EqualityCase {
    Vector2 a;
    Vector2 b;
    bool expected;
};

struct Vector2MagnitudeCase {
    Vector2 input;
    float expected_magnitude_squared;
    float expected_magnitude;
};

struct Vector2DistanceCase {
    Vector2 a;
    Vector2 b;
    float expected_distance_squared;
    float expected_distance;
};

struct Vector2DotProductCase {
    Vector2 a;
    Vector2 b;
    float expected;
};

struct Vector2NormalizationCase {
    Vector2 input;
    Vector2 expected;
};

class Vector2ArithmeticTest : public testing::TestWithParam<Vector2ArithmeticCase> {};
class Vector2SequentialArithmeticTest : public testing::TestWithParam<Vector2SequentialArithmeticCase> {};
class Vector2ScalarArithmeticTest : public testing::TestWithParam<Vector2ScalarArithmeticCase> {};
class Vector2NegationTest : public testing::TestWithParam<Vector2NegationCase> {};
class Vector2EqualityTest : public testing::TestWithParam<Vector2EqualityCase> {};
class Vector2MagnitudeTest : public testing::TestWithParam<Vector2MagnitudeCase> {};
class Vector2DistanceTest : public testing::TestWithParam<Vector2DistanceCase> {};
class Vector2DotProductTest : public testing::TestWithParam<Vector2DotProductCase> {};
class Vector2NormalizationTest : public testing::TestWithParam<Vector2NormalizationCase> {};

MATCHER_P2(Vector2Near, expected, epsilon, "") {
    return 
        (std::abs(arg.x - expected.x) <= epsilon) &&
        (std::abs(arg.y - expected.y) <= epsilon);
}

TEST_P(Vector2ArithmeticTest, Sum) {
    const auto& param = GetParam();
    const Vector2 result = param.a + param.b;
    EXPECT_THAT(result, Vector2Near(param.expected_sum, 1e-6f));
}

TEST_P(Vector2ArithmeticTest, CompoundSum) {
    const auto& param = GetParam();
    Vector2 result = param.a;
    result += param.b;
    EXPECT_THAT(result, Vector2Near(param.expected_sum, 1e-6f));
}

TEST_P(Vector2ArithmeticTest, Subtraction) {
    const auto& param = GetParam();
    const Vector2 result = param.a - param.b;
    EXPECT_THAT(result, Vector2Near(param.expected_subtraction, 1e-6f));
}

TEST_P(Vector2ArithmeticTest, CompoundSubtraction) {
    const auto& param = GetParam();
    Vector2 result = param.a;
    result -= param.b;
    EXPECT_THAT(result, Vector2Near(param.expected_subtraction, 1e-6f));
}

TEST_P(Vector2ArithmeticTest, Multiplication) {
    const auto& param = GetParam();
    const Vector2 result = param.a * param.b;
    EXPECT_THAT(result, Vector2Near(param.expected_multiplication, 1e-6f));
}

TEST_P(Vector2ArithmeticTest, CompoundMultiplication) {
    const auto& param = GetParam();
    Vector2 result = param.a;
    result *= param.b;
    EXPECT_THAT(result, Vector2Near(param.expected_multiplication, 1e-6f));
}

TEST_P(Vector2ArithmeticTest, Division) {
    const auto& param = GetParam();
    const Vector2 result = param.a / param.b;
    EXPECT_THAT(result, Vector2Near(param.expected_division, 1e-6f));
}

TEST_P(Vector2ArithmeticTest, CompoundDivision) {
    const auto& param = GetParam();
    Vector2 result = param.a;
    result /= param.b;
    EXPECT_THAT(result, Vector2Near(param.expected_division, 1e-6f));
}

TEST_P(Vector2SequentialArithmeticTest, SequentialCompoundSum) {
    const auto& param = GetParam();

    Vector2 input = param.input;
    input += param.a;
    input += param.b;

    EXPECT_THAT(input, Vector2Near(param.expected_sum, 1e-6f));
}

TEST_P(Vector2SequentialArithmeticTest, SequentialCompoundSubtraction) {
    const auto& param = GetParam();

    Vector2 input = param.input;
    input -= param.a;
    input -= param.b;

    EXPECT_THAT(input, Vector2Near(param.expected_subtraction, 1e-6f));
}

TEST_P(Vector2SequentialArithmeticTest, SequentialCompoundMultiplication) {
    const auto& param = GetParam();

    Vector2 input = param.input;
    input *= param.a;
    input *= param.b;

    EXPECT_THAT(input, Vector2Near(param.expected_multiplication, 1e-6f));
}

TEST_P(Vector2SequentialArithmeticTest, SequentialCompoundDivision) {
    const auto& param = GetParam();

    Vector2 input = param.input;
    input /= param.a;
    input /= param.b;

    EXPECT_THAT(input, Vector2Near(param.expected_division, 1e-6f));
}

TEST_P(Vector2ScalarArithmeticTest, ScalarMultiplication) {
    const auto& param = GetParam();
    const Vector2 result = param.input * param.scalar;
    EXPECT_THAT(result, Vector2Near(param.expected_multiplication, 1e-6f));
}

TEST_P(Vector2ScalarArithmeticTest, ReverseScalarMultiplication) {
    const auto& param = GetParam();
    const Vector2 result = param.scalar * param.input;
    EXPECT_THAT(result, Vector2Near(param.expected_multiplication, 1e-6f));
}

TEST_P(Vector2ScalarArithmeticTest, CompoundScalarMultiplication) {
    const auto& param = GetParam();
    Vector2 result = param.input;
    result *= param.scalar;
    EXPECT_THAT(result, Vector2Near(param.expected_multiplication, 1e-6f));
}

TEST_P(Vector2ScalarArithmeticTest, ScalarDivision) {
    const auto& param = GetParam();
    const Vector2 result = param.input / param.scalar;
    EXPECT_THAT(result, Vector2Near(param.expected_division, 1e-6f));
}

TEST_P(Vector2ScalarArithmeticTest, CompoundScalarDivision) {
    const auto& param = GetParam();
    Vector2 result = param.input;
    result /= param.scalar;
    EXPECT_THAT(result, Vector2Near(param.expected_division, 1e-6f));
}

TEST_P(Vector2NegationTest, UnaryNegation) {
    const auto& param = GetParam();
    EXPECT_THAT(-param.input, Vector2Near(param.expected, 1e-6f));
}

TEST_P(Vector2NegationTest, DoubleNegation) {
    const auto& param = GetParam();
    EXPECT_THAT(-(-param.input), Vector2Near(param.input, 1e-6f));
}

TEST_P(Vector2EqualityTest, EqualVectors) {
    const auto& param = GetParam();
    EXPECT_EQ(param.a == param.b, param.expected);
}

TEST_P(Vector2EqualityTest, NonEqualVectors) {
    const auto& param = GetParam();
    EXPECT_EQ(param.a != param.b, !param.expected);
}

TEST_P(Vector2MagnitudeTest, MagnitudeSquared) {
    const auto& param = GetParam();
    EXPECT_FLOAT_EQ(param.input.magnitude_squared(), param.expected_magnitude_squared);
}

TEST_P(Vector2MagnitudeTest, Magnitude) {
    const auto& param = GetParam();
    EXPECT_NEAR(param.input.magnitude(), param.expected_magnitude, 1e-6f);
}

TEST_P(Vector2DistanceTest, DistanceSquared) {
    const auto& param = GetParam();
    EXPECT_FLOAT_EQ(param.a.distance_squared(param.b), param.expected_distance_squared);
}

TEST_P(Vector2DistanceTest, DistanceSquaredSymmetry) {
    const auto& param = GetParam();

    const float distance_a = param.a.distance_squared(param.b);
    const float distance_b = param.b.distance_squared(param.a);
    EXPECT_FLOAT_EQ(distance_a, distance_b);
}

TEST_P(Vector2DistanceTest, DistanceSquaredTranslationInvariance) {
    const auto& param = GetParam();

    const float distance_a = param.a.distance_squared(param.b);

    const Vector2 t = {3.0f, -2.0f};
    const Vector2 translated_a = param.a + t;
    const Vector2 translated_b = param.b + t;
    EXPECT_FLOAT_EQ(distance_a, translated_a.distance_squared(translated_b));
}

TEST_P(Vector2DistanceTest, Distance) {
    const auto& param = GetParam();
    EXPECT_NEAR(param.a.distance(param.b), param.expected_distance, 1e-6f);
}

TEST_P(Vector2DistanceTest, DistanceSymmetry) {
    const auto& param = GetParam();

    const float distance_a = param.a.distance(param.b);
    const float distance_b = param.b.distance(param.a);
    EXPECT_NEAR(distance_a, distance_b, 1e-6f);
}

TEST_P(Vector2DistanceTest, DistanceTranslationInvariance) {
    const auto& param = GetParam();

    const float distance_a = param.a.distance(param.b);

    const Vector2 t = {3.0f, -2.0f};
    const Vector2 translated_a = param.a + t;
    const Vector2 translated_b = param.b + t;
    EXPECT_NEAR(distance_a, translated_a.distance(translated_b), 1e-6f);
}

TEST_P(Vector2DotProductTest, DotProduct) {
    const auto& param = GetParam();
    EXPECT_FLOAT_EQ(param.a.dot(param.b), param.expected);
}

TEST_P(Vector2DotProductTest, DotProductCommutativity) {
    const auto& param = GetParam();

    const float commutativity_a = param.a.dot(param.b);
    const float commutativity_b = param.b.dot(param.a);
    EXPECT_FLOAT_EQ(commutativity_a, commutativity_b);
}

TEST_P(Vector2DotProductTest, SelfDotEqualsMagnitudeSquared) {
    const auto& param = GetParam();

    const float scalar_a = param.a.dot(param.a);
    const float scalar_b = param.a.magnitude_squared();
    EXPECT_FLOAT_EQ(scalar_a, scalar_b);
}

TEST_P(Vector2NormalizationTest, Normalized) {
    const auto& param = GetParam();
    EXPECT_THAT(param.input.normalized(), Vector2Near(param.expected, 1e-6f));
}

TEST_P(Vector2NormalizationTest, Normalize) {
    const auto& param = GetParam();

    Vector2 input = param.input;
    input.normalize();

    EXPECT_THAT(input, Vector2Near(param.expected, 1e-6f));
}

TEST_P(Vector2NormalizationTest, NormalizedUnitMagnitude) {
    const auto& param = GetParam();

    const Vector2 normalized = param.input.normalized();
    const float mag = normalized.magnitude();
    const float expected_mag = (param.input.x == 0.0f && param.input.y == 0.0f) ? 0.0f : 1.0f;
    EXPECT_NEAR(mag, expected_mag, 1e-6f);
}

TEST_P(Vector2NormalizationTest, NormalizationIdempotence) {
    const auto& param = GetParam();
    
    const Vector2 normalized_once = param.input.normalized();
    const Vector2 normalized_twice = normalized_once.normalized();
    EXPECT_THAT(normalized_twice, Vector2Near(normalized_once, 1e-6f));
}

TEST_P(Vector2NormalizationTest, NormalizedPreservesOriginal) {
    const auto& param = GetParam();

    Vector2 copy = param.input;
    static_cast<void>(copy.normalized());

    EXPECT_EQ(copy, param.input);
}

INSTANTIATE_TEST_SUITE_P(StandardCases, Vector2ArithmeticTest, testing::Values(
    Vector2ArithmeticCase{ { 2.0f,  4.0f }, { 2.0f, 2.0f }, { 4.0f,  6.0f }, { 0.0f,   2.0f }, {  4.0f,   8.0f }, { 1.0f,  2.0f } },
    Vector2ArithmeticCase{ {-6.0f, -8.0f }, { 2.0f, 4.0f }, {-4.0f, -4.0f }, {-8.0f, -12.0f }, {-12.0f, -32.0f }, {-3.0f, -2.0f } },
    Vector2ArithmeticCase{ { 0.0f,  0.0f }, { 2.0f, 3.0f }, { 2.0f,  3.0f }, {-2.0f,  -3.0f }, {  0.0f,   0.0f }, { 0.0f,  0.0f } },
    Vector2ArithmeticCase{ { 3.0f, -4.0f }, {-2.0f, 2.0f }, { 1.0f, -2.0f }, { 5.0f,  -6.0f }, { -6.0f,  -8.0f }, {-1.5f, -2.0f } },
    Vector2ArithmeticCase{ { 0.5f,  1.5f }, { 0.5f, 0.5f }, { 1.0f,  2.0f }, { 0.0f,   1.0f }, {  0.25f,  0.75f}, { 1.0f,  3.0f } },
    Vector2ArithmeticCase{ { 4.0f,  6.0f }, { 1.0f, 1.0f }, { 5.0f,  7.0f }, { 3.0f,   5.0f }, {  4.0f,   6.0f }, { 4.0f,  6.0f } },
    Vector2ArithmeticCase{ { 2.0f,  3.0f }, { 2.0f, 3.0f }, { 4.0f,  6.0f }, { 0.0f,   0.0f }, {  4.0f,   9.0f }, { 1.0f,  1.0f } }
));

INSTANTIATE_TEST_SUITE_P(StandardCases, Vector2SequentialArithmeticTest, testing::Values(
    Vector2SequentialArithmeticCase{
        {1, 2}, {2, 4}, {1, 2},
        {4, 8}, {-2, -4}, {2, 16}, {0.5f, 0.25f}
    },
    Vector2SequentialArithmeticCase{
        {8, 12}, {2, 3}, {2, 2},
        {12, 17}, {4, 7}, {32, 72}, {2, 2}
    },
    Vector2SequentialArithmeticCase{
        {-4, -8}, {2, 2}, {2, 4},
        {0, -2}, {-8, -14}, {-16, -64}, {-1, -1}
    },
    Vector2SequentialArithmeticCase{
        {0, 0}, {2, 3}, {4, 5},
        {6, 8}, {-6, -8}, {0, 0}, {0, 0}
    },
    Vector2SequentialArithmeticCase{
        {4, -6}, {-2, 3}, {2, -2},
        {4, -5}, {4, -7}, {-16, 36}, {-1, 1}
    },
    Vector2SequentialArithmeticCase{
        {2, 4}, {0.5f, 0.5f}, {2, 2},
        {4.5f, 6.5f}, {-0.5f, 1.5f}, {2, 4}, {2, 4}
    },
    Vector2SequentialArithmeticCase{
        {3, -4}, {1, 1}, {1, 1},
        {5, -2}, {1, -6}, {3, -4}, {3, -4}
    }
));

INSTANTIATE_TEST_SUITE_P(StandardCases, Vector2ScalarArithmeticTest, testing::Values(
    Vector2ScalarArithmeticCase{ { 2.0f,  4.0f },  2.0f, { 4.0f,  8.0f }, { 1.0f,  2.0f } },
    Vector2ScalarArithmeticCase{ {-6.0f, -8.0f },  2.0f, {-12.0f,-16.0f }, {-3.0f, -4.0f } },
    Vector2ScalarArithmeticCase{ { 0.0f,  0.0f },  3.0f, { 0.0f,  0.0f }, { 0.0f,  0.0f } },
    Vector2ScalarArithmeticCase{ { 3.0f, -4.0f }, -2.0f, {-6.0f,  8.0f }, {-1.5f,  2.0f } },
    Vector2ScalarArithmeticCase{ { 2.0f,  4.0f },  0.5f, { 1.0f,  2.0f }, { 4.0f,  8.0f } },
    Vector2ScalarArithmeticCase{ { 4.0f,  6.0f },  1.0f, { 4.0f,  6.0f }, { 4.0f,  6.0f } },
    Vector2ScalarArithmeticCase{ { 3.0f, -4.0f }, -1.0f, {-3.0f,  4.0f }, {-3.0f,  4.0f } }
));

INSTANTIATE_TEST_SUITE_P(StandardCases, Vector2NegationTest, testing::Values(
    Vector2NegationCase{ { 3.0f, -4.0f }, {-3.0f,  4.0f } },
    Vector2NegationCase{ {-3.0f,  4.0f }, { 3.0f, -4.0f } },
    Vector2NegationCase{ { 0.0f,  0.0f }, { 0.0f,  0.0f } },
    Vector2NegationCase{ { 2.0f,  3.0f }, {-2.0f, -3.0f } },
    Vector2NegationCase{ {-2.0f, -3.0f }, { 2.0f,  3.0f } },
    Vector2NegationCase{ { 0.5f, -1.5f }, {-0.5f,  1.5f } },
    Vector2NegationCase{ { 0.0f,  5.0f }, { 0.0f, -5.0f } }
));

INSTANTIATE_TEST_SUITE_P(StandardCases, Vector2EqualityTest, testing::Values(
    Vector2EqualityCase{ { 2.0f,  2.0f }, {  2.0f,   2.0f }, true  },
    Vector2EqualityCase{ { 2.0f,  2.0f }, {  3.0f,   2.0f }, false },
    Vector2EqualityCase{ { 2.0f,  2.0f }, {  2.0f,   3.0f }, false },
    Vector2EqualityCase{ { 2.0f,  2.0f }, {  3.0f,   3.0f }, false }
));

INSTANTIATE_TEST_SUITE_P(StandardCases, Vector2MagnitudeTest, testing::Values(
    Vector2MagnitudeCase{ { 3.0f,  4.0f }, 25.0f, 5.0f         },
    Vector2MagnitudeCase{ { 0.0f,  0.0f },  0.0f, 0.0f         },
    Vector2MagnitudeCase{ {-3.0f, -4.0f }, 25.0f, 5.0f         },
    Vector2MagnitudeCase{ { 1.0f,  0.0f },  1.0f, 1.0f         },
    Vector2MagnitudeCase{ { 0.0f,  5.0f }, 25.0f, 5.0f         },
    Vector2MagnitudeCase{ { 1.0f,  1.0f },  2.0f, 1.414213562f },
    Vector2MagnitudeCase{ { 0.5f,  0.5f },  0.5f, 0.707106781f }
));

INSTANTIATE_TEST_SUITE_P(StandardCases, Vector2DistanceTest, testing::Values(
    Vector2DistanceCase{ { 1.0f,  1.0f }, { 4.0f,  5.0f }, 25.0f, 5.0f         },
    Vector2DistanceCase{ { 2.0f,  2.0f }, { 2.0f,  2.0f },  0.0f, 0.0f         },
    Vector2DistanceCase{ { 0.0f,  0.0f }, { 3.0f,  4.0f }, 25.0f, 5.0f         },
    Vector2DistanceCase{ {-3.0f, -4.0f }, { 0.0f,  0.0f }, 25.0f, 5.0f         },
    Vector2DistanceCase{ {-2.0f, -3.0f }, { 2.0f,  0.0f }, 25.0f, 5.0f         },
    Vector2DistanceCase{ { 1.0f,  1.0f }, { 2.0f,  2.0f },  2.0f, 1.414213562f },
    Vector2DistanceCase{ { 0.0f,  0.0f }, { 0.5f,  0.5f },  0.5f, 0.707106781f }
));

INSTANTIATE_TEST_SUITE_P(StandardCases, Vector2DotProductTest, testing::Values(
    Vector2DotProductCase{ { 2.0f,  3.0f }, {  4.0f,   5.0f },  23.0f },
    Vector2DotProductCase{ { 1.0f,  0.0f }, {  0.0f,   1.0f },  0.0f  },
    Vector2DotProductCase{ { 2.0f,  3.0f }, {  2.0f,   3.0f },  13.0f },
    Vector2DotProductCase{ { 2.0f,  3.0f }, { -2.0f,  -3.0f }, -13.0f },
    Vector2DotProductCase{ { 0.0f,  0.0f }, {  3.0f,   4.0f },  0.0f  },
    Vector2DotProductCase{ {-2.0f, -3.0f }, { -4.0f,  -5.0f },  23.0f },
    Vector2DotProductCase{ { 0.5f,  0.5f }, {  0.5f,   0.5f },  0.5f  },
    Vector2DotProductCase{ { 1.0f,  2.0f }, { -2.0f,   1.0f },  0.0f  }
));

INSTANTIATE_TEST_SUITE_P(StandardCases, Vector2NormalizationTest, testing::Values(
    Vector2NormalizationCase{ { 3.0f,  4.0f }, { 0.6f,          0.8f         } },
    Vector2NormalizationCase{ { 0.0f,  0.0f }, { 0.0f,          0.0f         } },
    Vector2NormalizationCase{ {-3.0f, -4.0f }, {-0.6f,         -0.8f         } },
    Vector2NormalizationCase{ { 1.0f,  0.0f }, { 1.0f,          0.0f         } },
    Vector2NormalizationCase{ { 0.0f,  5.0f }, { 0.0f,          1.0f         } },
    Vector2NormalizationCase{ { 1.0f,  1.0f }, { 0.707106781f,  0.707106781f } },
    Vector2NormalizationCase{ { 0.5f,  0.5f }, { 0.707106781f,  0.707106781f } },
    Vector2NormalizationCase{ { 3.0f, -4.0f }, { 0.6f,         -0.8f         } }
));

TEST(Vector2Test, DivisionByZero) {
    const Vector2 vector = { 2.0f, -2.0f };
    const Vector2 divisor = { 0.0f, 0.0f };
    const Vector2 result = vector / divisor;
    EXPECT_TRUE(std::isinf(result.x));
    EXPECT_TRUE(std::isinf(result.y));
    EXPECT_FALSE(std::signbit(result.x));
    EXPECT_TRUE(std::signbit(result.y));

    const Vector2 zero = { 0.0f, 0.0f };
    const Vector2 nan_result = zero / divisor;
    EXPECT_TRUE(std::isnan(nan_result.x));
    EXPECT_TRUE(std::isnan(nan_result.y));
}

TEST(Vector2Test, CompoundDivisionByZero) {
    Vector2 vector = { 2.0f, -2.0f };
    const Vector2 divisor = { 0.0f, 0.0f };
    vector /= divisor;
    EXPECT_TRUE(std::isinf(vector.x));
    EXPECT_TRUE(std::isinf(vector.y));
    EXPECT_FALSE(std::signbit(vector.x));
    EXPECT_TRUE(std::signbit(vector.y));

    Vector2 zero = { 0.0f, 0.0f };
    zero /= divisor;
    EXPECT_TRUE(std::isnan(zero.x));
    EXPECT_TRUE(std::isnan(zero.y));
}

TEST(Vector2Test, ScalarDivisionByZero) {
    const Vector2 vector = { 2.0f, -2.0f };
    const Vector2 result = vector / 0.0f;
    EXPECT_TRUE(std::isinf(result.x));
    EXPECT_TRUE(std::isinf(result.y));
    EXPECT_FALSE(std::signbit(result.x));
    EXPECT_TRUE(std::signbit(result.y));

    const Vector2 zero = { 0.0f, 0.0f };
    const Vector2 nan_result = zero / 0.0f;
    EXPECT_TRUE(std::isnan(nan_result.x));
    EXPECT_TRUE(std::isnan(nan_result.y));
}

TEST(Vector2Test, CompoundScalarDivisionByZero) {
    Vector2 vector = { 2.0f, -2.0f };
    vector /= 0.0f;
    EXPECT_TRUE(std::isinf(vector.x));
    EXPECT_TRUE(std::isinf(vector.y));
    EXPECT_FALSE(std::signbit(vector.x));
    EXPECT_TRUE(std::signbit(vector.y));

    Vector2 zero = { 0.0f, 0.0f };
    zero /= 0.0f;
    EXPECT_TRUE(std::isnan(zero.x));
    EXPECT_TRUE(std::isnan(zero.y));
}

TEST(Vector2Test, MultiplicationByZeroScalar) {
    const Vector2 vector = { 3.0f, -4.0f };
    const Vector2 result = vector * 0.0f;
    const Vector2 expected = { 0.0f, 0.0f };
    EXPECT_THAT(result, Vector2Near(expected, 1e-6f));
}

TEST(Vector2Test, ReverseMultiplicationByZeroScalar) {
    const Vector2 vector = { 3.0f, -4.0f };
    const Vector2 result = 0.0f * vector;
    const Vector2 expected = { 0.0f, 0.0f };
    EXPECT_THAT(result, Vector2Near(expected, 1e-6f));
}

TEST(Vector2Test, CompoundMultiplicationByZeroScalar) {
    Vector2 vector = { 3.0f, -4.0f };
    vector *= 0.0f;

    const Vector2 expected = { 0.0f, 0.0f };
    EXPECT_THAT(vector, Vector2Near(expected, 1e-6f));
}