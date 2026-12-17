#pragma once

#include <genesis/concepts/numeric.hpp>
#include <genesis/vectors/vector.hpp>

#include <algorithm>
#include <optional>
#include <cstddef>
#include <cmath>

/**
 * @file geometry.hpp
 * @brief Provides geometric operations for fixed-size vectors.
 *
 * @since 0.6.0
 */

namespace genesis::math {
    /**
     * @brief Computes the unsigned angle between two vectors.
     *
     * The angle is calculated as:
     *
     * \f[
     * \theta = \arccos\left(
     *     \frac{\vec{a}\cdot\vec{b}}
     *          {\|\vec{a}\|\|\vec{b}\|}
     * \right)
     * \f]
     *
     * @tparam N Number of vector components. Must be 2, 3, or 4.
     * @tparam T Numeric component type.
     * @param a The first vector.
     * @param b The second vector.
     * @return The angle in radians within [0, pi], or std::nullopt
     *         if either vector has zero magnitude.
     *
     * @note Integral component types are promoted to double.
     * @note The normalized dot product is clamped to [-1, 1]
     *       before evaluating the inverse cosine.
     * @note Neither vector needs to be normalized.
     *
     * @see Vector::dot()
     * @see Vector::magnitude()
     *
     * @since 0.6.0
     */
    template<std::size_t N, Numeric T>
    requires (N >= 2 && N <= 4)
    std::optional<typename Vector<N, T>::real_type> angle_between(const Vector<N, T>& a, const Vector<N, T>& b) noexcept {
        using real_type = typename Vector<N, T>::real_type;
        
        const real_type a_mag = a.magnitude();
        if (a_mag == real_type{0}) {
            return std::nullopt;
        }

        const real_type b_mag = b.magnitude();
        if (b_mag == real_type{0}) {
            return std::nullopt;
        }

        const real_type result = std::clamp(a.dot(b) / (a_mag * b_mag), real_type{-1}, real_type{1});
        return std::acos(result);
    }

    /**
     * @brief Reflects a vector across a plane defined by a normal.
     *
     * The reflected vector is calculated as:
     *
     * \f[
     * \vec{r} = \vec{v} -
     *     2\frac{\vec{v}\cdot\vec{n}}
     *            {\vec{n}\cdot\vec{n}}\vec{n}
     * \f]
     *
     * @tparam N Number of vector components. Must be 2, 3, or 4.
     * @tparam T Numeric component type.
     * @param incident The incident vector.
     * @param normal The surface normal.
     * @return The reflected vector, or std::nullopt if the
     *         squared magnitude of the normal is zero.
     *
     * @note The normal does not need to be normalized.
     * @note Integral component types are promoted to double.
     * @note Reflection preserves the magnitude of the incident
     *       vector, subject to floating-point rounding.
     *
     * @see project()
     * @see refract()
     *
     * @since 0.6.0
     */
    template<std::size_t N, Numeric T>
    requires (N >= 2 && N <= 4)
    constexpr std::optional<Vector<N, typename Vector<N, T>::real_type>> reflect(const Vector<N, T>& incident, const Vector<N, T>& normal) noexcept {
        using real_type = typename Vector<N, T>::real_type;
        
        const real_type normal_squared = normal.dot(normal);
        if (normal_squared == real_type{0}) {
            return std::nullopt;
        }

        const real_type factor = (incident.dot(normal) * real_type{2}) / normal_squared;

        Vector<N, real_type> result;
        for (std::size_t i = 0; i < N; i++) {
            result[i] = incident[i] - (normal[i] * factor);
        }

        return result;
    }

    /**
     * @brief Computes the orthogonal projection of a vector onto another.
     *
     * The projected vector is calculated as:
     *
     * \f[
     * \mathrm{proj}_{\vec{b}}\vec{a} =
     *     \frac{\vec{a}\cdot\vec{b}}
     *          {\vec{b}\cdot\vec{b}}\vec{b}
     * \f]
     *
     * @tparam N Number of vector components. Must be 2, 3, or 4.
     * @tparam T Numeric component type.
     * @param vector The vector to project.
     * @param onto The vector defining the projection direction.
     * @return The component parallel to onto, or std::nullopt
     *         if the squared magnitude of onto is zero.
     *
     * @note The projection direction does not need to be normalized.
     * @note Integral component types are promoted to double.
     *
     * @see reject()
     * @see reflect()
     *
     * @since 0.6.0
     */
    template<std::size_t N, Numeric T>
    requires (N >= 2 && N <= 4)
    constexpr std::optional<Vector<N, typename Vector<N, T>::real_type>> project(const Vector<N, T>& vector, const Vector<N, T>& onto) noexcept {
        using real_type = typename Vector<N, T>::real_type;
        
        const real_type onto_dot = onto.dot(onto);
        if (onto_dot == real_type{0}) {
            return std::nullopt;
        }

        const real_type factor = vector.dot(onto) / onto_dot;

        Vector<N, real_type> result;
        for (std::size_t i = 0; i < N; i++) {
            result[i] = onto[i] * factor;
        }

        return result;
    }

