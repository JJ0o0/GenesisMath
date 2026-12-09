#pragma once

#include <genesis/vectors/vector4.hpp>
#include <vectors/vector_traits.hpp>
#include <vectors/vector_cases.hpp>

#include <array>

using genesis::math::Vector4;

namespace genesis::math::tests {
    template<>
    struct VectorTraits<Vector4> {
        static constexpr int dimensions = 4;

        static constexpr Vector4 translation { 3.0f, -2.0f, 4.0f, -5.0f };

        static constexpr Vector4 mixed_sign_vector { 2.0f, -2.0f, 4.0f, -4.0f };

        static constexpr std::array<VectorArithmeticCase<Vector4>, 8> arithmetic_cases = {
            VectorArithmeticCase<Vector4>{
                { 2.0f, 4.0f, 6.0f, 8.0f },
                { 2.0f, 2.0f, 3.0f, 4.0f },
                { 4.0f, 6.0f, 9.0f, 12.0f },
                { 0.0f, 2.0f, 3.0f, 4.0f },
                { 4.0f, 8.0f, 18.0f, 32.0f },
                { 1.0f, 2.0f, 2.0f, 2.0f }
            },
            VectorArithmeticCase<Vector4>{
                { -6.0f, -8.0f, -12.0f, -16.0f },
                { 2.0f, 4.0f, 3.0f, 8.0f },
                { -4.0f, -4.0f, -9.0f, -8.0f },
                { -8.0f, -12.0f, -15.0f, -24.0f },
                { -12.0f, -32.0f, -36.0f, -128.0f },
                { -3.0f, -2.0f, -4.0f, -2.0f }
            },
            VectorArithmeticCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, 0.0f },
                { 2.0f, 3.0f, 4.0f, 5.0f },
                { 2.0f, 3.0f, 4.0f, 5.0f },
                { -2.0f, -3.0f, -4.0f, -5.0f },
                { 0.0f, 0.0f, 0.0f, 0.0f },
                { 0.0f, 0.0f, 0.0f, 0.0f }
            },
            VectorArithmeticCase<Vector4>{
                { 3.0f, -4.0f, 6.0f, -8.0f },
                { -2.0f, 2.0f, -3.0f, 4.0f },
                { 1.0f, -2.0f, 3.0f, -4.0f },
                { 5.0f, -6.0f, 9.0f, -12.0f },
                { -6.0f, -8.0f, -18.0f, -32.0f },
                { -1.5f, -2.0f, -2.0f, -2.0f }
            },
            VectorArithmeticCase<Vector4>{
                { 0.5f, 1.5f, 2.5f, 3.5f },
                { 0.5f, 0.5f, 0.5f, 0.5f },
                { 1.0f, 2.0f, 3.0f, 4.0f },
                { 0.0f, 1.0f, 2.0f, 3.0f },
                { 0.25f, 0.75f, 1.25f, 1.75f },
                { 1.0f, 3.0f, 5.0f, 7.0f }
            },
            VectorArithmeticCase<Vector4>{
                { 4.0f, 6.0f, 8.0f, 10.0f },
                { 1.0f, 1.0f, 1.0f, 1.0f },
                { 5.0f, 7.0f, 9.0f, 11.0f },
                { 3.0f, 5.0f, 7.0f, 9.0f },
                { 4.0f, 6.0f, 8.0f, 10.0f },
                { 4.0f, 6.0f, 8.0f, 10.0f }
            },
            VectorArithmeticCase<Vector4>{
                { 2.0f, 3.0f, 4.0f, 5.0f },
                { 2.0f, 3.0f, 4.0f, 5.0f },
                { 4.0f, 6.0f, 8.0f, 10.0f },
                { 0.0f, 0.0f, 0.0f, 0.0f },
                { 4.0f, 9.0f, 16.0f, 25.0f },
                { 1.0f, 1.0f, 1.0f, 1.0f }
            },
            VectorArithmeticCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, 12.0f },
                { 1.0f, 1.0f, 1.0f, 3.0f },
                { 1.0f, 1.0f, 1.0f, 15.0f },
                { -1.0f, -1.0f, -1.0f, 9.0f },
                { 0.0f, 0.0f, 0.0f, 36.0f },
                { 0.0f, 0.0f, 0.0f, 4.0f }
            }
        };

        static constexpr std::array<VectorSequentialArithmeticCase<Vector4>, 8> sequential_arithmetic_cases = {
            VectorSequentialArithmeticCase<Vector4>{
                { 2.0f, 4.0f, 6.0f, 8.0f },
                { 2.0f, 2.0f, 3.0f, 4.0f },
                { 1.0f, 2.0f, 2.0f, 2.0f },
                { 5.0f, 8.0f, 11.0f, 14.0f },
                { -1.0f, 0.0f, 1.0f, 2.0f },
                { 4.0f, 16.0f, 36.0f, 64.0f },
                { 1.0f, 1.0f, 1.0f, 1.0f }
            },
            VectorSequentialArithmeticCase<Vector4>{
                { -6.0f, -8.0f, -12.0f, -16.0f },
                { 2.0f, 4.0f, 3.0f, 8.0f },
                { 2.0f, 2.0f, 3.0f, 2.0f },
                { -2.0f, -2.0f, -6.0f, -6.0f },
                { -10.0f, -14.0f, -18.0f, -26.0f },
                { -24.0f, -64.0f, -108.0f, -256.0f },
                { -1.5f, -1.0f, -1.333333333f, -1.0f }
            },
            VectorSequentialArithmeticCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, 0.0f },
                { 2.0f, 3.0f, 4.0f, 5.0f },
                { 2.0f, 4.0f, 2.0f, 2.0f },
                { 4.0f, 7.0f, 6.0f, 7.0f },
                { -4.0f, -7.0f, -6.0f, -7.0f },
                { 0.0f, 0.0f, 0.0f, 0.0f },
                { 0.0f, 0.0f, 0.0f, 0.0f }
            },
            VectorSequentialArithmeticCase<Vector4>{
                { 3.0f, -4.0f, 6.0f, -8.0f },
                { -2.0f, 2.0f, -3.0f, 4.0f },
                { 4.0f, 5.0f, 6.0f, 7.0f },
                { 5.0f, 3.0f, 9.0f, 3.0f },
                { 1.0f, -11.0f, 3.0f, -19.0f },
                { -24.0f, -40.0f, -108.0f, -224.0f },
                { -0.375f, -0.4f, -0.333333333f, -0.285714286f }
            },
            VectorSequentialArithmeticCase<Vector4>{
                { 0.5f, 1.5f, 2.5f, 3.5f },
                { 0.5f, 0.5f, 0.5f, 0.5f },
                { 2.0f, -2.0f, 2.0f, -2.0f },
                { 3.0f, 0.0f, 5.0f, 2.0f },
                { -2.0f, 3.0f, 0.0f, 5.0f },
                { 0.5f, -1.5f, 2.5f, -3.5f },
                { 0.5f, -1.5f, 2.5f, -3.5f }
            },
            VectorSequentialArithmeticCase<Vector4>{
                { 4.0f, 6.0f, 8.0f, 10.0f },
                { 1.0f, 1.0f, 1.0f, 1.0f },
                { 2.0f, 2.0f, 2.0f, 2.0f },
                { 7.0f, 9.0f, 11.0f, 13.0f },
                { 1.0f, 3.0f, 5.0f, 7.0f },
                { 8.0f, 12.0f, 16.0f, 20.0f },
                { 2.0f, 3.0f, 4.0f, 5.0f }
            },
            VectorSequentialArithmeticCase<Vector4>{
                { 2.0f, 3.0f, 4.0f, 5.0f },
                { 2.0f, 3.0f, 4.0f, 5.0f },
                { 1.0f, 1.0f, 1.0f, 1.0f },
                { 5.0f, 7.0f, 9.0f, 11.0f },
                { -1.0f, -1.0f, -1.0f, -1.0f },
                { 4.0f, 9.0f, 16.0f, 25.0f },
                { 1.0f, 1.0f, 1.0f, 1.0f }
            },
            VectorSequentialArithmeticCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, 12.0f },
                { 1.0f, 1.0f, 1.0f, 3.0f },
                { 1.0f, 1.0f, 1.0f, 2.0f },
                { 2.0f, 2.0f, 2.0f, 17.0f },
                { -2.0f, -2.0f, -2.0f, 7.0f },
                { 0.0f, 0.0f, 0.0f, 72.0f },
                { 0.0f, 0.0f, 0.0f, 2.0f }
            }
        };

        static constexpr std::array<VectorScalarArithmeticCase<Vector4>, 8> scalar_arithmetic_cases = {
            VectorScalarArithmeticCase<Vector4>{
                { 2.0f, 4.0f, 6.0f, 8.0f },
                2.0f,
                { 4.0f, 8.0f, 12.0f, 16.0f },
                { 1.0f, 2.0f, 3.0f, 4.0f }
            },
            VectorScalarArithmeticCase<Vector4>{
                { -6.0f, -8.0f, -12.0f, -16.0f },
                2.0f,
                { -12.0f, -16.0f, -24.0f, -32.0f },
                { -3.0f, -4.0f, -6.0f, -8.0f }
            },
            VectorScalarArithmeticCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, 0.0f },
                3.0f,
                { 0.0f, 0.0f, 0.0f, 0.0f },
                { 0.0f, 0.0f, 0.0f, 0.0f }
            },
            VectorScalarArithmeticCase<Vector4>{
                { 3.0f, -4.0f, 6.0f, -8.0f },
                -2.0f,
                { -6.0f, 8.0f, -12.0f, 16.0f },
                { -1.5f, 2.0f, -3.0f, 4.0f }
            },
            VectorScalarArithmeticCase<Vector4>{
                { 0.5f, 1.5f, 2.5f, 3.5f },
                0.5f,
                { 0.25f, 0.75f, 1.25f, 1.75f },
                { 1.0f, 3.0f, 5.0f, 7.0f }
            },
            VectorScalarArithmeticCase<Vector4>{
                { 4.0f, 6.0f, 8.0f, 10.0f },
                1.0f,
                { 4.0f, 6.0f, 8.0f, 10.0f },
                { 4.0f, 6.0f, 8.0f, 10.0f }
            },
            VectorScalarArithmeticCase<Vector4>{
                { 2.0f, 3.0f, 4.0f, 5.0f },
                -1.0f,
                { -2.0f, -3.0f, -4.0f, -5.0f },
                { -2.0f, -3.0f, -4.0f, -5.0f }
            },
            VectorScalarArithmeticCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, 12.0f },
                4.0f,
                { 0.0f, 0.0f, 0.0f, 48.0f },
                { 0.0f, 0.0f, 0.0f, 3.0f }
            }
        };

        static constexpr std::array<VectorNegationCase<Vector4>, 7> negation_cases = {
            VectorNegationCase<Vector4>{
                { 2.0f, 4.0f, 6.0f, 8.0f },
                { -2.0f, -4.0f, -6.0f, -8.0f }
            },
            VectorNegationCase<Vector4>{
                { -6.0f, -8.0f, -12.0f, -16.0f },
                { 6.0f, 8.0f, 12.0f, 16.0f }
            },
            VectorNegationCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, 0.0f },
                { 0.0f, 0.0f, 0.0f, 0.0f }
            },
            VectorNegationCase<Vector4>{
                { 3.0f, -4.0f, 6.0f, -8.0f },
                { -3.0f, 4.0f, -6.0f, 8.0f }
            },
            VectorNegationCase<Vector4>{
                { 0.5f, 1.5f, 2.5f, 3.5f },
                { -0.5f, -1.5f, -2.5f, -3.5f }
            },
            VectorNegationCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, 5.0f },
                { 0.0f, 0.0f, 0.0f, -5.0f }
            },
            VectorNegationCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, -5.0f },
                { 0.0f, 0.0f, 0.0f, 5.0f }
            }
        };

        static constexpr std::array<VectorEqualityCase<Vector4>, 6> equality_cases = {
            VectorEqualityCase<Vector4>{
                { 2.0f, 2.0f, 2.0f, 2.0f },
                { 2.0f, 2.0f, 2.0f, 2.0f },
                true
            },
            VectorEqualityCase<Vector4>{
                { 2.0f, 2.0f, 2.0f, 2.0f },
                { 3.0f, 2.0f, 2.0f, 2.0f },
                false
            },
            VectorEqualityCase<Vector4>{
                { 2.0f, 2.0f, 2.0f, 2.0f },
                { 2.0f, 3.0f, 2.0f, 2.0f },
                false
            },
            VectorEqualityCase<Vector4>{
                { 2.0f, 2.0f, 2.0f, 2.0f },
                { 2.0f, 2.0f, 3.0f, 2.0f },
                false
            },
            VectorEqualityCase<Vector4>{
                { 2.0f, 2.0f, 2.0f, 2.0f },
                { 2.0f, 2.0f, 2.0f, 3.0f },
                false
            },
            VectorEqualityCase<Vector4>{
                { 2.0f, 2.0f, 2.0f, 2.0f },
                { 3.0f, 3.0f, 3.0f, 3.0f },
                false
            }
        };

        static constexpr std::array<VectorMagnitudeCase<Vector4>, 8> magnitude_cases = {
            VectorMagnitudeCase<Vector4>{
                { 1.0f, 2.0f, 2.0f, 4.0f },
                25.0f,
                5.0f
            },
            VectorMagnitudeCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, 0.0f },
                0.0f,
                0.0f
            },
            VectorMagnitudeCase<Vector4>{
                { -1.0f, -2.0f, -2.0f, -4.0f },
                25.0f,
                5.0f
            },
            VectorMagnitudeCase<Vector4>{
                { 1.0f, 0.0f, 0.0f, 0.0f },
                1.0f,
                1.0f
            },
            VectorMagnitudeCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, 5.0f },
                25.0f,
                5.0f
            },
            VectorMagnitudeCase<Vector4>{
                { 1.0f, 1.0f, 1.0f, 1.0f },
                4.0f,
                2.0f
            },
            VectorMagnitudeCase<Vector4>{
                { 0.5f, 0.5f, 0.5f, 0.5f },
                1.0f,
                1.0f
            },
            VectorMagnitudeCase<Vector4>{
                { 1.0f, 2.0f, 3.0f, 4.0f },
                30.0f,
                5.477225575f
            }
        };

        static constexpr std::array<VectorDistanceCase<Vector4>, 8> distance_cases = {
            VectorDistanceCase<Vector4>{
                { 1.0f, 1.0f, 1.0f, 1.0f },
                { 2.0f, 3.0f, 3.0f, 5.0f },
                25.0f,
                5.0f
            },
            VectorDistanceCase<Vector4>{
                { 2.0f, 2.0f, 2.0f, 2.0f },
                { 2.0f, 2.0f, 2.0f, 2.0f },
                0.0f,
                0.0f
            },
            VectorDistanceCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, 0.0f },
                { 1.0f, 2.0f, 2.0f, 4.0f },
                25.0f,
                5.0f
            },
            VectorDistanceCase<Vector4>{
                { -1.0f, -2.0f, -2.0f, -4.0f },
                { 0.0f, 0.0f, 0.0f, 0.0f },
                25.0f,
                5.0f
            },
            VectorDistanceCase<Vector4>{
                { 1.0f, 2.0f, 3.0f, 4.0f },
                { 1.0f, 2.0f, 3.0f, 9.0f },
                25.0f,
                5.0f
            },
            VectorDistanceCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, 0.0f },
                { 1.0f, 1.0f, 1.0f, 1.0f },
                4.0f,
                2.0f
            },
            VectorDistanceCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, 0.0f },
                { 0.5f, 0.5f, 0.5f, 0.5f },
                1.0f,
                1.0f
            },
            VectorDistanceCase<Vector4>{
                { 1.0f, 2.0f, 3.0f, 4.0f },
                { -1.0f, -2.0f, -3.0f, -4.0f },
                120.0f,
                10.95445115f
            }
        };

        static constexpr std::array<VectorDotProductCase<Vector4>, 9> dot_product_cases = {
            VectorDotProductCase<Vector4>{
                { 1.0f, 2.0f, 3.0f, 4.0f },
                { 5.0f, 6.0f, 7.0f, 8.0f },
                70.0f
            },
            VectorDotProductCase<Vector4>{
                { 1.0f, 0.0f, 0.0f, 0.0f },
                { 0.0f, 0.0f, 0.0f, 5.0f },
                0.0f
            },
            VectorDotProductCase<Vector4>{
                { 1.0f, 2.0f, 2.0f, 4.0f },
                { 1.0f, 2.0f, 2.0f, 4.0f },
                25.0f
            },
            VectorDotProductCase<Vector4>{
                { 1.0f, 2.0f, 2.0f, 4.0f },
                { -1.0f, -2.0f, -2.0f, -4.0f },
                -25.0f
            },
            VectorDotProductCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, 0.0f },
                { 1.0f, 2.0f, 2.0f, 4.0f },
                0.0f
            },
            VectorDotProductCase<Vector4>{
                { -1.0f, -2.0f, -2.0f, -4.0f },
                { -1.0f, -2.0f, -2.0f, -4.0f },
                25.0f
            },
            VectorDotProductCase<Vector4>{
                { 0.5f, 0.5f, 0.5f, 0.5f },
                { 0.5f, 0.5f, 0.5f, 0.5f },
                1.0f
            },
            VectorDotProductCase<Vector4>{
                { 1.0f, 2.0f, 3.0f, 4.0f },
                { 1.0f, 1.0f, -1.0f, 0.0f },
                0.0f
            },
            VectorDotProductCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, 5.0f },
                { 0.0f, 0.0f, 0.0f, -2.0f },
                -10.0f
            }
        };

        static constexpr std::array<VectorNormalizationCase<Vector4>, 9> normalization_cases = {
            VectorNormalizationCase<Vector4>{
                { 1.0f, 2.0f, 2.0f, 4.0f },
                { 0.2f, 0.4f, 0.4f, 0.8f }
            },
            VectorNormalizationCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, 0.0f },
                { 0.0f, 0.0f, 0.0f, 0.0f }
            },
            VectorNormalizationCase<Vector4>{
                { -1.0f, -2.0f, -2.0f, -4.0f },
                { -0.2f, -0.4f, -0.4f, -0.8f }
            },
            VectorNormalizationCase<Vector4>{
                { 1.0f, 0.0f, 0.0f, 0.0f },
                { 1.0f, 0.0f, 0.0f, 0.0f }
            },
            VectorNormalizationCase<Vector4>{
                { 0.0f, 0.0f, 0.0f, 5.0f },
                { 0.0f, 0.0f, 0.0f, 1.0f }
            },
            VectorNormalizationCase<Vector4>{
                { 1.0f, 1.0f, 1.0f, 1.0f },
                { 0.5f, 0.5f, 0.5f, 0.5f }
            },
            VectorNormalizationCase<Vector4>{
                { 0.5f, 0.5f, 0.5f, 0.5f },
                { 0.5f, 0.5f, 0.5f, 0.5f }
            },
            VectorNormalizationCase<Vector4>{
                { 1.0f, 2.0f, 3.0f, 4.0f },
                { 0.182574186f, 0.365148372f, 0.547722558f, 0.730296743f }
            },
            VectorNormalizationCase<Vector4>{
                { 1.0f, -2.0f, 2.0f, -4.0f },
                { 0.2f, -0.4f, 0.4f, -0.8f }
            }
        };
    };
}