#pragma once

#include <genesis/vectors/vector2.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector4.hpp>

#include <concepts>
#include <cstddef>

/**
 * @file vector_traits.hpp
 * @brief Defines vector type traits and compile-time dimension mappings.
 */

namespace genesis::math {
    /**
     * @brief Maps a vector dimension to its corresponding vector type.
     *
     * @tparam N Number of vector components.
     *
     * @note Only dimensions 2, 3, and 4 are supported.
     * @note Unsupported dimensions have no defined specialization.
     *
     * @see VectorType_t
     *
     * @since 0.3.0
     */
    template<std::size_t N>
    struct VectorType;

    /**
     * @brief Maps dimension 2 to Vector2.
     *
     * @since 0.3.0
     */
    template<>
    struct VectorType<2> {
        using type = Vector2; ///< The corresponding vector type.
    };

    /**
     * @brief Maps dimension 3 to Vector3.
     *
     * @since 0.3.0
     */
    template<>
    struct VectorType<3> {
        using type = Vector3; ///< The corresponding vector type.
    };

    /**
     * @brief Maps dimension 4 to Vector4.
     *
     * @since 0.3.0
     */
    template<>
    struct VectorType<4> {
        using type = Vector4; ///< The corresponding vector type.
    };

    /**
     * @brief Alias for the vector type associated with a given dimension.
     *
     * @tparam N Number of vector components.
     *
     * @note Only dimensions 2, 3, and 4 are supported.
     *
     * @see VectorType
     *
     * @since 0.3.0
     */
    template<std::size_t N>
    using VectorType_t = typename VectorType<N>::type;

    /**
     * @brief Identifies supported vector types.
     *
     * @tparam V Type to evaluate.
     *
     * @note Satisfied exclusively by Vector2, Vector3, and Vector4.
     *
     * @since 0.3.0
     */
    template<typename V>
    concept Vector = (
        std::same_as<V, Vector2>
        || std::same_as<V, Vector3>
        || std::same_as<V, Vector4>
    );
}