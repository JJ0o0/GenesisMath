#pragma once

#include <genesis/utilities/approx_equal.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/concepts/numeric.hpp>
#include <genesis/matrices/matrix.hpp>
#include <genesis/vectors/vector.hpp>

#include <type_traits>
#include <stdexcept>
#include <algorithm>
#include <concepts>
#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <limits>
#include <cmath>

/**
 * @file quaternion.hpp
 * @brief Provides a generic quaternion type and quaternion algebra operations.
 *
 * @since 0.4.0
 */

namespace genesis::math {
    /**
     * @brief Represents a quaternion with four floating-point components.
     *
     * A quaternion is represented as q = w + xi + yj + zk, where w is
     * the real component and x, y, and z are the imaginary components.
     *
     * Supports quaternion algebra, three-dimensional rotations, matrix
     * conversions, normalization, and interpolation.
     *
     * @tparam T Floating-point component type. Defaults to float.
     *
     * @note Components are ordered as (w, x, y, z).
     * @note Default construction produces the multiplicative identity.
     * @note Quaternions are not automatically normalized.
     * @note Rotation operations follow the right-hand rule.
     * @note Const-qualified and volatile-qualified component types are not supported.
     * @warning Floating-point operations are subject to rounding,
     * overflow, and underflow.
     *
     * @since 0.4.0
     */
    template<std::floating_point T = float>
    requires(Numeric<T>)
    struct Quaternion {
        using value_type = T; ///< Floating-point component type. @since 0.4.0

        T w {1}; ///< Real component of the quaternion. @since 0.4.0
        T x {};  ///< Coefficient of the imaginary unit i. @since 0.4.0
        T y {};  ///< Coefficient of the imaginary unit j. @since 0.4.0
        T z {};  ///< Coefficient of the imaginary unit k. @since 0.4.0

        /**
         * @brief Constructs the identity quaternion (1, 0, 0, 0).
         *
         * @note The identity quaternion represents a rotation of zero radians.
         *
         * @since 0.4.0
         */
        constexpr Quaternion() noexcept = default;

        /**
         * @brief Constructs a quaternion from four components.
         *
         * @param w Real component.
         * @param x Coefficient of the imaginary unit i.
         * @param y Coefficient of the imaginary unit j.
         * @param z Coefficient of the imaginary unit k.
         *
         * @note The supplied components are stored without normalization.
         *
         * @since 0.4.0
         */
        constexpr Quaternion(T w, T x, T y, T z) noexcept 
            : w(w), x(x), y(y), z(z) {}
        
        /**
         * @brief Adds another quaternion component-wise to this quaternion.
         *
         * @param other Quaternion to add.
         * @return Reference to this quaternion.
         *
         * @since 0.4.0
         */
        constexpr Quaternion& operator+=(const Quaternion& other) noexcept {
            this->w += other.w;
            this->x += other.x;
            this->y += other.y;
            this->z += other.z;
            return *this;
        }

        /**
         * @brief Subtracts another quaternion component-wise from this quaternion.
         *
         * @param other Quaternion to subtract.
         * @return Reference to this quaternion.
         *
         * @since 0.4.0
         */
        constexpr Quaternion& operator-=(const Quaternion& other) noexcept {
            this->w -= other.w;
            this->x -= other.x;
            this->y -= other.y;
            this->z -= other.z;
            return *this;
        }

