#pragma once

#include <genesis/vectors/vector.hpp>

/**
 * @file vector2.hpp
 * @brief Provides predefined two-dimensional vector aliases.
 *
 * @since 0.1.0
 */

namespace genesis::math {
    /**
     * @brief Two-dimensional vector with single-precision components.
     *
     * @note Since 0.4.0, this type is an alias for a Vector specialization.
     * @see Vector
     *
     * @since 0.1.0
     */
    using Vector2 = Vector<2, float>;

    /**
     * @brief Two-dimensional vector with signed integer components.
     *
     * @see Vector
     *
     * @since 0.4.0
     */
    using Vector2i = Vector<2, int>;

    /**
     * @brief Two-dimensional vector with double-precision components.
     *
     * @see Vector
     *
     * @since 0.4.0
     */    
    using Vector2d = Vector<2, double>;
}