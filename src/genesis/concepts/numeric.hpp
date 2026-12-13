#pragma once

#include <type_traits>

/**
 * @file numeric.hpp
 * @brief Defines the Numeric concept for arithmetic component types.
 *
 * @since 0.3.0
 */

namespace genesis::math {
    /**
     * @brief Constrains a type to supported numeric types.
     *
     * Accepts integral and floating-point types, including signed char
     * and unsigned char.
     *
     * Excludes boolean types, character types other than signed char
     * and unsigned char, and const- or volatile-qualified types.
     *
     * @tparam T Type to evaluate.
     *
     * @note Non-arithmetic types, including pointers, references,
     * arrays and enumerations, do not satisfy this concept.
     *
     * @since 0.3.0
     */
    template<typename T>
    concept Numeric = 
        std::is_arithmetic_v<T>
        && !std::is_same_v<T, bool>
        && !std::is_same_v<T, char>
        && !std::is_same_v<T, wchar_t>
        && !std::is_same_v<T, char8_t>
        && !std::is_same_v<T, char16_t>
        && !std::is_same_v<T, char32_t>
        && !std::is_const_v<T>
        && !std::is_volatile_v<T>;
}