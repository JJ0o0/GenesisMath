#pragma once

#include <genesis/utilities/approx_equal.hpp>

#include <stdexcept>
#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <limits>
#include <cmath>

/**
 * @file vector3.hpp
 * @brief Defines the three-dimensional vector type.
 */

namespace genesis::math {
    /**
     * @brief Represents a three-dimensional vector.
     *
     * Contains three floating-point components, initialized to zero by default.
     *
     * Supports arithmetic operations, geometric calculations,
     * normalization, dot products, and cross products.
     *
     * @note Vector multiplication and division are performed component-wise.
     * @since 0.1.0
     */
    struct Vector3 {
        /**
         * @brief Numeric component type of the vector.
         *
         * @since 0.3.0
         */
        using value_type = float;

        float x = 0.0f; ///< The X component of the vector.
        float y = 0.0f; ///< The Y component of the vector.
        float z = 0.0f; ///< The Z component of the vector.

        /**
         * @brief Provides indexed access to a vector component.
         *
         * @param index Zero-based component index.
         * @return Mutable reference to the selected component.
         *
         * @pre The index must be less than size().
         *
         * @note Components are indexed in coordinate order.
         * @warning An invalid index terminates the program.
         *
         * @since 0.3.0
         */
        constexpr float& operator[](std::size_t index) noexcept {
            assert(index < size());

            switch (index) {
                case 0: return x;
                case 1: return y;
                case 2: return z;
                default: std::abort();
            }
        }

        /**
         * @brief Provides read-only indexed access to a vector component.
         *
         * @param index Zero-based component index.
         * @return Constant reference to the selected component.
         *
         * @pre The index must be less than size().
         *
         * @note Components are indexed in coordinate order.
         * @warning An invalid index terminates the program.
         *
         * @since 0.3.0
         */
        constexpr const float& operator[](std::size_t index) const noexcept {
            assert(index < size());

            switch (index) {
                case 0: return x;
                case 1: return y;
                case 2: return z;
                default: std::abort();
            }
        }

        /**
         * @brief Returns the negation of this vector.
         *
         * @return A new vector with all components negated.
         *
         * @note The original vector remains unchanged.
         *
         * \f$-\vec{v} = (-x, -y, -z)\f$
         */
        constexpr Vector3 operator-() const noexcept {
            return {-this->x, -this->y, -this->z};
        }
        
        /**
         * @brief Adds another vector to this vector in-place.
         *
         * @param other The vector to add.
         * @return A reference to this vector.
         */
        constexpr Vector3& operator+=(const Vector3& other) noexcept {
            this->x += other.x;
            this->y += other.y;
            this->z += other.z;
            return *this;
        }

        /**
         * @brief Subtracts another vector from this vector in-place.
         *
         * @param other The vector to subtract.
         * @return A reference to this vector.
         */
        constexpr Vector3& operator-=(const Vector3& other) noexcept {
            this->x -= other.x;
            this->y -= other.y;
            this->z -= other.z;
            return *this;
        }

        /**
         * @brief Multiplies each component of this vector by a scalar in-place.
         *
         * @param scalar The multiplication factor.
         * @return A reference to this vector.
         */
        constexpr Vector3& operator*=(float scalar) noexcept {
            this->x *= scalar;
            this->y *= scalar;
            this->z *= scalar;
            return *this;
        }

        /**
         * @brief Performs component-wise multiplication in-place.
         *
         * @param other The vector to multiply by.
         * @return A reference to this vector.
         *
         * @note This operation is not a dot product.
         */
        constexpr Vector3& operator*=(const Vector3& other) noexcept {
            this->x *= other.x;
            this->y *= other.y;
            this->z *= other.z;
            return *this;
        }

        /**
         * @brief Divides each component of this vector by a scalar in-place.
         *
         * @param scalar The divisor.
         * @return A reference to this vector.
         *
         * @warning Division by zero follows IEEE 754 floating-point behavior
         *          under standard floating-point settings.
         */
        constexpr Vector3& operator/=(float scalar) noexcept {
            this->x /= scalar;
            this->y /= scalar;
            this->z /= scalar;
            return *this;
        }

        /**
         * @brief Performs component-wise division in-place.
         *
         * @param other The vector containing the divisors.
         * @return A reference to this vector.
         *
         * @warning Division by a zero component may produce infinity or NaN
         *          under standard IEEE 754 floating-point behavior.
         */
        constexpr Vector3& operator/=(const Vector3& other) noexcept {
            this->x /= other.x;
            this->y /= other.y;
            this->z /= other.z;
            return *this;
        }

        /**
         * @brief Adds two vectors component-wise.
         *
         * @param a The first vector.
         * @param b The second vector.
         * @return A new vector representing the sum.
         */
        friend constexpr Vector3 operator+(Vector3 a, const Vector3& b) noexcept {
            a += b;
            return a;
        }

