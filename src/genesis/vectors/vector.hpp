#pragma once

#include <genesis/vectors/detail/vector_storage.hpp>
#include <genesis/utilities/approx_equal.hpp>
#include <genesis/concepts/numeric.hpp>

#include <type_traits>
#include <stdexcept>
#include <cstdlib>
#include <cstddef>
#include <cassert>
#include <limits>
#include <cmath>

/**
 * @file vector.hpp
 * @brief Defines generic fixed-size vectors and their mathematical operations.
 *
 * @since 0.4.0
 */

namespace genesis::math {
    /**
     * @brief Represents a fixed-size vector with numeric components.
     *
     * Provides arithmetic, geometric operations, component access,
     * and comparison for two-, three-, and four-dimensional vectors.
     *
     * Named components are provided through dimension-specific storage:
     *
     * - Two dimensions: x, y.
     * - Three dimensions: x, y, z.
     * - Four dimensions: x, y, z, w.
     *
     * @tparam N Number of vector components.
     * @tparam T Numeric component type. Defaults to float.
     *
     * @note Only dimensions 2, 3, and 4 are supported.
     * @note Components are initialized to zero by default.
     * @note Binary vector arithmetic is performed component-wise.
     * @note Integral geometry operations promote components to double.
     * @note Floating-point geometry operations preserve the component type.
     * @note Most arithmetic operations support constant evaluation in C++20.
     *
     * @warning Integral arithmetic is not generally checked for overflow.
     * @warning Numeric conversions may lose precision or exceed the
     *          representable range of the destination type.
     * @warning Floating-point operations are subject to rounding,
     *          overflow, and underflow.
     *
     * @since 0.4.0
     */
    template<std::size_t N, Numeric T = float>
    requires (N >= 2 && N <= 4)
    struct Vector : public detail::VectorStorage<N, T> {
        public:
            /**
             * @brief Numeric type used to store vector components.
             *
             * @since 0.4.0
             */
            using value_type = T;

            /**
             * @brief Floating-point type used by geometric operations.
             *
             * Preserves the component type for floating-point vectors
             * and promotes integral component types to double.
             *
             * @note Conversion of large integral values may lose precision.
             *
             * @since 0.4.0
             */
            using real_type = std::conditional_t<std::is_floating_point_v<T>, T, double>;

            /**
             * @brief Constructs a vector with all components initialized to zero.
             *
             * @since 0.4.0
             */
            constexpr Vector() noexcept = default;

            /**
             * @brief Constructs a vector from individual component values.
             *
             * Initializes components in coordinate order.
             *
             * @tparam Args Numeric argument types.
             * @param args Values used to initialize the vector components.
             *
             * @note The number of arguments must match the vector dimension.
             * @note Each argument is explicitly converted to value_type.
             * @note Floating-point arguments are not accepted for integral vectors.
             *
             * @warning Numeric conversions may lose precision.
             *
             * @since 0.4.0
             */
            template<typename... Args>
            requires (
                sizeof...(Args) == N
                && (Numeric<Args> && ...)
                && (!(std::is_integral_v<T> && std::is_floating_point_v<Args>) && ...)
            )
            constexpr Vector(Args... args) noexcept : detail::VectorStorage<N, T>{static_cast<T>(args)...} {}

            /**
             * @brief Provides indexed access to a vector component.
             *
             * @param index Zero-based component index.
             * @return Mutable reference to the selected component.
             *
             * @pre index must be less than N.
             *
             * @warning Invalid indices terminate the program in both
             *          Debug and Release configurations.
             *
             * @see at()
             *
             * @since 0.4.0
             */
            constexpr T& operator[](std::size_t index) noexcept {
                assert(index < N);

                switch (index) {
                    case 0: return this->x;
                    case 1: return this->y;
                    case 2:
                        if constexpr (N >= 3) {
                            return this->z;
                        }

                        break;
                    case 3:
                        if constexpr (N >= 4) {
                            return this->w;
                        }

                        break;
                }

                std::abort();
            }

