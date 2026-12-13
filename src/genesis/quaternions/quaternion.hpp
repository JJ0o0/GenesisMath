#pragma once

#include <genesis/utilities/approx_equal.hpp>
#include <genesis/matrices/matrix_layout.hpp>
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

namespace genesis::math {
    template<std::floating_point T = float>
    struct Quaternion {
        using value_type = T;

        T w {1};
        T x {};
        T y {};
        T z {};

        constexpr Quaternion() noexcept = default;

        constexpr Quaternion(T w, T x, T y, T z) noexcept 
            : w(w), x(x), y(y), z(z) {}
        
        constexpr Quaternion& operator+=(const Quaternion& other) noexcept {
            this->w += other.w;
            this->x += other.x;
            this->y += other.y;
            this->z += other.z;
            return *this;
        }

        constexpr Quaternion& operator-=(const Quaternion& other) noexcept {
            this->w -= other.w;
            this->x -= other.x;
            this->y -= other.y;
            this->z -= other.z;
            return *this;
        }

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
        
        constexpr Quaternion& operator*=(const T scalar) noexcept {
            this->w *= scalar;
            this->x *= scalar;
            this->y *= scalar;
            this->z *= scalar;
            return *this;
        }

        constexpr Quaternion& operator/=(const T scalar) noexcept {
            this->w /= scalar;
            this->x /= scalar;
            this->y /= scalar;
            this->z /= scalar;
            return *this;
        }

        constexpr Quaternion operator+(const Quaternion& other) const noexcept {
            Quaternion result = *this;
            result += other;
            return result;
        }

        constexpr Quaternion operator-(const Quaternion& other) const noexcept {
            Quaternion result = *this;
            result -= other;
            return result;
        }

        constexpr Quaternion operator*(const Quaternion& other) const noexcept {
            Quaternion result = *this;
            result *= other;
            return result;
        }

        constexpr Quaternion operator*(const T scalar) const noexcept {
            Quaternion result = *this;
            result *= scalar;
            return result;
        }

        constexpr Quaternion operator/(const T scalar) const noexcept {
            Quaternion result = *this;
            result /= scalar;
            return result;
        }

        constexpr Quaternion operator-() const noexcept {
            return {
                -(*this).w,
                -(*this).x,
                -(*this).y,
                -(*this).z
            };
        }

        constexpr bool operator==(const Quaternion& other) const noexcept {
            return (
                (*this).w == other.w
                && (*this).x == other.x
                && (*this).y == other.y
                && (*this).z == other.z
            );
        }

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

        constexpr T& at(std::size_t index) {
            if (index >= size()) {
                throw std::out_of_range("Quaternion index out of range");
            }

            return (*this)[index];
        }

        constexpr const T& at(std::size_t index) const {
            if (index >= size()) {
                throw std::out_of_range("Quaternion index out of range");
            }

            return (*this)[index];
        }

        constexpr Quaternion conjugated() const noexcept {
            return {
                (*this).w,
                -(*this).x,
                -(*this).y,
                -(*this).z
            };
        }

        constexpr T magnitude_squared() const noexcept {
            return dot(*this);
        }

        T magnitude() const noexcept {
            return std::sqrt(magnitude_squared());
        }

        constexpr T dot(const Quaternion& other) const noexcept {
            return 
                ((*this).w * other.w) 
                + ((*this).x * other.x)
                + ((*this).y * other.y)
                + ((*this).z * other.z);
        }

        Quaternion normalized() const noexcept {
            const T mag = magnitude();
            if (mag == 0) {
                return *this;
            }

            return (*this) / mag;
        }

        Quaternion& normalize() noexcept {
            *this = (*this).normalized();
            return *this;
        }

        constexpr Quaternion inverse() const {
            const T mag_squared = magnitude_squared();
            if (mag_squared == 0) {
                throw std::domain_error("Cannot invert a quaternion with zero squared magnitude");
            }

            return conjugated() / mag_squared;
        }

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

        constexpr Quaternion lerp(const Quaternion& other, T t) const noexcept {
            return (T{1} - t) * (*this) + (t * other);
        }

        Quaternion nlerp(const Quaternion& other, T t) const noexcept {
            const T quaternions_dot = (*this).dot(other);

            Quaternion dest = other;
            if (quaternions_dot < T{}) {
                dest = -other;
            }

            const Quaternion lerped = lerp(dest, t);
            return lerped.normalized();
        }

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
            const T sin_theta = std::sin(theta);
            const T weight_a = std::sin((T{1} - t) * theta) / sin_theta;
            const T weight_b = std::sin(t * theta) / sin_theta;
            return (weight_a * (*this)) + (weight_b * dest);
        }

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

        static constexpr Quaternion identity() noexcept {
            return Quaternion{};
        }

        static constexpr std::size_t size() noexcept {
            return 4;
        }
    };

    template<std::floating_point T>
    constexpr Quaternion<T> operator*(std::type_identity_t<T> scalar, const Quaternion<T>& other) noexcept {
        return other * scalar;
    }
}