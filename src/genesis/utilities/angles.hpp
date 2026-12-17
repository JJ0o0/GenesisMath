#pragma once

#include <genesis/utilities/constants.hpp>

#include <cmath>
#include <concepts>

/**
 * @file angles.hpp
 * @brief Provides angular conversion and normalization utilities.
 *
 * @since 0.6.0
 */

namespace genesis::math {
    /**
     * @brief Converts an angle from degrees to radians.
     *
     * @tparam T Floating-point type.
     * @param degrees The angle in degrees.
     * @return The equivalent angle in radians.
     *
     * @note The angle is not restricted to a single revolution.
     *
     * @see radians_to_degrees()
     * @see DEG_TO_RAD
     *
     * @since 0.6.0
     */
    template<std::floating_point T>
    constexpr T degrees_to_radians(const T degrees) noexcept {
        return degrees * DEG_TO_RAD<T>;
    }

    /**
     * @brief Converts an angle from radians to degrees.
     *
     * @tparam T Floating-point type.
     * @param radians The angle in radians.
     * @return The equivalent angle in degrees.
     *
     * @note The angle is not restricted to a single revolution.
     *
     * @see degrees_to_radians()
     * @see RAD_TO_DEG
     *
     * @since 0.6.0
     */
    template<std::floating_point T>
    constexpr T radians_to_degrees(const T radians) noexcept {
        return radians * RAD_TO_DEG<T>;
    }

    /**
     * @brief Wraps an angle into the interval [-pi, pi).
     *
     * @tparam T Floating-point type.
     * @param angle The angle in radians.
     * @return The equivalent wrapped angle in radians.
     *
     * @note Complete revolutions are removed using std::fmod().
     * @note Positive pi wraps to negative pi.
     * @note Non-finite inputs produce NaN on IEC 60559
     *       floating-point implementations.
     *
     * @see PI
     * @see TWO_PI
     *
     * @since 0.6.0
     */
    template<std::floating_point T>
    T wrap_angle(const T angle) noexcept {
        const T remainder = std::fmod(angle, TWO_PI<T>);

        if (remainder >= PI<T>) {
            return remainder - TWO_PI<T>;
        } else if (remainder < -PI<T>) {
            return remainder + TWO_PI<T>;
        }

        return remainder;
    }
}