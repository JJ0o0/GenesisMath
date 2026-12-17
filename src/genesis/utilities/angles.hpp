#pragma once

#include <genesis/utilities/constants.hpp>

#include <concepts>
#include <cmath>

namespace genesis::math {
    template<std::floating_point T>
    constexpr T degrees_to_radians(const T degrees) noexcept {
        return degrees * DEG_TO_RAD<T>;
    }

    template<std::floating_point T>
    constexpr T radians_to_degrees(const T radians) noexcept {
        return radians * RAD_TO_DEG<T>;
    }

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