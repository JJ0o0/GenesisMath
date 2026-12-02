#pragma once

namespace genesis::math::tests {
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
}