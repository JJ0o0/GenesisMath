#pragma once

#include <genesis/concepts/numeric.hpp>
#include <genesis/vectors/vector.hpp>

#include <type_traits>
#include <concepts>
#include <cstddef>

/**
 * @file vector_traits.hpp
 * @brief Defines vector type traits and compile-time dimension mappings.
 *
 * @since 0.3.0
 */

namespace genesis::math {
    /**
     * @brief Alias for a fixed-size vector specialization.
     *
     * @tparam N Number of vector components.
     * @tparam T Numeric component type. Defaults to float.
     *
     * @note Only dimensions 2, 3, and 4 are supported.
     * @note The component type parameter was introduced in 0.4.0.
     *
     * @see Vector
     *
     * @since 0.3.0
     */
    template<std::size_t N, Numeric T = float>
    requires (N >= 2 && N <= 4)
    using VectorType_t = Vector<N, T>;

    /**
     * @brief Determines whether a type is a Vector specialization.
     *
     * @tparam V Type to evaluate.
     *
     * @note The primary template evaluates to false.
     * @note Valid Vector specializations evaluate to true.
     * @note Const, volatile, and reference qualifiers are not removed.
     *
     * @see VectorLike
     *
     * @since 0.4.0
     */
    template<typename V>
    struct IsVector : public std::false_type {};

    /**
     * @brief Identifies a valid Vector specialization.
     *
     * @tparam N Number of vector components.
     * @tparam T Numeric component type.
     *
     * @note This specialization evaluates to true.
     *
     * @since 0.4.0
     */
    template<std::size_t N, Numeric T>
    requires(N >= 2 && N <= 4)
    struct IsVector<Vector<N, T>> : public std::true_type {};

    /**
     * @brief Identifies supported vector types.
     *
     * Satisfied by any valid specialization of Vector,
     * regardless of const, volatile, or reference qualifiers.
     *
     * @tparam V Type to evaluate.
     *
     * @note Only GenesisMath Vector specializations are recognized.
     * @note Type qualifiers are removed before evaluation.
     *
     * @see IsVector
     * @see Vector
     *
     * @since 0.4.0
     */
    template<typename V>
    concept VectorLike = IsVector<std::remove_cvref_t<V>>::value;
}