        /**
         * @brief Computes the Hamilton product with another quaternion in place.
         *
         * Given two quaternions represented as (w1, u) and (w2, v),
         * their Hamilton product is defined as:
         *
         * @f[
         * (w_1w_2-\mathbf{u}\cdot\mathbf{v},
         * w_1\mathbf{v}+w_2\mathbf{u}+\mathbf{u}\times\mathbf{v})
         * @f]
         *
         * @param other Right-hand quaternion operand.
         * @return Reference to this quaternion.
         *
         * @note Quaternion multiplication is generally non-commutative.
         * @note Self-multiplication is supported.
         * @note For rotation quaternions, the right-hand rotation is applied first.
         *
         * @since 0.4.0
         */
        constexpr Quaternion& operator*=(const Quaternion& other) noexcept {
            const Vector<3, T> u { (*this).x, (*this).y, (*this).z};
            const Vector<3, T> v { other.x, other.y, other.z};

            const T result_w = ((*this).w * other.w) - u.dot(v);
            const Vector<3, T> result_v = ((*this).w * v) + (other.w * u) + u.cross(v);

            (*this).w = result_w;
            (*this).x = result_v.x;
            (*this).y = result_v.y;
            (*this).z = result_v.z;
            return *this;
        }
        
        /**
         * @brief Multiplies every quaternion component by a scalar in place.
         *
         * @param scalar Scalar multiplication factor.
         * @return Reference to this quaternion.
         *
         * @since 0.4.0
         */
        constexpr Quaternion& operator*=(const T scalar) noexcept {
            this->w *= scalar;
            this->x *= scalar;
            this->y *= scalar;
            this->z *= scalar;
            return *this;
        }

        /**
         * @brief Divides every quaternion component by a scalar in place.
         *
         * @param scalar Scalar divisor.
         * @return Reference to this quaternion.
         *
         * @note Division uses the underlying floating-point arithmetic.
         * @warning Division by zero is not checked.
         *
         * @since 0.4.0
         */
        constexpr Quaternion& operator/=(const T scalar) noexcept {
            this->w /= scalar;
            this->x /= scalar;
            this->y /= scalar;
            this->z /= scalar;
            return *this;
        }

        /**
         * @brief Computes the component-wise sum of two quaternions.
         *
         * @param other Quaternion to add.
         * @return Quaternion containing the sum of the corresponding components.
         *
         * @since 0.4.0
         */
        constexpr Quaternion operator+(const Quaternion& other) const noexcept {
            Quaternion result = *this;
            result += other;
            return result;
        }

        /**
         * @brief Computes the component-wise difference between two quaternions.
         *
         * @param other Quaternion to subtract.
         * @return Quaternion containing the difference of the corresponding components.
         *
         * @since 0.4.0
         */
        constexpr Quaternion operator-(const Quaternion& other) const noexcept {
            Quaternion result = *this;
            result -= other;
            return result;
        }

        /**
         * @brief Computes the Hamilton product of two quaternions.
         *
         * @param other Right-hand quaternion operand.
         * @return Quaternion representing the Hamilton product.
         *
         * @note Quaternion multiplication is generally non-commutative.
         * @note When composing rotations, the right-hand operand is applied first.
         *
         * @since 0.4.0
         */
        constexpr Quaternion operator*(const Quaternion& other) const noexcept {
            Quaternion result = *this;
            result *= other;
            return result;
        }

        /**
         * @brief Multiplies every quaternion component by a scalar.
         *
         * @param scalar Scalar multiplication factor.
         * @return Scaled quaternion.
         *
         * @since 0.4.0
         */
        constexpr Quaternion operator*(const T scalar) const noexcept {
            Quaternion result = *this;
            result *= scalar;
            return result;
        }

        /**
         * @brief Divides every quaternion component by a scalar.
         *
         * @param scalar Scalar divisor.
         * @return Quaternion containing the divided components.
         *
         * @note Division uses the underlying floating-point arithmetic.
         * @warning Division by zero is not checked.
         *
         * @since 0.4.0
         */
        constexpr Quaternion operator/(const T scalar) const noexcept {
            Quaternion result = *this;
            result /= scalar;
            return result;
        }

        /**
         * @brief Negates all four quaternion components.
         *
         * @return Quaternion with the sign of every component reversed.
         *
         * @note Unlike conjugation, negation also reverses the real component.
         * @note A non-zero quaternion and its negation represent the same
         * three-dimensional rotation.
         *
         * @since 0.4.0
         */
        constexpr Quaternion operator-() const noexcept {
            return {
                -(*this).w,
                -(*this).x,
                -(*this).y,
                -(*this).z
            };
        }

