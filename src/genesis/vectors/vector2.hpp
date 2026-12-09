#pragma once

#include <genesis/utilities/approx_equal.hpp>

#include <stdexcept>
#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <limits>
#include <cmath>

/**
 * @file vector2.hpp
 * @brief Defines the two-dimensional vector type.
 */

namespace genesis::math {
    /**
     * @brief Represents a two-dimensional vector.
     * 
     * Contains two floating-point components, initialized to zero by default.
     * @since 0.1.0
     */
    struct Vector2 {
        /**
         * @brief Numeric component type of the vector.
         *
         * @since 0.3.0
         */
        using value_type = float;

        float x = 0.0f; ///< The X component of the vector.
        float y = 0.0f; ///< The Y component of the vector.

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
         * \f$-\vec{v} = (-x, -y)\f$
         */
        constexpr Vector2 operator-() const noexcept {
            return {-this->x, -this->y};
        }
        
        /**
         * @brief Adds another vector to this vector in-place.
         *
         * @param other The vector to add.
         * @return A reference to this vector.
         */
        constexpr Vector2& operator+=(const Vector2& other) noexcept {
            this->x += other.x;
            this->y += other.y;
            return *this;
        }

        /**
         * @brief Subtracts another vector from this vector in-place.
         *
         * @param other The vector to subtract.
         * @return A reference to this vector.
         */
        constexpr Vector2& operator-=(const Vector2& other) noexcept {
            this->x -= other.x;
            this->y -= other.y;
            return *this;
        }

        /**
         * @brief Multiplies each component of this vector by a scalar in-place.
         *
         * @param scalar The multiplication factor.
         * @return A reference to this vector.
         */
        constexpr Vector2& operator*=(float scalar) noexcept {
            this->x *= scalar;
            this->y *= scalar;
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
        constexpr Vector2& operator*=(const Vector2& other) noexcept {
            this->x *= other.x;
            this->y *= other.y;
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
        constexpr Vector2& operator/=(float scalar) noexcept {
            this->x /= scalar;
            this->y /= scalar;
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
        constexpr Vector2& operator/=(const Vector2& other) noexcept {
            this->x /= other.x;
            this->y /= other.y;
            return *this;
        }

        /**
         * @brief Adds two vectors component-wise.
         *
         * @param a The first vector.
         * @param b The second vector.
         * @return A new vector representing the sum.
         */
        friend constexpr Vector2 operator+(Vector2 a, const Vector2& b) noexcept {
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
        friend constexpr Vector2 operator-(Vector2 a, const Vector2& b) noexcept {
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
        friend constexpr Vector2 operator*(Vector2 a, const Vector2& b) noexcept {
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
        friend constexpr Vector2 operator*(Vector2 a, float scalar) noexcept {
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
        friend constexpr Vector2 operator*(float scalar, Vector2 a) noexcept {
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
        friend constexpr Vector2 operator/(Vector2 a, const Vector2& b) noexcept {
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
        friend constexpr Vector2 operator/(Vector2 a, float scalar) noexcept {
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
                throw std::out_of_range("Vector2 index out of range");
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
                throw std::out_of_range("Vector2 index out of range");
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
            return 2;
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
            const Vector2& other,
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
         * \|\vec{v}\|^2 = x^2 + y^2
         * \f]
         *
         * @return The squared magnitude of this vector.
         *
         * @note Avoids the square root operation and is useful
         *       when comparing vector magnitudes.
         *
         * @see magnitude()
         */
        constexpr float magnitude_squared() const noexcept {
            return (x * x) + (y * y);
        }

        /**
         * @brief Computes the Euclidean magnitude of this vector.
         *
         * \f[
         * \|\vec{v}\| = \sqrt{x^2 + y^2}
         * \f]
         *
         * @return The magnitude of this vector.
         *
         * @see magnitude_squared()
         */
        float magnitude() const noexcept {
            return std::sqrt(magnitude_squared());
        }

        /**
         * @brief Computes the squared Euclidean distance between two vectors.
         *
         * \f[
         * d^2(\vec{a}, \vec{b}) =
         * (b_x - a_x)^2 + (b_y - a_y)^2
         * \f]
         *
         * @param other The target vector.
         * @return The squared distance between the two vectors.
         *
         * @note Avoids the square root operation and is useful
         *       when comparing distances.
         *
         * @see distance()
         */
        constexpr float distance_squared(const Vector2& other) const noexcept {
            Vector2 sub = other - *this;
            return sub.magnitude_squared();
        }

        /**
         * @brief Computes the Euclidean distance between two vectors.
         *
         * \f[
         * d(\vec{a}, \vec{b}) =
         * \sqrt{(b_x - a_x)^2 + (b_y - a_y)^2}
         * \f]
         *
         * @param other The target vector.
         * @return The distance between the two vectors.
         *
         * @see distance_squared()
         */
        float distance(const Vector2& other) const noexcept {
            return std::sqrt(distance_squared(other));
        }

        /**
         * @brief Computes the dot product of two vectors.
         *
         * \f[
         * \vec{a} \cdot \vec{b} = a_x b_x + a_y b_y
         * \f]
         *
         * Geometrically, the dot product can also be expressed as:
         *
         * \f[
         * \vec{a} \cdot \vec{b} =
         * \|\vec{a}\|\|\vec{b}\|\cos\theta
         * \f]
         *
         * @param other The second vector.
         * @return The scalar result of the dot product.
         *
         * @note This operation is commutative.
         */
        constexpr float dot(const Vector2& other) const noexcept {
            return (this->x * other.x) + (this->y * other.y);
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
        Vector2 normalized() const noexcept {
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
        Vector2& normalize() noexcept {
            *this = normalized();
            return *this;
        }
    };

    /**
     * @brief Checks whether two vectors are exactly equal.
     *
     * Two vectors are equal if all corresponding components are equal.
     *
     * \f[
     * \vec{a} = \vec{b}
     * \iff (a_x = b_x) \land (a_y = b_y)
     * \f]
     *
     * @param a The first vector.
     * @param b The second vector.
     * @return True if all corresponding components are equal,
     *         false otherwise.
     *
     * @warning Uses exact floating-point comparison without
     *          any tolerance.
     */
    constexpr bool operator==(const Vector2& a, const Vector2& b) noexcept {
        return 
            (a.x == b.x) &&
            (a.y == b.y);
    }
}