        /**
         * @brief Subtracts two vectors component-wise.
         *
         * @param a The vector to subtract from.
         * @param b The vector to subtract.
         * @return A new vector representing the difference.
         */  
        friend constexpr Vector3 operator-(Vector3 a, const Vector3& b) noexcept {
            a -= b;
            return a;
        }

        /**
         * @brief Performs component-wise multiplication of two vectors.
         *
         * @param a The first vector.
         * @param b The second vector.
         * @return A new vector containing the component-wise products.
         *
         * @note This operation is also known as the Hadamard product.
         */
        friend constexpr Vector3 operator*(Vector3 a, const Vector3& b) noexcept {
            a *= b;
            return a;
        }

        /**
         * @brief Multiplies a vector by a scalar.
         *
         * @param a The vector to scale.
         * @param scalar The multiplication factor.
         * @return A new scaled vector.
         */
        friend constexpr Vector3 operator*(Vector3 a, float scalar) noexcept {
            a *= scalar;
            return a;
        }

        /**
         * @brief Multiplies a scalar by a vector.
         *
         * @param scalar The multiplication factor.
         * @param a The vector to scale.
         * @return A new scaled vector.
         */
        friend constexpr Vector3 operator*(float scalar, Vector3 a) noexcept {
            a *= scalar;
            return a;
        }

        /**
         * @brief Performs component-wise division of two vectors.
         *
         * @param a The vector containing the dividends.
         * @param b The vector containing the divisors.
         * @return A new vector containing the component-wise quotients.
         *
         * @warning Division by a zero component may produce infinity or NaN
         *          under standard IEEE 754 floating-point behavior.
         */  
        friend constexpr Vector3 operator/(Vector3 a, const Vector3& b) noexcept {
            a /= b;
            return a;
        }

        /**
         * @brief Divides each component of a vector by a scalar.
         *
         * @param a The vector to divide.
         * @param scalar The divisor.
         * @return A new vector containing the scaled components.
         *
         * @warning Division by zero follows IEEE 754 floating-point behavior
         *          under standard floating-point settings.
         */ 
        friend constexpr Vector3 operator/(Vector3 a, float scalar) noexcept {
            a /= scalar;
            return a;
        }

        /**
         * @brief Provides checked access to a vector component.
         *
         * @param index Zero-based component index.
         * @return Mutable reference to the selected component.
         *
         * @throws std::out_of_range If the index is greater than
         *         or equal to size().
         *
         * @note Components are indexed in coordinate order.
         *
         * @see operator[]
         *
         * @since 0.3.1
         */
        constexpr float& at(std::size_t index) {
            if (index >= size()) {
                throw std::out_of_range("Vector3 index out of range");
            }

            return (*this)[index];
        }

        /**
         * @brief Provides checked read-only access to a vector component.
         *
         * @param index Zero-based component index.
         * @return Constant reference to the selected component.
         *
         * @throws std::out_of_range If the index is greater than
         *         or equal to size().
         *
         * @note Components are indexed in coordinate order.
         *
         * @see operator[]
         *
         * @since 0.3.1
         */
        constexpr const float& at(std::size_t index) const {
            if (index >= size()) {
                throw std::out_of_range("Vector3 index out of range");
            }

            return (*this)[index];
        }

        /**
         * @brief Returns the number of components in this vector type.
         *
         * @return The number of vector components.
         *
         * @since 0.3.0
         */
        static constexpr std::size_t size() noexcept {
            return 3;
        }

        /**
         * @brief Checks whether this vector is approximately equal to another.
         *
         * Compares corresponding components using absolute and relative
         * floating-point tolerances.
         *
         * @param other The vector to compare with.
         * @param abs_tol Absolute tolerance.
         * @param rel_tol Relative tolerance.
         * @return True if all corresponding components are approximately equal.
         *
         * @see genesis::math::approx_equal
         *
         * @since 0.3.1
         */
        constexpr bool approx_equal(
            const Vector3& other,
            float abs_tol = 8.0f * std::numeric_limits<float>::epsilon(),
            float rel_tol = 8.0f * std::numeric_limits<float>::epsilon()
        ) const noexcept {
            for (std::size_t i = 0; i < size(); i++) {
                if (!genesis::math::approx_equal(
                    (*this)[i], other[i], abs_tol, rel_tol
                )) {
                    return false;
                }
            }

            return true;
        }

        /**
         * @brief Computes the squared magnitude of this vector.
         *
         * \f[
         * \|\vec{v}\|^2 = x^2 + y^2 + z^2
         * \f]
         *
         * @return The squared magnitude of the vector.
         *
         * @note Avoids the square root operation, making it useful
         * for magnitude comparisons.
         *
         * @see magnitude()
         */
        constexpr float magnitude_squared() const noexcept {
            return (x * x) + (y * y) + (z * z);
        }