            /**
             * @brief Provides read-only indexed access to a vector component.
             *
             * @param index Zero-based component index.
             * @return Constant reference to the selected component.
             *
             * @pre index must be less than N.
             *
             * @warning Invalid indices terminate the program in both
             *          Debug and Release configurations.
             *
             * @see at()
             *
             * @since 0.4.0
             */
            constexpr const T& operator[](std::size_t index) const noexcept {
                assert(index < N);

                switch (index) {
                    case 0: return this->x;
                    case 1: return this->y;
                    case 2:
                        if constexpr (N >= 3) {
                            return this->z;
                        }

                        break;
                    case 3:
                        if constexpr (N >= 4) {
                            return this->w;
                        }

                        break;
                }

                std::abort();
            }

            /**
             * @brief Adds another vector component-wise to this vector.
             *
             * @param other Vector to add.
             * @return Reference to this vector after addition.
             *
             * @since 0.4.0
             */            
            constexpr Vector& operator+=(const Vector& other) noexcept {
                for (std::size_t i = 0; i < N; i++) {
                    (*this)[i] += other[i];
                }

                return *this;
            }

            /**
             * @brief Subtracts another vector component-wise from this vector.
             *
             * @param other Vector to subtract.
             * @return Reference to this vector after subtraction.
             *
             * @since 0.4.0
             */            
            constexpr Vector& operator-=(const Vector& other) noexcept {
                for (std::size_t i = 0; i < N; i++) {
                    (*this)[i] -= other[i];
                }

                return *this;
            }

            /**
             * @brief Multiplies this vector component-wise by another vector.
             *
             * @param other Vector to multiply by.
             * @return Reference to this vector after multiplication.
             *
             * @note This operation is not a dot or cross product.
             *
             * @since 0.4.0
             */
            constexpr Vector& operator*=(const Vector& other) noexcept {
                for (std::size_t i = 0; i < N; i++) {
                    (*this)[i] *= other[i];
                }

                return *this;
            }

            /**
             * @brief Multiplies every component of this vector by a scalar.
             *
             * @tparam S Numeric type of the scalar.
             * @param scalar Scalar multiplier.
             * @return Reference to this vector after multiplication.
             *
             * @note The scalar is converted to the vector component type before arithmetic.
             * @note Floating-point scalars are not accepted for integral vectors.
             *
             * @since 0.4.0
             */
            template<Numeric S>
            requires (!(std::is_integral_v<T> && std::is_floating_point_v<S>))
            constexpr Vector& operator*=(const S scalar) noexcept {
                const T value = static_cast<T>(scalar);
                for (std::size_t i = 0; i < N; i++) {
                    (*this)[i] *= value;
                }

                return *this;
            }

            /**
             * @brief Divides this vector component-wise by another vector.
             *
             * @param other Vector containing the divisors.
             * @return Reference to this vector after division.
             *
             * @note Integral division truncates toward zero.
             * @note Floating-point division follows the underlying arithmetic
             *       behavior of the component type.
             *
             * @warning Integral division by zero terminates the program.
             * @warning Dividing the minimum signed integral value by -1
             *          terminates the program.
             *
             * @since 0.4.0
             */
            constexpr Vector& operator/=(const Vector& other) noexcept {
                for (std::size_t i = 0; i < N; i++) {
                    validate_division((*this)[i], other[i]);

                    (*this)[i] /= other[i];
                }

                return *this;
            }

            /**
             * @brief Divides every component of this vector by a scalar.
             *
             * @tparam S Numeric type of the scalar.
             * @param scalar Scalar divisor.
             * @return Reference to this vector after division.
             *
             * @note Integral division truncates toward zero.
             * @note Floating-point division follows the underlying arithmetic
             *       behavior of the component type.
             * @note The scalar is converted to the vector component type before arithmetic.
             * @note Floating-point scalars are not accepted for integral vectors.
             *
             * @warning Integral division by zero terminates the program.
             * @warning Dividing the minimum signed integral value by -1
             *          terminates the program.
             *
             * @since 0.4.0
             */
            template<Numeric S>
            requires (!(std::is_integral_v<T> && std::is_floating_point_v<S>))
            constexpr Vector& operator/=(const S scalar) noexcept {
                const T value = static_cast<T>(scalar);
                for (std::size_t i = 0; i < N; i++) {
                    validate_division((*this)[i], value);
                    (*this)[i] /= value;
                }

                return *this;
            }