        /**
         * @brief Checks whether two quaternions are exactly equal.
         *
         * @param other Quaternion to compare against.
         * @return True if all corresponding components are exactly equal;
         * otherwise, false.
         *
         * @note This operation compares algebraic equality rather than
         * rotational equivalence.
         * @note The inequality operator is provided through C++20 comparison rewriting.
         * @see approx_equal()
         *
         * @since 0.4.0
         */
        constexpr bool operator==(const Quaternion& other) const noexcept {
            return (
                (*this).w == other.w
                && (*this).x == other.x
                && (*this).y == other.y
                && (*this).z == other.z
            );
        }

        /**
         * @brief Checks whether two quaternions are approximately equal.
         *
         * Compares corresponding components using absolute and relative
         * floating-point tolerances.
         *
         * @param other Quaternion to compare against.
         * @param abs_tol Absolute tolerance. Defaults to eight times the
         * machine epsilon of the component type.
         * @param rel_tol Relative tolerance. Defaults to eight times the
         * machine epsilon of the component type.
         *
         * @return True if all corresponding components are approximately equal;
         * otherwise, false.
         *
         * @note Negative or non-finite tolerances are rejected.
         * @note NaN components are never considered equal.
         * @note Infinite components are equal only when their signs match.
         * @note This operation compares components rather than rotational
         * equivalence.
         * @see genesis::math::approx_equal
         * @see operator==()
         *
         * @since 0.4.0
         */
        constexpr bool approx_equal(
            const Quaternion& other, 
            T abs_tol = T{8} * std::numeric_limits<T>::epsilon(),
            T rel_tol = T{8} * std::numeric_limits<T>::epsilon()
        ) const noexcept {
            return (
                genesis::math::approx_equal((*this).w, other.w, abs_tol, rel_tol)
                && genesis::math::approx_equal((*this).x, other.x, abs_tol, rel_tol)
                && genesis::math::approx_equal((*this).y, other.y, abs_tol, rel_tol)
                && genesis::math::approx_equal((*this).z, other.z, abs_tol, rel_tol)
            );
        }

        /**
         * @brief Provides indexed access to a quaternion component.
         *
         * @param index Zero-based component index in (w, x, y, z) order.
         * @return Mutable reference to the selected component.
         *
         * @pre index must be less than size().
         * @warning Invalid indices terminate the program in both Debug and Release configurations.
         *
         * @see at()
         *
         * @since 0.4.0
         */
        constexpr T& operator[](std::size_t index) noexcept {
            assert(index < size());

            switch (index) {
                case 0: return w;
                case 1: return x;
                case 2: return y;
                case 3: return z;
            }

            std::abort();
        }

        /**
         * @brief Provides read-only indexed access to a quaternion component.
         *
         * @param index Zero-based component index in (w, x, y, z) order.
         * @return Const reference to the selected component.
         *
         * @pre index must be less than size().
         * @warning Invalid indices terminate the program in both Debug and Release configurations.
         *
         * @see at()
         *
         * @since 0.4.0
         */
        constexpr const T& operator[](std::size_t index) const noexcept {
            assert(index < size());

            switch (index) {
                case 0: return w;
                case 1: return x;
                case 2: return y;
                case 3: return z;
            }

            std::abort();
        }

        /**
         * @brief Provides checked access to a quaternion component.
         *
         * @param index Zero-based component index in (w, x, y, z) order.
         * @return Mutable reference to the selected component.
         * @throws std::out_of_range If index is greater than or equal to size().
         *
         * @see operator[]
         *
         * @since 0.4.0
         */
        constexpr T& at(std::size_t index) {
            if (index >= size()) {
                throw std::out_of_range("Quaternion index out of range");
            }

            return (*this)[index];
        }

