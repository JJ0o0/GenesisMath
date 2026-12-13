#pragma once

#include <genesis/vectors/vector.hpp>

/**
 * @file vector4.hpp
 * @brief Provides predefined four-dimensional vector aliases.
 *
 * @since 0.2.0
 */

namespace genesis::math {
    /**
     * @brief Four-dimensional vector with single-precision components.
     *
     * @note Since 0.4.0, this type is an alias for a Vector specialization.
     * @see Vector
     *
     * @since 0.2.0
     */
    using Vector4 = Vector<4, float>;

    /**
     * @brief Four-dimensional vector with signed integer components.
     *
     * @see Vector
     *
     * @since 0.4.0
     */
    using Vector4i = Vector<4, int>;

    /**
     * @brief Four-dimensional vector with double-precision components.
     *
     * @see Vector
     *
     * @since 0.4.0
     */
    using Vector4d = Vector<4, double>;
}