#pragma once

#include <algorithm>
#include <cmath>
#include <concepts>

namespace genesis::math {
    template<std::floating_point T>
    constexpr T inverse_lerp(const T a, const T b, const T value) noexcept {
        return a == b ? T{0} : (value - a) / (b - a);
    }

    template<std::floating_point T>
    constexpr T remap(
        const T value, 
        const T from_min, const T from_max, 
        const T to_min, const T to_max
    ) noexcept {
        return from_min == from_max ? to_min : std::lerp(to_min, to_max, inverse_lerp(from_min, from_max, value));
    }

    template<std::floating_point T>
    constexpr T smoothstep(const T edge0, const T edge1, const T value) noexcept {
        const T t = std::clamp(inverse_lerp(edge0, edge1, value), T{0}, T{1});
        return (t * t) * (T{3} - (T{2} * t));
    }

    template<std::floating_point T>
    constexpr T smootherstep(const T edge0, const T edge1, const T value) noexcept {
        const T t = std::clamp(inverse_lerp(edge0, edge1, value), T{0}, T{1});
        return (t * t * t) * (t * ((T{6} * t) - T{15}) + T{10});
    }
}