        /**
         * @brief Provides checked read-only access to a quaternion component.
         *
         * @param index Zero-based component index in (w, x, y, z) order.
         * @return Const reference to the selected component.
         * @throws std::out_of_range If index is greater than or equal to size().
         *
         * @see operator[]
         *
         * @since 0.4.0
         */
        constexpr const T& at(std::size_t index) const {
            if (index >= size()) {
                throw std::out_of_range("Quaternion index out of range");
            }

            return (*this)[index];
        }

        /**
         * @brief Returns the conjugate of this quaternion.
         *
         * The conjugate preserves the real component and negates the imaginary
         * components:
         *
         * \f[
         * q^* = w - xi - yj - zk
         * \f]
         *
         * @return A new quaternion containing the conjugated components.
         *
         * @note This quaternion is not modified.
         * @see inverse()
         *
         * @since 0.4.0
         */
        constexpr Quaternion conjugated() const noexcept {
            return {
                (*this).w,
                -(*this).x,
                -(*this).y,
                -(*this).z
            };
        }

        /**
         * @brief Returns the squared Euclidean magnitude of this quaternion.
         *
         * \f[
         * \|q\|^2 = w^2 + x^2 + y^2 + z^2
         * \f]
         *
         * @return The squared magnitude.
         *
         * @note Does not require a square root operation.
         * @warning Extreme component values may cause overflow or underflow.
         *
         * @see magnitude()
         * @see dot()
         *
         * @since 0.4.0
         */
        constexpr T magnitude_squared() const noexcept {
            return dot(*this);
        }

        /**
         * @brief Returns the Euclidean magnitude of this quaternion.
         *
         * \f[
         * \|q\| = \sqrt{w^2 + x^2 + y^2 + z^2}
         * \f]
         *
         * @return The magnitude.
         *
         * @note Does not support portable constant evaluation in C++20.
         * @warning Extreme component values may cause overflow or underflow
         *          during the squared magnitude calculation.
         *
         * @see magnitude_squared()
         *
         * @since 0.4.0
         */
        T magnitude() const noexcept {
            return std::sqrt(magnitude_squared());
        }

        /**
         * @brief Returns the Euclidean dot product of two quaternions.
         *
         * \f[
         * q_1 \cdot q_2 = w_1 w_2 + x_1 x_2 + y_1 y_2 + z_1 z_2
         * \f]
         *
         * @param other Quaternion to calculate the dot product with.
         * @return The scalar dot product.
         *
         * @note This operation is not the Hamilton product.
         *
         * @see magnitude_squared()
         *
         * @since 0.4.0
         */
        constexpr T dot(const Quaternion& other) const noexcept {
            return 
                ((*this).w * other.w) 
                + ((*this).x * other.x)
                + ((*this).y * other.y)
                + ((*this).z * other.z);
        }

        /**
         * @brief Returns a normalized copy of this quaternion.
         *
         * \f[
         * \hat{q} = \frac{q}{\|q\|}
         * \f]
         *
         * @return The normalized quaternion, or the original quaternion
         *         if the computed magnitude is zero.
         *
         * @note This quaternion is not modified.
         * @note Does not support portable constant evaluation in C++20.
         * @warning Overflow or underflow during magnitude calculation may
         *          affect the normalization result.
         *
         * @see normalize()
         * @see magnitude()
         *
         * @since 0.4.0
         */
        Quaternion normalized() const noexcept {
            const T mag = magnitude();
            if (mag == 0) {
                return *this;
            }

            return (*this) / mag;
        }

        /**
         * @brief Normalizes this quaternion in place.
         *
         * @return Reference to this quaternion after normalization.
         *
         * @note If the computed magnitude is zero, the quaternion remains unchanged.
         * @note Does not support portable constant evaluation in C++20.
         * @warning Overflow or underflow during magnitude calculation may
         *          affect the normalization result.
         *
         * @see normalized()
         *
         * @since 0.4.0
         */
        Quaternion& normalize() noexcept {
            *this = (*this).normalized();
            return *this;
        }

