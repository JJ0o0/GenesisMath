#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <genesis/vectors/vector2.hpp>
#include <genesis/vectors/vector3.hpp>

#include <cmath>
#include <array>

using namespace genesis::math;
using VectorTypes = testing::Types<Vector2, Vector3>;

#pragma region Cases

template<typename T>
struct VectorArithmeticCase {
    T a;
    T b;
    T expected_sum;
    T expected_subtraction;
    T expected_multiplication;
    T expected_division;
};

template<typename T>
struct VectorSequentialArithmeticCase {
    T input;
    T a;
    T b;
    T expected_sum;
    T expected_subtraction;
    T expected_multiplication;
    T expected_division;
};

template<typename T>
struct VectorScalarArithmeticCase {
    T input;
    float scalar;
    T expected_multiplication;
    T expected_division;
};

template<typename T>
struct VectorNegationCase {
    T input;
    T expected;
};

template<typename T>
struct VectorEqualityCase {
    T a;
    T b;
    bool expected;
};

template<typename T>
struct VectorMagnitudeCase {
    T input;
    float expected_magnitude_squared;
    float expected_magnitude;
};

template<typename T>
struct VectorDistanceCase {
    T a;
    T b;
    float expected_distance_squared;
    float expected_distance;
};

template<typename T>
struct VectorDotProductCase {
    T a;
    T b;
    float expected;
};

template<typename T>
struct VectorNormalizationCase {
    T input;
    T expected;
};

#pragma endregion

#pragma region Traits

template<typename T>
struct VectorTraits;

template<>
struct VectorTraits<Vector2> {
    static constexpr int dimensions = 2;

    static constexpr Vector2 translation { 3.0f, -2.0f };

    static constexpr Vector2 mixed_sign_vector { 2.0f, -2.0f };

    static constexpr std::array<VectorArithmeticCase<Vector2>, 7> arithmetic_cases = {
        VectorArithmeticCase<Vector2>{
            { 2.0f, 4.0f },
            { 2.0f, 2.0f },
            { 4.0f, 6.0f },
            { 0.0f, 2.0f },
            { 4.0f, 8.0f },
            { 1.0f, 2.0f }
        },
        VectorArithmeticCase<Vector2>{
            { -6.0f, -8.0f },
            { 2.0f, 4.0f },
            { -4.0f, -4.0f },
            { -8.0f, -12.0f },
            { -12.0f, -32.0f },
            { -3.0f, -2.0f }
        },
        VectorArithmeticCase<Vector2>{
            { 0.0f, 0.0f },
            { 2.0f, 3.0f },
            { 2.0f, 3.0f },
            { -2.0f, -3.0f },
            { 0.0f, 0.0f },
            { 0.0f, 0.0f }
        },
        VectorArithmeticCase<Vector2>{
            { 3.0f, -4.0f },
            { -2.0f, 2.0f },
            { 1.0f, -2.0f },
            { 5.0f, -6.0f },
            { -6.0f, -8.0f },
            { -1.5f, -2.0f }
        },
        VectorArithmeticCase<Vector2>{
            { 0.5f, 1.5f },
            { 0.5f, 0.5f },
            { 1.0f, 2.0f },
            { 0.0f, 1.0f },
            { 0.25f, 0.75f },
            { 1.0f, 3.0f }
        },
        VectorArithmeticCase<Vector2>{
            { 4.0f, 6.0f },
            { 1.0f, 1.0f },
            { 5.0f, 7.0f },
            { 3.0f, 5.0f },
            { 4.0f, 6.0f },
            { 4.0f, 6.0f }
        },
        VectorArithmeticCase<Vector2>{
            { 2.0f, 3.0f },
            { 2.0f, 3.0f },
            { 4.0f, 6.0f },
            { 0.0f, 0.0f },
            { 4.0f, 9.0f },
            { 1.0f, 1.0f }
        }
    };