            /**
             * @brief Returns the component-wise sum of two vectors.
             *
             * @param other Vector to add.
             * @return A new vector containing the sum.
             *
             * @note Neither operand is modified.
             *
             * @since 0.4.0
             */
            constexpr Vector operator+(const Vector& other) const noexcept {
                Vector result = *this;
                result += other;
                return result;
            }

            /**
             * @brief Returns the component-wise difference of two vectors.
             *
             * @param other Vector to subtract.
             * @return A new vector containing the difference.
             *
             * @note Neither operand is modified.
             *
             * @since 0.4.0
             */
            constexpr Vector operator-(const Vector& other) const noexcept {
                Vector result = *this;
                result -= other;
                return result;
            }

            /**
             * @brief Returns the component-wise product of two vectors.
             *
             * @param other Vector to multiply by.
             * @return A new vector containing the component-wise product.
             *
             * @note Neither operand is modified.
             * @note This operation is not a dot or cross product.
             *
             * @see dot()
             * @see cross()
             *
             * @since 0.4.0
             */
            constexpr Vector operator*(const Vector& other) const noexcept {
                Vector result = *this;
                result *= other;
                return result;
            }

            /**
             * @brief Returns this vector multiplied by a scalar.
             *
             * @tparam S Numeric type of the scalar.
             * @param scalar Scalar multiplier.
             * @return A new vector containing the scaled components.
             *
             * @note This vector is not modified.
             * @note The scalar is converted to the vector component type before arithmetic.
             * @note Floating-point scalars are not accepted for integral vectors.
             *
             * @since 0.4.0
             */
            template<Numeric S>
            requires (!(std::is_integral_v<T> && std::is_floating_point_v<S>))
            constexpr Vector operator*(const S scalar) const noexcept {
                Vector result = *this;
                result *= scalar;
                return result;
            }

            /**
             * @brief Returns the component-wise quotient of two vectors.
             *
             * @param other Vector containing the divisors.
             * @return A new vector containing the component-wise quotient.
             *
             * @note Neither operand is modified.
             * @note Integral division truncates toward zero.
             *
             * @warning Invalid integral division terminates the program.
             *
             * @see operator/=
             *
             * @since 0.4.0
             */
            constexpr Vector operator/(const Vector& other) const noexcept {
                Vector result = *this;
                result /= other;
                return result;
            }

            /**
             * @brief Returns this vector divided by a scalar.
             *
             * @tparam S Numeric type of the scalar.
             * @param scalar Scalar divisor.
             * @return A new vector containing the divided components.
             *
             * @note This vector is not modified.
             * @note Integral division truncates toward zero.
             * @note The scalar is converted to the vector component type before arithmetic.
             * @note Floating-point scalars are not accepted for integral vectors.
             *
             * @warning Invalid integral division terminates the program.
             *
             * @see operator/=
             *
             * @since 0.4.0
             */
            template<Numeric S>
            requires (!(std::is_integral_v<T> && std::is_floating_point_v<S>))
            constexpr Vector operator/(const S scalar) const noexcept {
                Vector result = *this;
                result /= scalar;
                return result;
            }

            /**
             * @brief Returns the additive inverse of this vector.
             *
             * The resulting components are computed as:
             *
             * \f[
             * r_i = -v_i
             * \f]
             *
             * @return A new vector with all components negated.
             *
             * @note Available only for signed component types.
             * @note This vector is not modified.
             *
             * @warning Negating the minimum signed integral value
             *          may produce an unrepresentable result.
             *
             * @since 0.4.0
             */
            constexpr Vector operator-() const noexcept requires (std::is_signed_v<T>) {
                Vector result = (*this);
                for (std::size_t i = 0; i < N; i++) {
                    result[i] = -result[i];
                }

                return result;
            }