        /**
         * @brief Returns the multiplicative inverse of this quaternion.
         *
         * \f[
         * q^{-1} = \frac{q^*}{\|q\|^2}
         * \f]
         *
         * @return The inverse quaternion.
         * @throws std::domain_error If the computed squared magnitude is zero.
         *
         * @note For a unit quaternion, the inverse is equal to its conjugate.
         * @note This quaternion is not modified.
         * @warning Extreme component values may cause overflow or underflow.
         *
         * @see conjugated()
         * @see magnitude_squared()
         *
         * @since 0.4.0
         */
        constexpr Quaternion inverse() const {
            const T mag_squared = magnitude_squared();
            if (mag_squared == 0) {
                throw std::domain_error("Cannot invert a quaternion with zero squared magnitude");
            }

            return conjugated() / mag_squared;
        }

        /**
         * @brief Rotates a three-dimensional vector using this quaternion.
         *
         * The vector is represented as a pure imaginary quaternion p and
         * rotated using the Hamilton product:
         *
         * \f[
         * p' = q p q^{-1}
         * \f]
         *
         * @param vector Three-dimensional vector to rotate.
         * @return The rotated vector.
         * @throws std::domain_error If the computed squared magnitude is zero.
         *
         * @note Rotations follow the right-hand rule.
         * @note Non-unit quaternions are supported without explicit normalization.
         * @note A quaternion and its negation represent the same rotation.
         * @note Neither operand is modified.
         * @warning Extreme component values may affect numerical accuracy.
         *
         * @see inverse()
         * @see to_matrix3()
         *
         * @since 0.4.0
         */
        constexpr Vector<3, T> rotate(const Vector<3, T>& vector) const {
            const Quaternion p = {
                T{},
                vector.x, vector.y, vector.z
            };

            const Quaternion result = (*this) * p * inverse();
            return Vector<3, T> {
                result.x, result.y, result.z
            };
        }

        /**
         * @brief Performs component-wise linear interpolation between two quaternions.
         *
         * \f[
         * q(t) = (1-t)q_1 + tq_2
         * \f]
         *
         * @param other Destination quaternion.
         * @param t Interpolation factor.
         * @return The linearly interpolated quaternion.
         *
         * @note A factor of zero selects this quaternion; a factor of one
         *       selects the destination quaternion, subject to floating-point rounding.
         * @note Factors outside the interval [0, 1] are not clamped.
         * @note The result is not normalized and no shortest-path correction is applied.
         *
         * @see nlerp()
         * @see slerp()
         *
         * @since 0.4.0
         */
        constexpr Quaternion lerp(const Quaternion& other, T t) const noexcept {
            return (T{1} - t) * (*this) + (t * other);
        }

        /**
         * @brief Performs normalized linear interpolation between two quaternions.
         *
         * The destination is negated when the dot product is negative.
         * The resulting linear interpolation is then normalized.
         *
         * @param other Destination quaternion.
         * @param t Interpolation factor.
         * @return The normalized interpolation result.
         *
         * @pre Both quaternions must be unit quaternions for rotation interpolation.
         * @pre For interpolation, t must be in the interval [0, 1].
         *
         * @note Uses the shortest rotational path.
         * @note The destination may be negated without changing its represented rotation.
         * @note The interpolation factor is not clamped.
         * @note Angular velocity is not generally constant.
         * @note Does not support portable constant evaluation in C++20.
         *
         * @see lerp()
         * @see slerp()
         *
         * @since 0.4.0
         */
        Quaternion nlerp(const Quaternion& other, T t) const noexcept {
            const T quaternions_dot = (*this).dot(other);

            Quaternion dest = other;
            if (quaternions_dot < T{}) {
                dest = -other;
            }

            const Quaternion lerped = lerp(dest, t);
            return lerped.normalized();
        }

