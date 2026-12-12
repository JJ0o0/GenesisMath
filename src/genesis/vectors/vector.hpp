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

namespace genesis::math {
    template<std::size_t N, Numeric T = float>
    requires (N >= 2 && N <= 4)
    struct Vector : public detail::VectorStorage<N, T> {
        public:
            using value_type = T;
            using real_type = std::conditional_t<std::is_floating_point_v<T>, T, double>;

            constexpr Vector() noexcept = default;

            template<typename... Args>
            requires (
                sizeof...(Args) == N
                && (Numeric<Args> && ...)
            )
            constexpr Vector(Args... args) noexcept : detail::VectorStorage<N, T>{static_cast<T>(args)...} {}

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

            constexpr Vector& operator+=(const Vector& other) noexcept {
                for (std::size_t i = 0; i < N; i++) {
                    (*this)[i] += other[i];
                }

                return *this;
            }

            constexpr Vector& operator-=(const Vector& other) noexcept {
                for (std::size_t i = 0; i < N; i++) {
                    (*this)[i] -= other[i];
                }

                return *this;
            }

            constexpr Vector& operator*=(const Vector& other) noexcept {
                for (std::size_t i = 0; i < N; i++) {
                    (*this)[i] *= other[i];
                }

                return *this;
            }

            constexpr Vector& operator*=(const T scalar) noexcept {
                for (std::size_t i = 0; i < N; i++) {
                    (*this)[i] *= scalar;
                }

                return *this;
            }

            constexpr Vector& operator/=(const Vector& other) noexcept {
                for (std::size_t i = 0; i < N; i++) {
                    validate_division((*this)[i], other[i]);

                    (*this)[i] /= other[i];
                }

                return *this;
            }

            constexpr Vector& operator/=(const T scalar) noexcept {
                for (std::size_t i = 0; i < N; i++) {
                    validate_division((*this)[i], scalar);

                    (*this)[i] /= scalar;
                }

                return *this;
            }

            constexpr Vector operator+(const Vector& other) const noexcept {
                Vector result = *this;
                result += other;
                return result;
            }

            constexpr Vector operator-(const Vector& other) const noexcept {
                Vector result = *this;
                result -= other;
                return result;
            }

            constexpr Vector operator*(const Vector& other) const noexcept {
                Vector result = *this;
                result *= other;
                return result;
            }

            constexpr Vector operator*(const T scalar) const noexcept {
                Vector result = *this;
                result *= scalar;
                return result;
            }

            constexpr Vector operator/(const Vector& other) const noexcept {
                Vector result = *this;
                result /= other;
                return result;
            }

            constexpr Vector operator/(const T scalar) const noexcept {
                Vector result = *this;
                result /= scalar;
                return result;
            }

            constexpr Vector operator-() const noexcept requires (std::is_signed_v<T>) {
                Vector result = (*this);
                for (std::size_t i = 0; i < N; i++) {
                    result[i] = -result[i];
                }

                return result;
            }

            constexpr bool operator==(const Vector& other) const noexcept {
                for (std::size_t i = 0; i < N; i++) {
                    if ((*this)[i] != other[i]) {
                        return false;
                    }
                }

                return true;
            }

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

            constexpr T& at(std::size_t index) {
                if (index >= N) {
                    throw std::out_of_range("Vector index out of range");
                }

                return (*this)[index];
            }

            constexpr const T& at(std::size_t index) const {
                if (index >= N) {
                    throw std::out_of_range("Vector index out of range");
                }

                return (*this)[index];
            }

            constexpr real_type magnitude_squared() const noexcept {
                return dot(*this);
            }

            real_type magnitude() const noexcept {
                return std::sqrt(magnitude_squared());
            }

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

            real_type distance(const Vector& other) const noexcept {
                return std::sqrt(distance_squared(other));
            }

            constexpr real_type dot(const Vector& other) const noexcept {
                real_type acc{};
                for (std::size_t i = 0; i < N; i++) {
                    const real_type converted = static_cast<real_type>((*this)[i]);
                    const real_type converted_other = static_cast<real_type>(other[i]);
                    acc += converted * converted_other;
                }

                return acc;
            }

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

            Vector<N, real_type> normalized() const noexcept {
                const real_type mag = magnitude();

                Vector<N, real_type> result{};
                for (std::size_t i = 0; i < N; i++) {
                    const real_type converted = static_cast<real_type>((*this)[i]);

                    result[i] = mag == 0 ? converted : (converted / mag);
                }

                return result;
            }

            Vector& normalize() noexcept requires(std::is_floating_point_v<T>) {
                *this = normalized();
                return *this;
            }

            static constexpr std::size_t size() noexcept {
                return N;
            }
        private:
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

    template<std::size_t N, Numeric T>
    requires (N >= 2 && N <= 4)
    constexpr Vector<N, T> operator*(const std::type_identity_t<T> scalar, const Vector<N, T>& other) noexcept {
        return other * scalar;
    }
}