#pragma once

#include <genesis/concepts/numeric.hpp>

#include <cstddef>

/**
 * @file vector_storage.hpp
 * @brief Internal storage specializations for fixed-size vectors.
 *
 * @internal
 *
 * @since 0.4.0
 */

namespace genesis::math::detail {
    /**
     * @brief Defines the component storage for a fixed-size vector.
     *
     * Provides dimension-specific storage through partial template
     * specializations, preserving named component access.
     *
     * @tparam N Number of vector components.
     * @tparam T Numeric component type.
     *
     * @note Only dimensions 2, 3, and 4 are supported.
     * @note This type is an internal implementation detail.
     *
     * @internal
     * @since 0.4.0
     */
    template<std::size_t N, Numeric T>
    requires (N >= 2 && N <= 4)
    struct VectorStorage;

    /**
     * @brief Storage specialization for two-dimensional vectors.
     *
     * @tparam T Numeric component type.
     *
     * @internal
     * @since 0.4.0
     */
    template<Numeric T>
    struct VectorStorage<2, T> {
        T x{}; ///< X component. @since 0.4.0
        T y{}; ///< Y component. @since 0.4.0
    };

    /**
     * @brief Storage specialization for three-dimensional vectors.
     *
     * @tparam T Numeric component type.
     *
     * @internal
     * @since 0.4.0
     */
    template<Numeric T>
    struct VectorStorage<3, T> {
        T x{}; ///< X component. @since 0.4.0
        T y{}; ///< Y component. @since 0.4.0
        T z{}; ///< Z component. @since 0.4.0
    };

    /**
     * @brief Storage specialization for four-dimensional vectors.
     *
     * @tparam T Numeric component type.
     *
     * @internal
     * @since 0.4.0
     */
    template<Numeric T>
    struct VectorStorage<4, T> {
        T x{}; ///< X component. @since 0.4.0
        T y{}; ///< Y component. @since 0.4.0
        T z{}; ///< Z component. @since 0.4.0
        T w{}; ///< W component. @since 0.4.0
    };
}