        /**
         * @brief Performs spherical linear interpolation between two quaternions.
         *
         * For unit quaternions with a non-negative dot product after
         * shortest-path correction, the interpolation is computed as:
         *
         * \f[
         * q(t) = \frac{\sin((1-t)\theta)}{\sin\theta}q_1
         *      + \frac{\sin(t\theta)}{\sin\theta}q_2
         * \f]
         *
         * where the destination quaternion is sign-adjusted when necessary
         * and theta is the angle between the adjusted unit quaternions.
         *
         * @param other Destination quaternion.
         * @param t Interpolation factor.
         * @return The spherically interpolated quaternion.
         *
         * @pre Both quaternions must be unit quaternions.
         * @pre For interpolation, t must be in the interval [0, 1].
         *
         * @note Uses the shortest rotational path.
         * @note The dot product is clamped to the interval [0, 1] after sign correction.
         * @note Falls back to nlerp() when the adjusted dot product exceeds 0.9995.
         * @note The spherical interpolation path has constant angular velocity;
         *       the normalized linear fallback approximates this behavior.
         * @note The interpolation factor is not clamped.
         * @note Does not support portable constant evaluation in C++20.
         *
         * @see nlerp()
         * @see lerp()
         *
         * @since 0.4.0
         */
        Quaternion slerp(const Quaternion& other, T t) const noexcept {
            constexpr T threshold = T{0.9995L};

            T dot_product = (*this).dot(other);
            Quaternion dest = other;
            if (dot_product < T{}) {
                dot_product = -dot_product;
                dest = -dest;
            }

            dot_product = std::clamp(dot_product, T{0}, T{1});
            if (dot_product > threshold) {
                return nlerp(dest, t);
            }

            const T theta = std::acos(dot_product);
            const T phi = t * theta;
            const T sin_theta = std::sqrt((T{1} - dot_product) * (T{1} + dot_product));
            const T weight_b = std::sin(phi) / sin_theta;
            const T weight_a = std::cos(phi) - (dot_product * weight_b);
            return (weight_a * (*this)) + (weight_b * dest);
        }

        /**
         * @brief Converts this quaternion into a three-dimensional rotation matrix.
         *
         * @tparam Layout Matrix storage layout. Defaults to MatrixLayout::ColumnMajor.
         * @return A 3x3 rotation matrix.
         * @throws std::domain_error If the computed squared magnitude is zero.
         *
         * @note The matrix operates on column vectors and follows the right-hand rule.
         * @note The mathematical result is independent of the storage layout.
         * @note Non-unit quaternions are supported by accounting for their squared magnitude.
         * @warning Extreme component values may affect numerical accuracy.
         *
         * @see to_matrix4()
         * @see from_matrix3()
         * @see rotate()
         *
         * @since 0.4.0
         */
        template<MatrixLayout Layout = MatrixLayout::ColumnMajor>
        constexpr Matrix<3, 3, T, Layout> to_matrix3() const {
            const T mag_squared = magnitude_squared();
            if (mag_squared == 0) {
                throw std::domain_error("Cannot construct a rotation matrix from a quaternion with zero squared magnitude");
            }

            const T s = T{2} / mag_squared;

            Matrix<3, 3, T, Layout> result{};
            result(0, 0) = T{1} - s * ((y * y) + (z * z));
            result(0, 1) = s * ((x * y) - (w * z));
            result(0, 2) = s * ((x * z) + (w * y));
            result(1, 0) = s * ((x * y) + (w * z));
            result(1, 1) = T{1} - s * ((x * x) + (z * z));
            result(1, 2) = s * ((y * z) - (w * x));
            result(2, 0) = s * ((x * z) - (w * y));
            result(2, 1) = s * ((y * z) + (w * x));
            result(2, 2) = T{1} - s * ((x * x) + (y * y));
            return result;
        }

