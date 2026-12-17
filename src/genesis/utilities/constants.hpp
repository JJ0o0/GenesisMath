#pragma once

#include <concepts>
#include <numbers>

namespace genesis::math {
    template<std::floating_point T = float>
    inline constexpr T PI = std::numbers::pi_v<T>;

    template<std::floating_point T = float>
    inline constexpr T TWO_PI = PI<T> * T{2};

    template<std::floating_point T = float>
    inline constexpr T HALF_PI = PI<T> / T{2};

    template<std::floating_point T = float>
    inline constexpr T QUARTER_PI = HALF_PI<T> / T{2};

    template<std::floating_point T = float>
    inline constexpr T INV_PI = T{1} / PI<T>;

    template<std::floating_point T = float>
    inline constexpr T INV_TWO_PI = T{1} / TWO_PI<T>;

    template<std::floating_point T = float>
    inline constexpr T DEG_TO_RAD = PI<T> / T{180};

    template<std::floating_point T = float>
    inline constexpr T RAD_TO_DEG = T{180} / PI<T>;

    template<std::floating_point T = float>
    inline constexpr T E = std::numbers::e_v<T>;

    template<std::floating_point T = float>
    inline constexpr T SQRT_TWO = std::numbers::sqrt2_v<T>;
}