        /**
         * @brief Computes the Euclidean magnitude of this vector.
         *
         * \f[
         * \|\vec{v}\| = \sqrt{x^2 + y^2 + z^2}
         * \f]
         *
         * @return The magnitude of the vector.
         *
         * @see magnitude_squared()
         */
        float magnitude() const noexcept {
            return std::sqrt(magnitude_squared());
        }

        /**
         * @brief Computes the squared distance between two vectors.
         *
         * \f[
         * d^2(\vec{a}, \vec{b}) =
         * (b_x-a_x)^2 + (b_y-a_y)^2 + (b_z-a_z)^2
         * \f]
         *
         * @param other The vector to measure the distance to.
         * @return The squared Euclidean distance.
         *
         * @note Useful for distance comparisons without computing
         * a square root.
         *
         * @see distance()
         */        
        constexpr float distance_squared(const Vector3& other) const noexcept {
            Vector3 sub = other - *this;
            return sub.magnitude_squared();
        }

        /**
         * @brief Computes the Euclidean distance between two vectors.
         *
         * \f[
         * d(\vec{a}, \vec{b}) =
         * \sqrt{(b_x-a_x)^2 + (b_y-a_y)^2 + (b_z-a_z)^2}
         * \f]
         *
         * @param other The vector to measure the distance to.
         * @return The Euclidean distance between the vectors.
         *
         * @see distance_squared()
         */
        float distance(const Vector3& other) const noexcept {
            return std::sqrt(distance_squared(other));
        }

        /**
         * @brief Computes the dot product of two vectors.
         *
         * \f[
         * \vec{a} \cdot \vec{b} =
         * a_x b_x + a_y b_y + a_z b_z
         * \f]
         *
         * Geometrically, the dot product is defined as:
         *
         * \f[
         * \vec{a} \cdot \vec{b} =
         * \|\vec{a}\| \|\vec{b}\| \cos(\theta)
         * \f]
         *
         * @param other The second vector.
         * @return The scalar dot product.
         *
         * @note The dot product is commutative.
         *
         * @see cross()
         */
        constexpr float dot(const Vector3& other) const noexcept {
            return (this->x * other.x) + (this->y * other.y) + (this->z * other.z);
        }

        /**
         * @brief Computes the cross product of two vectors.
         *
         * \f[
         * \vec{a} \times \vec{b} =
         * \begin{pmatrix}
         * a_y b_z - a_z b_y \\
         * a_z b_x - a_x b_z \\
         * a_x b_y - a_y b_x
         * \end{pmatrix}
         * \f]
         *
         * The resulting vector is orthogonal to both input vectors.
         * Its direction follows the right-hand rule, and its magnitude
         * represents the area of the parallelogram formed by them.
         *
         * \f[
         * \|\vec{a} \times \vec{b}\| =
         * \|\vec{a}\| \|\vec{b}\| \sin(\theta)
         * \f]
         *
         * @param other The second vector.
         * @return The resulting cross product vector.
         *
         * @note The cross product is anti-commutative.
         * @note Parallel vectors produce a zero vector in exact arithmetic.
         *
         * @see dot()
         */
        constexpr Vector3 cross(const Vector3& other) const noexcept {
            return {
                (this->y * other.z) - (this->z * other.y),  
                (this->z * other.x) - (this->x * other.z),  
                (this->x * other.y) - (this->y * other.x)  
            };
        }
  
        /**
         * @brief Returns a normalized copy of this vector.
         *
         * \f[
         * \hat{v} = \frac{\vec{v}}{\|\vec{v}\|}
         * \f]
         *
         * @return A new vector with unit magnitude, or the original
         *         vector if its computed magnitude is zero.
         *
         * @note The original vector remains unchanged.
         *
         * @see normalize()
         */
        Vector3 normalized() const noexcept {
            float mag = magnitude();
            if (mag == 0) {
                return *this;
            }

            return *this / mag;
        }

        /**
         * @brief Normalizes this vector in-place.
         *
         * \f[
         * \vec{v} \leftarrow \frac{\vec{v}}{\|\vec{v}\|}
         * \f]
         *
         * @return A reference to this vector.
         *
         * @note If the computed magnitude is zero, the vector
         *       remains unchanged.
         *
         * @see normalized()
         */
        Vector3& normalize() noexcept {
            *this = normalized();
            return *this;
        }
    };

    /**
     * @brief Compares two vectors for component-wise equality.
     *
     * \f[
     * \vec{a} = \vec{b} \iff
     * (a_x = b_x) \land
     * (a_y = b_y) \land
     * (a_z = b_z)
     * \f]
     *
     * @param a The first vector.
     * @param b The second vector.
     * @return True if all corresponding components are equal.
     *
     * @warning Performs exact floating-point comparisons
     * without a tolerance.
     */
    constexpr bool operator==(const Vector3& a, const Vector3& b) noexcept {
        return 
            (a.x == b.x) &&
            (a.y == b.y) &&
            (a.z == b.z);
    }
}