            /**
             * @brief Checks whether two vectors are exactly equal.
             *
             * @param other Vector to compare with.
             * @return True if all corresponding components are equal,
             *         false otherwise.
             *
             * @note Floating-point components are compared exactly.
             * @note The inequality operator is provided through
             *       C++20 comparison rewriting.
             *
             * @see approx_equal()
             *
             * @since 0.4.0
             */
            constexpr bool operator==(const Vector& other) const noexcept {
                for (std::size_t i = 0; i < N; i++) {
                    if ((*this)[i] != other[i]) {
                        return false;
                    }
                }

                return true;
            }

            /**
             * @brief Checks whether two vectors are approximately equal.
             *
             * Compares corresponding components using combined absolute
             * and relative floating-point tolerances.
             *
             * @param other Vector to compare with.
             * @param abs_tol Absolute tolerance.
             * @param rel_tol Relative tolerance.
             * @return True if all corresponding components are approximately
             *         equal, false otherwise.
             *
             * @note Available only for floating-point component types.
             * @note Both tolerances default to eight times the machine epsilon.
             * @note Negative and non-finite tolerances are rejected.
             * @note NaN components are never considered equal.
             * @note Infinite components are equal only when their signs match.
             *
             * @warning Default tolerances may not be suitable for every application.
             *
             * @see genesis::math::approx_equal
             * @see operator==
             *
             * @since 0.4.0
             */
            constexpr bool approx_equal(
                const Vector& other, 
                T abs_tol = T{8} * std::numeric_limits<T>::epsilon(), 
                T rel_tol = T{8} * std::numeric_limits<T>::epsilon()
            ) const noexcept requires (std::is_floating_point_v<T>) {
                for (std::size_t i = 0; i < N; i++) {
                    if (!genesis::math::approx_equal((*this)[i], other[i], abs_tol, rel_tol)) { 
                        return false;
                    }
                }

                return true;
            }

            /**
             * @brief Provides checked access to a vector component.
             *
             * @param index Zero-based component index.
             * @return Mutable reference to the selected component.
             *
             * @throws std::out_of_range If index is greater than or equal to N.
             *
             * @see operator[]
             *
             * @since 0.4.0
             */
            constexpr T& at(std::size_t index) {
                if (index >= N) {
                    throw std::out_of_range("Vector index out of range");
                }

                return (*this)[index];
            }

            /**
             * @brief Provides checked read-only access to a vector component.
             *
             * @param index Zero-based component index.
             * @return Constant reference to the selected component.
             *
             * @throws std::out_of_range If index is greater than or equal to N.
             *
             * @see operator[]
             *
             * @since 0.4.0
             */
            constexpr const T& at(std::size_t index) const {
                if (index >= N) {
                    throw std::out_of_range("Vector index out of range");
                }

                return (*this)[index];
            }

            /**
             * @brief Returns the squared Euclidean magnitude of this vector.
             *
             * The squared magnitude is computed as:
             *
             * \f[
             * \|\mathbf{v}\|^2 = \sum_{i=0}^{N-1} v_i^2
             * \f]
             *
             * @return The squared magnitude as real_type.
             *
             * @note Integral components are converted to double before arithmetic.
             * @note Does not require a square root operation.
             *
             * @see magnitude()
             * @see dot()
             *
             * @since 0.4.0
             */
            constexpr real_type magnitude_squared() const noexcept {
                return dot(*this);
            }

            /**
             * @brief Returns the Euclidean magnitude of this vector.
             *
             * The magnitude is computed as:
             *
             * \f[
             * \|\mathbf{v}\| = \sqrt{\sum_{i=0}^{N-1} v_i^2}
             * \f]
             *
             * @return The magnitude as real_type.
             *
             * @note Does not support portable constant evaluation in C++20.
             *
             * @warning Extreme component values may cause overflow or underflow
             *          during the squared magnitude calculation.
             *
             * @see magnitude_squared()
             *
             * @since 0.4.0
             */
            real_type magnitude() const noexcept {
                return std::sqrt(magnitude_squared());
            }

