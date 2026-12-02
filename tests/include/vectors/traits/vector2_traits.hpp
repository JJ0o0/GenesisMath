#pragma once

#include <genesis/vectors/vector2.hpp>
#include <vectors/vector_traits.hpp>
#include <vectors/vector_cases.hpp>

#include <array>

using genesis::math::Vector2;

namespace genesis::math::tests {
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
}