    static constexpr std::array<VectorSequentialArithmeticCase<Vector2>, 7> sequential_arithmetic_cases = {
        VectorSequentialArithmeticCase<Vector2>{
            { 1.0f, 2.0f },
            { 2.0f, 4.0f },
            { 1.0f, 2.0f },
            { 4.0f, 8.0f },
            { -2.0f, -4.0f },
            { 2.0f, 16.0f },
            { 0.5f, 0.25f }
        },
        VectorSequentialArithmeticCase<Vector2>{
            { 8.0f, 12.0f },
            { 2.0f, 3.0f },
            { 2.0f, 2.0f },
            { 12.0f, 17.0f },
            { 4.0f, 7.0f },
            { 32.0f, 72.0f },
            { 2.0f, 2.0f }
        },
        VectorSequentialArithmeticCase<Vector2>{
            { -4.0f, -8.0f },
            { 2.0f, 2.0f },
            { 2.0f, 4.0f },
            { 0.0f, -2.0f },
            { -8.0f, -14.0f },
            { -16.0f, -64.0f },
            { -1.0f, -1.0f }
        },
        VectorSequentialArithmeticCase<Vector2>{
            { 0.0f, 0.0f },
            { 2.0f, 3.0f },
            { 4.0f, 5.0f },
            { 6.0f, 8.0f },
            { -6.0f, -8.0f },
            { 0.0f, 0.0f },
            { 0.0f, 0.0f }
        },
        VectorSequentialArithmeticCase<Vector2>{
            { 4.0f, -6.0f },
            { -2.0f, 3.0f },
            { 2.0f, -2.0f },
            { 4.0f, -5.0f },
            { 4.0f, -7.0f },
            { -16.0f, 36.0f },
            { -1.0f, 1.0f }
        },
        VectorSequentialArithmeticCase<Vector2>{
            { 2.0f, 4.0f },
            { 0.5f, 0.5f },
            { 2.0f, 2.0f },
            { 4.5f, 6.5f },
            { -0.5f, 1.5f },
            { 2.0f, 4.0f },
            { 2.0f, 4.0f }
        },
        VectorSequentialArithmeticCase<Vector2>{
            { 3.0f, -4.0f },
            { 1.0f, 1.0f },
            { 1.0f, 1.0f },
            { 5.0f, -2.0f },
            { 1.0f, -6.0f },
            { 3.0f, -4.0f },
            { 3.0f, -4.0f }
        }
    };

    static constexpr std::array<VectorScalarArithmeticCase<Vector2>, 7> scalar_arithmetic_cases = {
        VectorScalarArithmeticCase<Vector2>{
            { 2.0f, 4.0f },
            2.0f,
            { 4.0f, 8.0f },
            { 1.0f, 2.0f }
        },
        VectorScalarArithmeticCase<Vector2>{
            { -6.0f, -8.0f },
            2.0f,
            { -12.0f, -16.0f },
            { -3.0f, -4.0f }
        },
        VectorScalarArithmeticCase<Vector2>{
            { 0.0f, 0.0f },
            3.0f,
            { 0.0f, 0.0f },
            { 0.0f, 0.0f }
        },
        VectorScalarArithmeticCase<Vector2>{
            { 3.0f, -4.0f },
            -2.0f,
            { -6.0f, 8.0f },
            { -1.5f, 2.0f }
        },
        VectorScalarArithmeticCase<Vector2>{
            { 2.0f, 4.0f },
            0.5f,
            { 1.0f, 2.0f },
            { 4.0f, 8.0f }
        },
        VectorScalarArithmeticCase<Vector2>{
            { 4.0f, 6.0f },
            1.0f,
            { 4.0f, 6.0f },
            { 4.0f, 6.0f }
        },
        VectorScalarArithmeticCase<Vector2>{
            { 3.0f, -4.0f },
            -1.0f,
            { -3.0f, 4.0f },
            { -3.0f, 4.0f }
        }
    };

    static constexpr std::array<VectorNegationCase<Vector2>, 7> negation_cases = {
        VectorNegationCase<Vector2>{
            { 3.0f, -4.0f },
            { -3.0f, 4.0f }
        },
        VectorNegationCase<Vector2>{
            { -3.0f, 4.0f },
            { 3.0f, -4.0f }
        },
        VectorNegationCase<Vector2>{
            { 0.0f, 0.0f },
            { 0.0f, 0.0f }
        },
        VectorNegationCase<Vector2>{
            { 2.0f, 3.0f },
            { -2.0f, -3.0f }
        },
        VectorNegationCase<Vector2>{
            { -2.0f, -3.0f },
            { 2.0f, 3.0f }
        },
        VectorNegationCase<Vector2>{
            { 0.5f, -1.5f },
            { -0.5f, 1.5f }
        },
        VectorNegationCase<Vector2>{
            { 0.0f, 5.0f },
            { 0.0f, -5.0f }
        }
    };

