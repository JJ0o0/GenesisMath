#pragma once

#include <algorithm>
#include <concepts>
#include <limits>

/**
 * @file approx_equal.hpp
 * @brief Provides approximate floating-point comparison utilities.
 *
 * @since 0.3.1
 */

namespace genesis::math {
    /**
     * @brief Checks whether two floating-point values are approximately equal.
     *
     * Combines absolute and relative tolerances according to:
     *
     * \f[
     * |a-b| \leq \max(\epsilon_{abs},
     * \epsilon_{rel}\max(|a|, |b|))
     * \f]
     *
     * @tparam T Floating-point component type.
     * @param a The first value.
     * @param b The second value.
     * @param abs_tol Absolute tolerance.
     * @param rel_tol Relative tolerance.
     * @return True if the values are approximately equal,
     *         false otherwise.
     *
     * @note Both tolerances default to eight times the machine epsilon.
     * @note Negative or non-finite tolerances are rejected.
     * @note NaN values are never considered equal.
     * @note Infinities are equal only when they have the same sign.
     * @note Intermediate arithmetic avoids overflow.
     *
     * @warning Results remain subject to floating-point rounding.
     * @warning Default tolerances may not be suitable for every application.
     *
     * @since 0.3.1
     */
    template<std::floating_point T>
    constexpr bool approx_equal(
        T a,
        T b,
        T abs_tol = T{8} * std::numeric_limits<T>::epsilon(),
        T rel_tol = T{8} * std::numeric_limits<T>::epsilon()
    ) noexcept {
        const T max_value = std::numeric_limits<T>::max();

        if (
            !(abs_tol >= T{} && abs_tol <= max_value)
            || !(rel_tol >= T{} && rel_tol <= max_value)
        ) {
            return false;
        }

        if (a == b) {
            return true;
        }

        if (
            !(a >= -max_value && a <= max_value)
            || !(b >= -max_value && b <= max_value)
        ) {
            return false;
        }

        const T abs_a = a < T{} ? -a : a;
        const T abs_b = b < T{} ? -b : b;

        const T scale = std::max(abs_a, abs_b);
        const T smaller = std::min(abs_a, abs_b);
        const bool opposite_signs = (a < T{}) != (b < T{});

        if (opposite_signs) {
            if (scale <= abs_tol && smaller <= abs_tol - scale) {
                return true;
            }
        } else {
            if (scale - smaller <= abs_tol) {
                return true;
            }
        }

        const T relative_difference = opposite_signs
            ? T{1} + smaller / scale
            : (scale - smaller) / scale;

        return relative_difference <= rel_tol;
    }
}