#pragma once

#include <algorithm>
#include <concepts>

/**
 * @file scalar.hpp
 * @brief Provides scalar mathematical utilities.
 *
 * @since 0.6.0
 */

namespace genesis::math {
    /**
     * @brief Clamps a floating-point value to the interval [0, 1].
     *
     * @tparam T Floating-point type.
     * @param value The value to clamp.
     * @return Zero if the value is below zero, one if the value is
     *         above one, or the original value otherwise.
     *
     * @since 0.6.0
     */
    template<std::floating_point T>
    constexpr T saturate(const T value) noexcept {
        return std::clamp(value, T{0}, T{1});
    }
}