#pragma once

#include <genesis/concepts/numeric.hpp>
#include <genesis/vectors/vector.hpp>

#include <algorithm>
#include <optional>
#include <cstddef>
#include <cmath>

namespace genesis::math {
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