    static constexpr std::array<VectorEqualityCase<Vector2>, 4> equality_cases = {
        VectorEqualityCase<Vector2>{
            { 2.0f, 2.0f },
            { 2.0f, 2.0f },
            true
        },
        VectorEqualityCase<Vector2>{
            { 2.0f, 2.0f },
            { 3.0f, 2.0f },
            false
        },
        VectorEqualityCase<Vector2>{
            { 2.0f, 2.0f },
            { 2.0f, 3.0f },
            false
        },
        VectorEqualityCase<Vector2>{
            { 2.0f, 2.0f },
            { 3.0f, 3.0f },
            false
        }
    };

    static constexpr std::array<VectorMagnitudeCase<Vector2>, 7> magnitude_cases = {
        VectorMagnitudeCase<Vector2>{
            { 3.0f, 4.0f },
            25.0f,
            5.0f
        },
        VectorMagnitudeCase<Vector2>{
            { 0.0f, 0.0f },
            0.0f,
            0.0f
        },
        VectorMagnitudeCase<Vector2>{
            { -3.0f, -4.0f },
            25.0f,
            5.0f
        },
        VectorMagnitudeCase<Vector2>{
            { 1.0f, 0.0f },
            1.0f,
            1.0f
        },
        VectorMagnitudeCase<Vector2>{
            { 0.0f, 5.0f },
            25.0f,
            5.0f
        },
        VectorMagnitudeCase<Vector2>{
            { 1.0f, 1.0f },
            2.0f,
            1.414213562f
        },
        VectorMagnitudeCase<Vector2>{
            { 0.5f, 0.5f },
            0.5f,
            0.707106781f
        }
    };

    static constexpr std::array<VectorDistanceCase<Vector2>, 7> distance_cases = {
        VectorDistanceCase<Vector2>{
            { 1.0f, 1.0f },
            { 4.0f, 5.0f },
            25.0f,
            5.0f
        },
        VectorDistanceCase<Vector2>{
            { 2.0f, 2.0f },
            { 2.0f, 2.0f },
            0.0f,
            0.0f
        },
        VectorDistanceCase<Vector2>{
            { 0.0f, 0.0f },
            { 3.0f, 4.0f },
            25.0f,
            5.0f
        },
        VectorDistanceCase<Vector2>{
            { -3.0f, -4.0f },
            { 0.0f, 0.0f },
            25.0f,
            5.0f
        },
        VectorDistanceCase<Vector2>{
            { -2.0f, -3.0f },
            { 2.0f, 0.0f },
            25.0f,
            5.0f
        },
        VectorDistanceCase<Vector2>{
            { 1.0f, 1.0f },
            { 2.0f, 2.0f },
            2.0f,
            1.414213562f
        },
        VectorDistanceCase<Vector2>{
            { 0.0f, 0.0f },
            { 0.5f, 0.5f },
            0.5f,
            0.707106781f
        }
    };

    static constexpr std::array<VectorDotProductCase<Vector2>, 8> dot_product_cases = {
        VectorDotProductCase<Vector2>{
            { 2.0f, 3.0f },
            { 4.0f, 5.0f },
            23.0f
        },
        VectorDotProductCase<Vector2>{
            { 1.0f, 0.0f },
            { 0.0f, 1.0f },
            0.0f
        },
        VectorDotProductCase<Vector2>{
            { 2.0f, 3.0f },
            { 2.0f, 3.0f },
            13.0f
        },
        VectorDotProductCase<Vector2>{
            { 2.0f, 3.0f },
            { -2.0f, -3.0f },
            -13.0f
        },
        VectorDotProductCase<Vector2>{
            { 0.0f, 0.0f },
            { 3.0f, 4.0f },
            0.0f
        },
        VectorDotProductCase<Vector2>{
            { -2.0f, -3.0f },
            { -4.0f, -5.0f },
            23.0f
        },
        VectorDotProductCase<Vector2>{
            { 0.5f, 0.5f },
            { 0.5f, 0.5f },
            0.5f
        },
        VectorDotProductCase<Vector2>{
            { 1.0f, 2.0f },
            { -2.0f, 1.0f },
            0.0f
        }
    };

