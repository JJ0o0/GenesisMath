#pragma once

#include <algorithm>
#include <cmath>
#include <concepts>

/**
 * @file interpolation.hpp
 * @brief Provides scalar interpolation and range mapping utilities.
 *
 * @since 0.6.0
 */

namespace genesis::math {
    /**
     * @brief Computes the relative position of a value within an interval.
     *
     * The interpolation factor is calculated as:
     *
     * \f[
     * t = \frac{x-a}{b-a}
     * \f]
     *
     * @tparam T Floating-point type.
     * @param a The first endpoint of the interval.
     * @param b The second endpoint of the interval.
     * @param value The value to evaluate.
     * @return The interpolation factor, or zero if a and b are equal.
     *
     * @note The result is not clamped. Values outside the interval
     *       may produce factors outside [0, 1].
     * @note Reversed intervals are supported.
     *
     * @see remap()
     *
     * @since 0.6.0
     */
    template<std::floating_point T>
    constexpr T inverse_lerp(const T a, const T b, const T value) noexcept {
        return a == b ? T{0} : (value - a) / (b - a);
    }

    /**
     * @brief Maps a value from one interval to another.
     *
     * Preserves the relative position of the value within
     * the source interval.
     *
     * @tparam T Floating-point type.
     * @param value The value to remap.
     * @param from_min The first endpoint of the source interval.
     * @param from_max The second endpoint of the source interval.
     * @param to_min The first endpoint of the destination interval.
     * @param to_max The second endpoint of the destination interval.
     * @return The mapped value, or to_min if the source endpoints are equal.
     *
     * @note Extrapolation is permitted.
     * @note Both source and destination intervals may be reversed.
     *
     * @see inverse_lerp()
     *
     * @since 0.6.0
     */
    template<std::floating_point T>
    constexpr T remap(
        const T value,
        const T from_min, const T from_max,
        const T to_min, const T to_max
    ) noexcept {
        return from_min == from_max ? to_min : std::lerp(to_min, to_max, inverse_lerp(from_min, from_max, value));
    }

    /**
     * @brief Computes a smooth cubic interpolation factor.
     *
     * After normalization and clamping, the interpolation factor
     * is evaluated using the polynomial:
     *
     * \f[
     * f(t) = 3t^2 - 2t^3
     * \f]
     *
     * The first derivative is zero at both endpoints.
     *
     * @tparam T Floating-point type.
     * @param edge0 The first endpoint of the interpolation interval.
     * @param edge1 The second endpoint of the interpolation interval.
     * @param value The value to evaluate.
     * @return The smoothed interpolation factor, or zero if the
     *         endpoints are equal.
     *
     * @note The normalized input is clamped to [0, 1].
     * @note Reversed intervals are supported.
     *
     * @see inverse_lerp()
     * @see smootherstep()
     *
     * @since 0.6.0
     */
    template<std::floating_point T>
    constexpr T smoothstep(const T edge0, const T edge1, const T value) noexcept {
        T t = inverse_lerp(edge0, edge1, value);
        t = std::clamp(t, T{0}, T{1});

        return (t * t) * (T{3} - (T{2} * t));
    }

    /**
     * @brief Computes a smooth quintic interpolation factor.
     *
     * After normalization and clamping, the interpolation factor
     * is evaluated using the polynomial:
     *
     * \f[
     * f(t) = 6t^5 - 15t^4 + 10t^3
     * \f]
     *
     * Both the first and second derivatives are zero at the endpoints.
     *
     * @tparam T Floating-point type.
     * @param edge0 The first endpoint of the interpolation interval.
     * @param edge1 The second endpoint of the interpolation interval.
     * @param value The value to evaluate.
     * @return The smoothed interpolation factor, or zero if the
     *         endpoints are equal.
     *
     * @note The normalized input is clamped to [0, 1].
     * @note Reversed intervals are supported.
     *
     * @see inverse_lerp()
     * @see smoothstep()
     *
     * @since 0.6.0
     */
    template<std::floating_point T>
    constexpr T smootherstep(const T edge0, const T edge1, const T value) noexcept {
        const T t = std::clamp(inverse_lerp(edge0, edge1, value), T{0}, T{1});
        return (t * t * t) * (t * ((T{6} * t) - T{15}) + T{10});
    }
}