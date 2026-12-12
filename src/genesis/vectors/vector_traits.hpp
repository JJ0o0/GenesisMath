#pragma once

#include <genesis/concepts/numeric.hpp>
#include <genesis/vectors/vector.hpp>

#include <type_traits>
#include <concepts>
#include <cstddef>

/**
 * @file vector_traits.hpp
 * @brief Defines vector type traits and compile-time dimension mappings.
 */

namespace genesis::math {
    template<std::size_t N, Numeric T = float>
    requires (N >= 2 && N <= 4)
    using VectorType_t = Vector<N, T>;

    template<typename V>
    struct IsVector : public std::false_type {};

    template<std::size_t N, Numeric T>
    requires(N >= 2 && N <= 4)
    struct IsVector<Vector<N, T>> : public std::true_type {};

    template<typename V>
    concept VectorLike = IsVector<std::remove_cvref_t<V>>::value;
}