    static constexpr std::array<VectorNormalizationCase<Vector2>, 8> normalization_cases = {
        VectorNormalizationCase<Vector2>{
            { 3.0f, 4.0f },
            { 0.6f, 0.8f }
        },
        VectorNormalizationCase<Vector2>{
            { 0.0f, 0.0f },
            { 0.0f, 0.0f }
        },
        VectorNormalizationCase<Vector2>{
            { -3.0f, -4.0f },
            { -0.6f, -0.8f }
        },
        VectorNormalizationCase<Vector2>{
            { 1.0f, 0.0f },
            { 1.0f, 0.0f }
        },
        VectorNormalizationCase<Vector2>{
            { 0.0f, 5.0f },
            { 0.0f, 1.0f }
        },
        VectorNormalizationCase<Vector2>{
            { 1.0f, 1.0f },
            { 0.707106781f, 0.707106781f }
        },
        VectorNormalizationCase<Vector2>{
            { 0.5f, 0.5f },
            { 0.707106781f, 0.707106781f }
        },
        VectorNormalizationCase<Vector2>{
            { 3.0f, -4.0f },
            { 0.6f, -0.8f }
        }
    };
};

template<>
struct VectorTraits<Vector3> {
    static constexpr int dimensions = 3;

    static constexpr Vector3 translation { 3.0f, -2.0f, 4.0f };

    static constexpr Vector3 mixed_sign_vector { 2.0f, -2.0f, 4.0f };