    /**
     * @brief Computes the component of a vector perpendicular to another.
     *
     * The vector rejection is the difference between the original
     * vector and its orthogonal projection:
     *
     * \f[
     * \mathrm{rej}_{\vec{b}}\vec{a} =
     *     \vec{a} - \mathrm{proj}_{\vec{b}}\vec{a}
     * \f]
     *
     * @tparam N Number of vector components. Must be 2, 3, or 4.
     * @tparam T Numeric component type.
     * @param vector The vector to reject.
     * @param onto The vector defining the projection direction.
     * @return The component perpendicular to onto, or std::nullopt
     *         if the projection is undefined.
     *
     * @note The projection direction does not need to be normalized.
     * @note Integral component types are promoted to double.
     *
     * @see project()
     *
     * @since 0.6.0
     */
    template<std::size_t N, Numeric T>
    requires (N >= 2 && N <= 4)
    constexpr std::optional<Vector<N, typename Vector<N, T>::real_type>> reject(const Vector<N, T>& vector, const Vector<N, T>& onto) noexcept {
        using real_type = typename Vector<N, T>::real_type;
        
        const auto proj = project(vector, onto);
        if (!proj.has_value()) {
            return std::nullopt;
        }

        Vector<N, real_type> result;
        for (std::size_t i = 0; i < N; i++) {
            result[i] = vector[i] - (*proj)[i];
        }

        return result;
    }

    /**
     * @brief Computes the refracted direction of an incident vector.
     *
     * Refraction is evaluated according to Snell's law using the
     * ratio of the refractive indices of the incident and transmitted
     * media:
     *
     * \f[
     * \eta = \frac{n_1}{n_2}
     * \f]
     *
     * Given a normalized incident vector and surface normal:
     *
     * \f[
     * d = \hat{i}\cdot\hat{n}
     * \f]
     *
     * \f[
     * k = 1 - \eta^2(1-d^2)
     * \f]
     *
     * The refracted direction is calculated as:
     *
     * \f[
     * \vec{r} = \eta\hat{i} -
     *     (\eta d+\sqrt{k})\hat{n}
     * \f]
     *
     * @tparam N Number of vector components. Must be 2, 3, or 4.
     * @tparam T Numeric component type.
     * @param incident The incident vector pointing towards the surface.
     * @param normal The surface normal pointing towards the incident medium.
     * @param eta The ratio of the incident to transmitted refractive indices.
     * @return The refracted unit direction, subject to floating-point
     *         rounding, or std::nullopt if refraction is undefined.
     *
     * @note Both input vectors are normalized internally.
     * @note Integral component types are promoted to double.
     * @note The refractive index ratio must be finite and positive.
     * @note Zero or non-finite squared magnitudes are rejected.
     * @note A positive dot product between the normalized vectors
     *       indicates an incorrectly oriented normal and is rejected.
     * @note Total internal reflection occurs when k is negative,
     *       in which case std::nullopt is returned.
     *
     * @warning Extreme refractive index ratios may cause numerical
     *          cancellation and loss of precision.
     *
     * @see reflect()
     * @see Vector::normalized()
     *
     * @since 0.6.0
     */
    template<std::size_t N, Numeric T>
    requires (N >= 2 && N <= 4)
    std::optional<Vector<N, typename Vector<N, T>::real_type>> refract(
        const Vector<N, T>& incident, 
        const Vector<N, T>& normal,
        const typename Vector<N, T>::real_type eta
    ) noexcept {
        using real_type = typename Vector<N, T>::real_type;

        const real_type incident_mag_squared = incident.magnitude_squared();
        const real_type normal_mag_squared = normal.magnitude_squared();

        if (
            incident_mag_squared == real_type{0}
            || normal_mag_squared == real_type{0}
            || eta <= real_type{0}
            || !std::isfinite(incident_mag_squared)
            || !std::isfinite(normal_mag_squared)
            || !std::isfinite(eta)
        ) {
            return std::nullopt;
        }

        const auto unit_incident = incident.normalized();
        const auto unit_normal = normal.normalized();

        const real_type d = std::clamp(unit_incident.dot(unit_normal), real_type{-1}, real_type{1});
        if (d > real_type{0}) {
            return std::nullopt;
        }

        const real_type k = real_type{1} - eta * (eta * (real_type{1} - (d * d)));
        if (k < real_type{0}) {
            return std::nullopt;
        }

        const real_type factor = (eta * d) + std::sqrt(k);
        return (eta * unit_incident) - (factor * unit_normal);
    }
}