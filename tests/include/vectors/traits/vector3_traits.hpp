#pragma once

#include <genesis/vectors/vector3.hpp>
#include <vectors/vector_traits.hpp>
#include <vectors/vector_cases.hpp>

#include <array>

using genesis::math::Vector3;

namespace genesis::math::tests {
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
}