        /**
         * @brief Converts this quaternion into a homogeneous rotation matrix.
         *
         * Embeds the 3x3 rotation matrix in the upper-left block of a
         * 4x4 identity matrix.
         *
         * @tparam Layout Matrix storage layout. Defaults to MatrixLayout::ColumnMajor.
         * @return A 4x4 homogeneous rotation matrix.
         * @throws std::domain_error If the computed squared magnitude is zero.
         *
         * @note The resulting matrix contains no translation or scaling.
         * @note The mathematical result is independent of the storage layout.
         *
         * @see to_matrix3()
         * @see from_matrix4()
         *
         * @since 0.4.0
         */
        template<MatrixLayout Layout = MatrixLayout::ColumnMajor>
        constexpr Matrix<4, 4, T, Layout> to_matrix4() const {
            const Matrix<3, 3, T, Layout> matrix3 = to_matrix3<Layout>();
            Matrix<4, 4, T, Layout> result = Matrix<4, 4, T, Layout>::identity();

            for (std::size_t row = 0; row < matrix3.rows(); row++) {
                for (std::size_t col = 0; col < matrix3.cols(); col++) {
                    result(row, col) = matrix3(row, col);
                }
            }

            return result;
        }

        /**
         * @brief Constructs a rotation quaternion from an axis and an angle.
         *
         * The axis is normalized before computing the quaternion:
         *
         * \f[
         * q = \left(\cos\frac{\theta}{2},
         *           \hat{\mathbf{a}}\sin\frac{\theta}{2}\right)
         * \f]
         *
         * @param axis Three-dimensional rotation axis.
         * @param angle Rotation angle in radians.
         * @return A quaternion representing the specified rotation.
         * @throws std::domain_error If the computed axis magnitude is zero.
         *
         * @note Positive angles follow the right-hand rule.
         * @note The supplied axis does not need to be normalized.
         * @note Does not support portable constant evaluation in C++20.
         * @warning Extreme axis values may affect numerical accuracy.
         *
         * @see rotate()
         *
         * @since 0.4.0
         */
        static Quaternion from_axis_angle(const Vector<3, T>& axis, T angle) {
            const T axis_mag = axis.magnitude();
            if (axis_mag == 0) {
                throw std::domain_error("Cannot construct a quaternion from a zero-length axis");
            }

            const Vector<3, T> normalized_axis = axis / axis_mag;

            const T half_angle = angle / T{2};
            const T sin_half = std::sin(half_angle);
            const T cos_half = std::cos(half_angle);

            return {
                cos_half,
                normalized_axis.x * sin_half,
                normalized_axis.y * sin_half,
                normalized_axis.z * sin_half
            };
        }

