#pragma once

#include <genesis/concepts/numeric.hpp>

#include <cstddef>

namespace genesis::math::detail {
    template<std::size_t N, Numeric T>
    requires (N >= 2 && N <= 4)
    struct VectorStorage;

    template<Numeric T>
    struct VectorStorage<2, T> {
        T x{};
        T y{};
    };

    template<Numeric T>
    struct VectorStorage<3, T> {
        T x{};
        T y{};
        T z{};
    };

    template<Numeric T>
    struct VectorStorage<4, T> {
        T x{};
        T y{};
        T z{};
        T w{};
    };
}