            /**
             * @brief Returns the squared Euclidean distance between two vectors.
             *
             * The squared distance is computed as:
             *
             * \f[
             * d^2(\mathbf{a}, \mathbf{b}) =
             * \sum_{i=0}^{N-1}(a_i-b_i)^2
             * \f]
             *
             * @param other Vector representing the second point.
             * @return The squared distance as real_type.
             *
             * @note Components are converted to real_type before subtraction.
             * @note This avoids integral overflow and unsigned wraparound
             *       during component subtraction.
             * @note Does not require a square root operation.
             *
             * @warning Conversion of large integral components may lose precision.
             *
             * @see distance()
             *
             * @since 0.4.0
             */
            constexpr real_type distance_squared(const Vector& other) const noexcept {
                real_type acc{};
                for (std::size_t i = 0; i < N; i++) {
                    const real_type converted = static_cast<real_type>((*this)[i]);
                    const real_type converted_other = static_cast<real_type>(other[i]);
                    const real_type diff = converted_other - converted;
                    acc += diff * diff;
                }

                return acc;
            }

            /**
             * @brief Returns the Euclidean distance between two vectors.
             *
             * The distance is computed as:
             *
             * \f[
             * d(\mathbf{a}, \mathbf{b}) =
             * \sqrt{\sum_{i=0}^{N-1}(a_i-b_i)^2}
             * \f]
             *
             * @param other Vector representing the second point.
             * @return The distance as real_type.
             *
             * @note Does not support portable constant evaluation in C++20.
             *
             * @warning Extreme component values may cause overflow or underflow
             *          during the squared distance calculation.
             *
             * @see distance_squared()
             *
             * @since 0.4.0
             */
            real_type distance(const Vector& other) const noexcept {
                return std::sqrt(distance_squared(other));
            }

            /**
             * @brief Returns the dot product of two vectors.
             *
             * The dot product is computed as:
             *
             * \f[
             * \mathbf{a}\cdot\mathbf{b} =
             * \sum_{i=0}^{N-1} a_i b_i
             * \f]
             *
             * @param other Vector to calculate the dot product with.
             * @return The dot product as real_type.
             *
             * @note Integral components are converted to double before arithmetic.
             * @note The result is a scalar rather than a vector.
             *
             * @see magnitude_squared()
             * @see cross()
             *
             * @since 0.4.0
             */
            constexpr real_type dot(const Vector& other) const noexcept {
                real_type acc{};
                for (std::size_t i = 0; i < N; i++) {
                    const real_type converted = static_cast<real_type>((*this)[i]);
                    const real_type converted_other = static_cast<real_type>(other[i]);
                    acc += converted * converted_other;
                }

                return acc;
            }

            /**
             * @brief Returns the cross product of two three-dimensional vectors.
             *
             * The cross product is computed as:
             *
             * \f[
             * \mathbf{a}\times\mathbf{b} =
             * \begin{pmatrix}
             * a_y b_z - a_z b_y \\
             * a_z b_x - a_x b_z \\
             * a_x b_y - a_y b_x
             * \end{pmatrix}
             * \f]
             *
             * @param other Vector to calculate the cross product with.
             * @return A three-dimensional vector with real_type components.
             *
             * @note Available only for three-dimensional vectors.
             * @note The resulting vector is mathematically perpendicular
             *       to both input vectors.
             * @note Integral components are converted to double before arithmetic.
             * @note Unsigned input vectors may produce negative result components.
             * @note The cross product is not commutative.
             *
             * @see dot()
             *
             * @since 0.4.0
             */
            constexpr Vector<3, real_type> cross(const Vector& other) const noexcept requires (N == 3) {
                const real_type ax = static_cast<real_type>(this->x);
                const real_type bx = static_cast<real_type>(other.x);

                const real_type ay = static_cast<real_type>(this->y);
                const real_type by = static_cast<real_type>(other.y);

                const real_type az = static_cast<real_type>(this->z);
                const real_type bz = static_cast<real_type>(other.z);

                return Vector<3, real_type>{
                    (ay * bz) - (az * by),
                    (az * bx) - (ax * bz),
                    (ax * by) - (ay * bx)
                };
            }

