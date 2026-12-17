#pragma once

/**
 * @file conventions.hpp
 * @brief Defines coordinate system and clip-space depth conventions.
 *
 * @since 0.5.0
 */

namespace genesis::math {
    /**
     * @brief Specifies the handedness of a coordinate system.
     *
     * Determines the viewing direction along the Z axis
     * when constructing view and projection matrices.
     *
     * @note Independent of the matrix storage layout.
     *
     * @since 0.5.0
     */
    enum class Handedness {
        RightHanded, ///< Uses the negative Z axis as the viewing direction. @since 0.5.0
        LeftHanded   ///< Uses the positive Z axis as the viewing direction. @since 0.5.0
    };

    /**
     * @brief Specifies the normalized device coordinate depth range.
     *
     * Determines how the near and far clipping planes
     * are mapped along the depth axis after perspective division.
     *
     * @note Independent of the coordinate system handedness
     * and matrix storage layout.
     *
     * @since 0.5.0
     */
    enum class ClipDepthRange {
        NegativeOneToOne, ///< Maps depth to the interval [-1, 1]. @since 0.5.0
        ZeroToOne         ///< Maps depth to the interval [0, 1]. @since 0.5.0
    };
}