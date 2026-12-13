#pragma once

#include <genesis/vectors/vector.hpp>

/**
 * @file vector3.hpp
 * @brief Provides predefined three-dimensional vector aliases.
 *
 * @since 0.1.0
 */

namespace genesis::math {
    /**
     * @brief Three-dimensional vector with single-precision components.
     *
     * @note Since 0.4.0, this type is an alias for a Vector specialization.
     * @see Vector
     *
     * @since 0.1.0
     */
    using Vector3 = Vector<3, float>;

    /**
     * @brief Three-dimensional vector with signed integer components.
     *
     * @see Vector
     *
     * @since 0.4.0
     */
    using Vector3i = Vector<3, int>;

    /**
     * @brief Three-dimensional vector with double-precision components.
     *
     * @see Vector
     *
     * @since 0.4.0
     */
    using Vector3d = Vector<3, double>;
}