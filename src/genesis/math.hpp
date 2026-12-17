#pragma once

/**
 * @file math.hpp
 * @brief Main entry point of the GenesisMath library.
 *
 * Includes the public mathematical types and utilities provided by
 * GenesisMath.
 *
 * @since 0.1.0
 */

/**
 * @namespace genesis
 * @brief Root namespace of the Genesis Engine.
 *
 * Contains the core modules, libraries, and systems that compose the
 * Genesis Engine ecosystem.
 *
 * @since 0.1.0
 */

/**
 * @namespace genesis::math
 * @brief Mathematical foundation of the Genesis Engine.
 *
 * Provides mathematical types and operations for graphics, geometry,
 * and game development.
 *
 * Designed as a lightweight, standalone, header-only mathematics
 * library with no external runtime dependencies.
 *
 * @since 0.1.0
 */

#include <genesis/concepts/numeric.hpp>

#include <genesis/utilities/approx_equal.hpp>
#include <genesis/utilities/interpolation.hpp>
#include <genesis/utilities/constants.hpp>
#include <genesis/utilities/geometry.hpp>
#include <genesis/utilities/angles.hpp>
#include <genesis/utilities/scalar.hpp>

#include <genesis/vectors/vector_traits.hpp>
#include <genesis/vectors/vector2.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector4.hpp>
#include <genesis/vectors/vector.hpp>

#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <genesis/quaternions/quaternion.hpp>

#include <genesis/transformations/transformations.hpp>
#include <genesis/transformations/conventions.hpp>
