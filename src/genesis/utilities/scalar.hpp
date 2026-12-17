#pragma once

#include <algorithm>
#include <concepts>

namespace genesis::math {
    template<std::floating_point T>
    constexpr T saturate(const T value) noexcept {
        return std::clamp(value, T{0}, T{1});
    }
}