        /**
         * @brief Constructs a quaternion from a 3x3 rotation matrix.
         *
         * Uses the trace or the largest diagonal element to select the
         * conversion formula.
         *
         * @tparam Layout Matrix storage layout.
         * @param matrix Proper three-dimensional rotation matrix.
         * @return A quaternion representing the rotation.
         *
         * @pre The matrix must represent a proper rotation: its rows and columns
         *      must be orthonormal and its determinant must be positive one,
         *      within floating-point accuracy.
         *
         * @note Input matrices are not validated or explicitly normalized.
         * @note The returned quaternion may differ in sign from an equivalent quaternion.
         * @note The mathematical result is independent of the storage layout.
         * @note Does not support portable constant evaluation in C++20.
         *
         * @see to_matrix3()
         * @see from_matrix4()
         *
         * @since 0.4.0
         */
        template<MatrixLayout Layout>
        static Quaternion from_matrix3(const Matrix<3, 3, T, Layout>& matrix) {
            const T trace = matrix.trace();
            if (trace > T{}) {
                const T s = T{2} * std::sqrt(T{1} + trace);
                return {
                    s / T{4},
                    (matrix(2, 1) - matrix(1, 2)) / s,
                    (matrix(0, 2) - matrix(2, 0)) / s,
                    (matrix(1, 0) - matrix(0, 1)) / s
                };
            } else if (matrix(0, 0) > matrix(1, 1) && matrix(0, 0) > matrix(2, 2)) {
                const T s = T{2} * std::sqrt(T{1} + matrix(0, 0) - matrix(1, 1) - matrix(2, 2));
                return {
                    (matrix(2, 1) - matrix(1, 2)) / s,
                    s / T{4},
                    (matrix(0, 1) + matrix(1, 0)) / s,
                    (matrix(0, 2) + matrix(2, 0)) / s
                };
            } else if (matrix(1, 1) > matrix(2, 2)) {
                const T s = T{2} * std::sqrt(T{1} + matrix(1, 1) - matrix(0, 0) - matrix(2, 2));
                return {
                    (matrix(0, 2) - matrix(2, 0)) / s,
                    (matrix(0, 1) + matrix(1, 0)) / s,
                    s / T{4},
                    (matrix(1, 2) + matrix(2, 1)) / s
                };
            } else {
                const T s = T{2} * std::sqrt(T{1} + matrix(2, 2) - matrix(0, 0) - matrix(1, 1));
                return {
                    (matrix(1, 0) - matrix(0, 1)) / s,
                    (matrix(0, 2) + matrix(2, 0)) / s,
                    (matrix(1, 2) + matrix(2, 1)) / s,
                    s / T{4}
                };
            }
        }

        /**
         * @brief Constructs a quaternion from a homogeneous rotation matrix.
         *
         * Extracts the upper-left 3x3 block and converts it using from_matrix3().
         *
         * @tparam Layout Matrix storage layout.
         * @param matrix A 4x4 matrix containing a proper rotation in its upper-left block.
         * @return A quaternion representing the rotation.
         *
         * @pre The upper-left 3x3 block must represent a proper rotation.
         *
         * @note Translation and the remaining homogeneous components are ignored.
         * @note Scaling and shear are not removed; the rotation block is not validated.
         * @note Does not support portable constant evaluation in C++20.
         *
         * @see from_matrix3()
         * @see to_matrix4()
         *
         * @since 0.4.0
         */
        template<MatrixLayout Layout>
        static Quaternion from_matrix4(const Matrix<4, 4, T, Layout>& matrix) {
            Matrix<3, 3, T, Layout> matrix3{};
            for (std::size_t row = 0; row < matrix3.rows(); row++) {
                for (std::size_t col = 0; col < matrix3.cols(); col++) {
                    matrix3(row, col) = matrix(row, col);
                }
            }

            return from_matrix3(matrix3);
        }

        /**
         * @brief Returns the multiplicative identity quaternion.
         *
         * @return The quaternion (1, 0, 0, 0).
         *
         * @note Represents a rotation of zero radians.
         *
         * @since 0.4.0
         */
        static constexpr Quaternion identity() noexcept {
            return Quaternion{};
        }

        /**
         * @brief Returns the number of quaternion components.
         *
         * @return The compile-time component count, which is four.
         *
         * @since 0.4.0
         */
        static constexpr std::size_t size() noexcept {
            return 4;
        }
    };

    /**
     * @brief Returns the product of a scalar and a quaternion.
     *
     * @tparam T Floating-point component type.
     * @param scalar Scalar multiplier.
     * @param other Quaternion to multiply.
     * @return A new quaternion containing the scaled components.
     *
     * @note The component type is deduced from the quaternion operand.
     * @note The scalar is implicitly converted to the component type.
     * @note The original quaternion is not modified.
     *
     * @since 0.4.0
     */
    template<std::floating_point T>
    constexpr Quaternion<T> operator*(std::type_identity_t<T> scalar, const Quaternion<T>& other) noexcept {
        return other * scalar;
    }
}