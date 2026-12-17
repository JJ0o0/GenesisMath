#pragma once

#include <concepts>
#include <numbers>

/**
 * @file constants.hpp
 * @brief Defines mathematical constants and angular conversion factors.
 *
 * @since 0.6.0
 */

namespace genesis::math {
    /**
     * @brief The mathematical constant pi.
     *
     * @tparam T Floating-point type. Defaults to float.
     *
     * @since 0.6.0
     */
    template<std::floating_point T = float>
    inline constexpr T PI = std::numbers::pi_v<T>;

    /**
     * @brief Twice pi, corresponding to a full revolution in radians.
     *
     * @tparam T Floating-point type. Defaults to float.
     *
     * @since 0.6.0
     */
    template<std::floating_point T = float>
    inline constexpr T TWO_PI = PI<T> * T{2};

    /**
     * @brief Half of pi, corresponding to 90 degrees in radians.
     *
     * @tparam T Floating-point type. Defaults to float.
     *
     * @since 0.6.0
     */
    template<std::floating_point T = float>
    inline constexpr T HALF_PI = PI<T> / T{2};

    /**
     * @brief One quarter of pi, corresponding to 45 degrees in radians.
     *
     * @tparam T Floating-point type. Defaults to float.
     *
     * @since 0.6.0
     */
    template<std::floating_point T = float>
    inline constexpr T QUARTER_PI = HALF_PI<T> / T{2};

    /**
     * @brief The multiplicative inverse of pi.
     *
     * @tparam T Floating-point type. Defaults to float.
     *
     * @since 0.6.0
     */
    template<std::floating_point T = float>
    inline constexpr T INV_PI = T{1} / PI<T>;

    /**
     * @brief The multiplicative inverse of twice pi.
     *
     * @tparam T Floating-point type. Defaults to float.
     *
     * @since 0.6.0
     */
    template<std::floating_point T = float>
    inline constexpr T INV_TWO_PI = T{1} / TWO_PI<T>;

    /**
     * @brief Multiplicative factor for converting degrees to radians.
     *
     * @tparam T Floating-point type. Defaults to float.
     *
     * @see degrees_to_radians()
     *
     * @since 0.6.0
     */
    template<std::floating_point T = float>
    inline constexpr T DEG_TO_RAD = PI<T> / T{180};

    /**
     * @brief Multiplicative factor for converting radians to degrees.
     *
     * @tparam T Floating-point type. Defaults to float.
     *
     * @see radians_to_degrees()
     *
     * @since 0.6.0
     */
    template<std::floating_point T = float>
    inline constexpr T RAD_TO_DEG = T{180} / PI<T>;

    /**
     * @brief Euler's number, the base of the natural logarithm.
     *
     * @tparam T Floating-point type. Defaults to float.
     *
     * @since 0.6.0
     */
    template<std::floating_point T = float>
    inline constexpr T E = std::numbers::e_v<T>;

    /**
     * @brief The positive square root of two.
     *
     * @tparam T Floating-point type. Defaults to float.
     *
     * @since 0.6.0
     */
    template<std::floating_point T = float>
    inline constexpr T SQRT_TWO = std::numbers::sqrt2_v<T>;
}