            /**
             * @brief Returns a normalized copy of this vector.
             *
             * The normalized vector is computed as:
             *
             * \f[
             * \hat{\mathbf{v}} =
             * \frac{\mathbf{v}}{\|\mathbf{v}\|}
             * \f]
             *
             * @return A vector with real_type components.
             *
             * @note If the computed magnitude is zero, the original
             *       components are returned after conversion to real_type.
             * @note Integral vectors produce a vector with double components.
             * @note This vector is not modified.
             * @note Does not support portable constant evaluation in C++20.
             *
             * @warning Overflow or underflow during magnitude calculation
             *          may affect the normalization result.
             *
             * @see normalize()
             * @see magnitude()
             *
             * @since 0.4.0
             */
            Vector<N, real_type> normalized() const noexcept {
                const real_type mag = magnitude();

                Vector<N, real_type> result{};
                for (std::size_t i = 0; i < N; i++) {
                    const real_type converted = static_cast<real_type>((*this)[i]);

                    result[i] = mag == 0 ? converted : (converted / mag);
                }

                return result;
            }

            /**
             * @brief Normalizes this vector in place.
             *
             * Replaces the current components with their normalized values.
             *
             * @return Reference to this vector after normalization.
             *
             * @note Available only for floating-point component types.
             * @note If the computed magnitude is zero, the vector remains unchanged.
             * @note Does not support portable constant evaluation in C++20.
             *
             * @warning Overflow or underflow during magnitude calculation
             *          may affect the normalization result.
             *
             * @see normalized()
             *
             * @since 0.4.0
             */
            Vector& normalize() noexcept requires(std::is_floating_point_v<T>) {
                *this = normalized();
                return *this;
            }

            /**
             * @brief Returns the number of vector components.
             *
             * @return The compile-time vector dimension N.
             *
             * @since 0.4.0
             */
            static constexpr std::size_t size() noexcept {
                return N;
            }
        private:
            /**
             * @brief Validates operands before integral division.
             *
             * @param dividend Value to be divided.
             * @param divisor Value by which to divide.
             *
             * @note Floating-point operands are not checked.
             *
             * @warning Terminates the program if an integral divisor is zero.
             * @warning Terminates the program if the minimum signed integral
             *          value is divided by -1.
             *
             * @internal
             *
             * @since 0.4.0
             */        
            static constexpr void validate_division(T dividend, T divisor) noexcept {
                if constexpr (std::is_integral_v<T>) {
                    if (divisor == T{}) {
                        std::abort();
                    }

                    if constexpr (std::is_signed_v<T>) {
                        if (dividend == std::numeric_limits<T>::min() && divisor == T{-1}) {
                            std::abort();
                        }
                    }
                }
            }
    };

    /**
     * @brief Returns the product of a scalar and a vector.
     *
     * @tparam N Number of vector components.
     * @tparam T Numeric component type.
     * @tparam S Numeric type of the scalar.
     *
     * @param scalar Scalar multiplier.
     * @param other Vector to multiply.
     * @return A new vector containing the scaled components.
     *
     * @note The component type is deduced from the vector operand.
     * @note The scalar is implicitly converted to the component type.
     * @note Neither operand is modified.
     * @note The scalar is converted to the vector component type before multiplication.
     * @note Floating-point scalars are not accepted for integral vectors.
     *
     * @warning Numeric conversions may lose precision or exceed
     *          the representable range of the destination type.
     *
     * @since 0.4.0
     */
    template<std::size_t N, Numeric T, Numeric S>
    requires (
        N >= 2 && N <= 4
        && !(std::is_integral_v<T> && std::is_floating_point_v<S>)
    )
    constexpr Vector<N, T> operator*(const S scalar, const Vector<N, T>& other) noexcept {
        return other * scalar;
    }
}