    static constexpr std::array<VectorArithmeticCase<Vector3>, 7> arithmetic_cases = {
        VectorArithmeticCase<Vector3>{
            { 2.0f, 4.0f, 6.0f },
            { 2.0f, 2.0f, 3.0f },
            { 4.0f, 6.0f, 9.0f },
            { 0.0f, 2.0f, 3.0f },
            { 4.0f, 8.0f, 18.0f },
            { 1.0f, 2.0f, 2.0f }
        },
        VectorArithmeticCase<Vector3>{
            { -6.0f, -8.0f, -12.0f },
            { 2.0f, 4.0f, 3.0f },
            { -4.0f, -4.0f, -9.0f },
            { -8.0f, -12.0f, -15.0f },
            { -12.0f, -32.0f, -36.0f },
            { -3.0f, -2.0f, -4.0f }
        },
        VectorArithmeticCase<Vector3>{
            { 0.0f, 0.0f, 0.0f },
            { 2.0f, 3.0f, 4.0f },
            { 2.0f, 3.0f, 4.0f },
            { -2.0f, -3.0f, -4.0f },
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f }
        },
        VectorArithmeticCase<Vector3>{
            { 3.0f, -4.0f, 6.0f },
            { -2.0f, 2.0f, -3.0f },
            { 1.0f, -2.0f, 3.0f },
            { 5.0f, -6.0f, 9.0f },
            { -6.0f, -8.0f, -18.0f },
            { -1.5f, -2.0f, -2.0f }
        },
        VectorArithmeticCase<Vector3>{
            { 0.5f, 1.5f, 2.5f },
            { 0.5f, 0.5f, 0.5f },
            { 1.0f, 2.0f, 3.0f },
            { 0.0f, 1.0f, 2.0f },
            { 0.25f, 0.75f, 1.25f },
            { 1.0f, 3.0f, 5.0f }
        },
        VectorArithmeticCase<Vector3>{
            { 4.0f, 6.0f, 8.0f },
            { 1.0f, 1.0f, 1.0f },
            { 5.0f, 7.0f, 9.0f },
            { 3.0f, 5.0f, 7.0f },
            { 4.0f, 6.0f, 8.0f },
            { 4.0f, 6.0f, 8.0f }
        },
        VectorArithmeticCase<Vector3>{
            { 2.0f, 3.0f, 4.0f },
            { 2.0f, 3.0f, 4.0f },
            { 4.0f, 6.0f, 8.0f },
            { 0.0f, 0.0f, 0.0f },
            { 4.0f, 9.0f, 16.0f },
            { 1.0f, 1.0f, 1.0f }
        }
    };

    static constexpr std::array<VectorSequentialArithmeticCase<Vector3>, 7> sequential_arithmetic_cases = {
        VectorSequentialArithmeticCase<Vector3>{
            { 1.0f, 2.0f, 6.0f },
            { 2.0f, 4.0f, 3.0f },
            { 1.0f, 2.0f, 2.0f },
            { 4.0f, 8.0f, 11.0f },
            { -2.0f, -4.0f, 1.0f },
            { 2.0f, 16.0f, 36.0f },
            { 0.5f, 0.25f, 1.0f }
        },
        VectorSequentialArithmeticCase<Vector3>{
            { 8.0f, 12.0f, 24.0f },
            { 2.0f, 3.0f, 4.0f },
            { 2.0f, 2.0f, 3.0f },
            { 12.0f, 17.0f, 31.0f },
            { 4.0f, 7.0f, 17.0f },
            { 32.0f, 72.0f, 288.0f },
            { 2.0f, 2.0f, 2.0f }
        },
        VectorSequentialArithmeticCase<Vector3>{
            { -4.0f, -8.0f, -12.0f },
            { 2.0f, 2.0f, 3.0f },
            { 2.0f, 4.0f, 2.0f },
            { 0.0f, -2.0f, -7.0f },
            { -8.0f, -14.0f, -17.0f },
            { -16.0f, -64.0f, -72.0f },
            { -1.0f, -1.0f, -2.0f }
        },
        VectorSequentialArithmeticCase<Vector3>{
            { 0.0f, 0.0f, 0.0f },
            { 2.0f, 3.0f, 4.0f },
            { 4.0f, 5.0f, 6.0f },
            { 6.0f, 8.0f, 10.0f },
            { -6.0f, -8.0f, -10.0f },
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f }
        },
        VectorSequentialArithmeticCase<Vector3>{
            { 4.0f, -6.0f, 12.0f },
            { -2.0f, 3.0f, -3.0f },
            { 2.0f, -2.0f, 2.0f },
            { 4.0f, -5.0f, 11.0f },
            { 4.0f, -7.0f, 13.0f },
            { -16.0f, 36.0f, -72.0f },
            { -1.0f, 1.0f, -2.0f }
        },
        VectorSequentialArithmeticCase<Vector3>{
            { 2.0f, 4.0f, 6.0f },
            { 0.5f, 0.5f, 0.5f },
            { 2.0f, 2.0f, 2.0f },
            { 4.5f, 6.5f, 8.5f },
            { -0.5f, 1.5f, 3.5f },
            { 2.0f, 4.0f, 6.0f },
            { 2.0f, 4.0f, 6.0f }
        },
        VectorSequentialArithmeticCase<Vector3>{
            { 3.0f, -4.0f, 5.0f },
            { 1.0f, 1.0f, 1.0f },
            { 1.0f, 1.0f, 1.0f },
            { 5.0f, -2.0f, 7.0f },
            { 1.0f, -6.0f, 3.0f },
            { 3.0f, -4.0f, 5.0f },
            { 3.0f, -4.0f, 5.0f }
        }
    };

    static constexpr std::array<VectorScalarArithmeticCase<Vector3>, 7> scalar_arithmetic_cases = {
        VectorScalarArithmeticCase<Vector3>{
            { 2.0f, 4.0f, 6.0f },
            2.0f,
            { 4.0f, 8.0f, 12.0f },
            { 1.0f, 2.0f, 3.0f }
        },
        VectorScalarArithmeticCase<Vector3>{
            { -6.0f, -8.0f, -10.0f },
            2.0f,
            { -12.0f, -16.0f, -20.0f },
            { -3.0f, -4.0f, -5.0f }
        },
        VectorScalarArithmeticCase<Vector3>{
            { 0.0f, 0.0f, 0.0f },
            3.0f,
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f }
        },
        VectorScalarArithmeticCase<Vector3>{
            { 3.0f, -4.0f, 6.0f },
            -2.0f,
            { -6.0f, 8.0f, -12.0f },
            { -1.5f, 2.0f, -3.0f }
        },
        VectorScalarArithmeticCase<Vector3>{
            { 2.0f, 4.0f, 6.0f },
            0.5f,
            { 1.0f, 2.0f, 3.0f },
            { 4.0f, 8.0f, 12.0f }
        },
        VectorScalarArithmeticCase<Vector3>{
            { 4.0f, 6.0f, 8.0f },
            1.0f,
            { 4.0f, 6.0f, 8.0f },
            { 4.0f, 6.0f, 8.0f }
        },
        VectorScalarArithmeticCase<Vector3>{
            { 3.0f, -4.0f, 5.0f },
            -1.0f,
            { -3.0f, 4.0f, -5.0f },
            { -3.0f, 4.0f, -5.0f }
        }
    };

    static constexpr std::array<VectorNegationCase<Vector3>, 7> negation_cases = {
        VectorNegationCase<Vector3>{
            { 3.0f, -4.0f, 5.0f },
            { -3.0f, 4.0f, -5.0f }
        },
        VectorNegationCase<Vector3>{
            { -3.0f, 4.0f, -5.0f },
            { 3.0f, -4.0f, 5.0f }
        },
        VectorNegationCase<Vector3>{
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f }
        },
        VectorNegationCase<Vector3>{
            { 2.0f, 3.0f, 4.0f },
            { -2.0f, -3.0f, -4.0f }
        },
        VectorNegationCase<Vector3>{
            { -2.0f, -3.0f, -4.0f },
            { 2.0f, 3.0f, 4.0f }
        },
        VectorNegationCase<Vector3>{
            { 0.5f, -1.5f, 2.5f },
            { -0.5f, 1.5f, -2.5f }
        },
        VectorNegationCase<Vector3>{
            { 0.0f, 0.0f, 5.0f },
            { 0.0f, 0.0f, -5.0f }
        }
    };

    static constexpr std::array<VectorEqualityCase<Vector3>, 5> equality_cases = {
        VectorEqualityCase<Vector3>{
            { 2.0f, 2.0f, 2.0f },
            { 2.0f, 2.0f, 2.0f },
            true
        },
        VectorEqualityCase<Vector3>{
            { 2.0f, 2.0f, 2.0f },
            { 3.0f, 2.0f, 2.0f },
            false
        },
        VectorEqualityCase<Vector3>{
            { 2.0f, 2.0f, 2.0f },
            { 2.0f, 3.0f, 2.0f },
            false
        },
        VectorEqualityCase<Vector3>{
            { 2.0f, 2.0f, 2.0f },
            { 2.0f, 2.0f, 3.0f },
            false
        },
        VectorEqualityCase<Vector3>{
            { 2.0f, 2.0f, 2.0f },
            { 3.0f, 3.0f, 3.0f },
            false
        }
    };

    static constexpr std::array<VectorMagnitudeCase<Vector3>, 7> magnitude_cases = {
        VectorMagnitudeCase<Vector3>{
            { 2.0f, 3.0f, 6.0f },
            49.0f,
            7.0f
        },
        VectorMagnitudeCase<Vector3>{
            { 0.0f, 0.0f, 0.0f },
            0.0f,
            0.0f
        },
        VectorMagnitudeCase<Vector3>{
            { -2.0f, -3.0f, -6.0f },
            49.0f,
            7.0f
        },
        VectorMagnitudeCase<Vector3>{
            { 1.0f, 0.0f, 0.0f },
            1.0f,
            1.0f
        },
        VectorMagnitudeCase<Vector3>{
            { 0.0f, 0.0f, 5.0f },
            25.0f,
            5.0f
        },
        VectorMagnitudeCase<Vector3>{
            { 1.0f, 1.0f, 1.0f },
            3.0f,
            1.732050808f
        },
        VectorMagnitudeCase<Vector3>{
            { 0.5f, 0.5f, 0.5f },
            0.75f,
            0.866025404f
        },
    };

    static constexpr std::array<VectorDistanceCase<Vector3>, 7> distance_cases = {
        VectorDistanceCase<Vector3>{
            { 1.0f, 1.0f, 1.0f },
            { 3.0f, 4.0f, 7.0f },
            49.0f,
            7.0f
        },
        VectorDistanceCase<Vector3>{
            { 2.0f, 2.0f, 2.0f },
            { 2.0f, 2.0f, 2.0f },
            0.0f,
            0.0f
        },
        VectorDistanceCase<Vector3>{
            { 0.0f, 0.0f, 0.0f },
            { 2.0f, 3.0f, 6.0f },
            49.0f,
            7.0f
        },
        VectorDistanceCase<Vector3>{
            { -2.0f, -3.0f, -6.0f },
            { 0.0f, 0.0f, 0.0f },
            49.0f,
            7.0f
        },
        VectorDistanceCase<Vector3>{
            { -1.0f, -2.0f, -3.0f },
            { 1.0f, 1.0f, 3.0f },
            49.0f,
            7.0f
        },
        VectorDistanceCase<Vector3>{
            { 1.0f, 1.0f, 1.0f },
            { 2.0f, 2.0f, 2.0f },
            3.0f,
            1.732050808f
        },
        VectorDistanceCase<Vector3>{
            { 0.0f, 0.0f, 0.0f },
            { 0.5f, 0.5f, 0.5f },
            0.75f,
            0.866025404f
        }
    };

    static constexpr std::array<VectorDotProductCase<Vector3>, 8> dot_product_cases = {
        VectorDotProductCase<Vector3>{
            { 2.0f, 3.0f, 4.0f },
            { 4.0f, 5.0f, 6.0f },
            47.0f
        },
        VectorDotProductCase<Vector3>{
            { 1.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 1.0f },
            0.0f
        },
        VectorDotProductCase<Vector3>{
            { 2.0f, 3.0f, 4.0f },
            { 2.0f, 3.0f, 4.0f },
            29.0f
        },
        VectorDotProductCase<Vector3>{
            { 2.0f, 3.0f, 4.0f },
            { -2.0f, -3.0f, -4.0f },
            -29.0f
        },
        VectorDotProductCase<Vector3>{
            { 0.0f, 0.0f, 0.0f },
            { 3.0f, 4.0f, 5.0f },
            0.0f
        },
        VectorDotProductCase<Vector3>{
            { -2.0f, -3.0f, -4.0f },
            { -4.0f, -5.0f, -6.0f },
            47.0f
        },
        VectorDotProductCase<Vector3>{
            { 0.5f, 0.5f, 0.5f },
            { 0.5f, 0.5f, 0.5f },
            0.75f
        },
        VectorDotProductCase<Vector3>{
            { 1.0f, 2.0f, 3.0f },
            { 1.0f, 1.0f, -1.0f },
            0.0f
        }
    };

    static constexpr std::array<VectorNormalizationCase<Vector3>, 8> normalization_cases = {
        VectorNormalizationCase<Vector3>{
            { 2.0f, 3.0f, 6.0f },
            { 0.285714286f, 0.428571429f, 0.857142857f }
        },
        VectorNormalizationCase<Vector3>{
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f }
        },
        VectorNormalizationCase<Vector3>{
            { -2.0f, -3.0f, -6.0f },
            { -0.285714286f, -0.428571429f, -0.857142857f }
        },
        VectorNormalizationCase<Vector3>{
            { 1.0f, 0.0f, 0.0f },
            { 1.0f, 0.0f, 0.0f }
        },
        VectorNormalizationCase<Vector3>{
            { 0.0f, 0.0f, 5.0f },
            { 0.0f, 0.0f, 1.0f }
        },
        VectorNormalizationCase<Vector3>{
            { 1.0f, 1.0f, 1.0f },
            { 0.577350269f, 0.577350269f, 0.577350269f }
        },
        VectorNormalizationCase<Vector3>{
            { 0.5f, 0.5f, 0.5f },
            { 0.577350269f, 0.577350269f, 0.577350269f }
        },
        VectorNormalizationCase<Vector3>{
            { 2.0f, -3.0f, 6.0f },
            { 0.285714286f, -0.428571429f, 0.857142857f }
        }
    };
};

#pragma endregion

template<typename T>
class VectorTest : public testing::Test {};

TYPED_TEST_SUITE(VectorTest, VectorTypes);

MATCHER_P2(VectorNear, expected, epsilon, "") {
    bool result = (std::abs(arg.x - expected.x) <= epsilon) && (std::abs(arg.y - expected.y) <= epsilon);
    if constexpr (requires {arg.z; expected.z;}) {
        result = result && (std::abs(arg.z - expected.z) <= epsilon);
    }

    if constexpr (requires {arg.w; expected.w;}) {
        result = result && (std::abs(arg.w - expected.w) <= epsilon);
    }

    return result;
}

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