#pragma once

#include <genesis/transformations/conventions.hpp>
#include <genesis/utilities/approx_equal.hpp>
#include <genesis/quaternions/quaternion.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>
#include <genesis/vectors/vector.hpp>

#include <stdexcept>
#include <concepts>
#include <optional>
#include <numbers>
#include <cstddef>
#include <cmath>

namespace genesis::math {
    template<std::floating_point T = float>
    struct TrsComponents {
        Vector<3, T> position {};
        Quaternion<T> orientation {};
        Vector<3, T> scale { T{1}, T{1}, T{1} };
    };

    template<MatrixLayout Layout = MatrixLayout::ColumnMajor, std::floating_point T>
    constexpr Matrix<4, 4, T, Layout> translation(const Vector<3, T>& offset) noexcept {
        auto result = Matrix<4, 4, T, Layout>::identity();
        result(0, 3) = offset.x;
        result(1, 3) = offset.y;
        result(2, 3) = offset.z;

        return result;
    }

    template<MatrixLayout Layout = MatrixLayout::ColumnMajor, std::floating_point T>
    constexpr Matrix<4, 4, T, Layout> scaling(const Vector<3, T>& factors) noexcept {
        auto result = Matrix<4, 4, T, Layout>::identity();
        result(0, 0) = factors.x;
        result(1, 1) = factors.y;
        result(2, 2) = factors.z;

        return result;
    }

    template<MatrixLayout Layout = MatrixLayout::ColumnMajor, std::floating_point T>
    constexpr Matrix<4, 4, T, Layout> rotation(const Quaternion<T>& quaternion) {
        return quaternion.template to_matrix4<Layout>();
    }

    template<MatrixLayout Layout = MatrixLayout::ColumnMajor, std::floating_point T>
    constexpr Matrix<4, 4, T, Layout> trs(
        const Vector<3, T>& position,
        const Quaternion<T>& orientation,
        const Vector<3, T>& scale
    ) {
        return translation<Layout, T>(position) * rotation<Layout, T>(orientation) * scaling<Layout, T>(scale);
    }

    template<MatrixLayout Layout = MatrixLayout::ColumnMajor, std::floating_point T>
    std::optional<TrsComponents<T>> decompose_trs(const Matrix<4, 4, T, Layout>& matrix) {
        if (
            matrix(3, 0) != T{0}
            || matrix(3, 1) != T{0}
            || matrix(3, 2) != T{0}
            || matrix(3, 3) != T{1}
        ) {
            return std::nullopt;
        }

        for (std::size_t row = 0; row < matrix.rows(); row++) {
            for (std::size_t col = 0; col < matrix.cols(); col++) {
                if (!std::isfinite(matrix(row, col))) {
                    return std::nullopt;
                }
            }
        }

        TrsComponents<T> result {};
        result.position = { matrix(0, 3), matrix(1, 3), matrix(2, 3) };

        const Vector<3, T> column_x = { matrix(0, 0), matrix(1, 0), matrix(2, 0) };
        const Vector<3, T> column_y = { matrix(0, 1), matrix(1, 1), matrix(2, 1) };
        const Vector<3, T> column_z = { matrix(0, 2), matrix(1, 2), matrix(2, 2) };
        
        result.scale = { column_x.magnitude(), column_y.magnitude(), column_z.magnitude() };
        if (result.scale.x == T{0} || result.scale.y == T{0} || result.scale.z == T{0}) {
            return std::nullopt;
        }

        if (!std::isfinite(result.scale.x) || !std::isfinite(result.scale.y) || !std::isfinite(result.scale.z)) {
            return std::nullopt;
        }

        Vector<3, T> rotation_x = column_x / result.scale.x;
        Vector<3, T> rotation_y = column_y / result.scale.y;
        Vector<3, T> rotation_z = column_z / result.scale.z;

        if (
            !genesis::math::approx_equal(rotation_x.dot(rotation_y), T{0})
            || !genesis::math::approx_equal(rotation_x.dot(rotation_z), T{0})
            || !genesis::math::approx_equal(rotation_y.dot(rotation_z), T{0})
        ) {
            return std::nullopt;
        }

        if (
            !genesis::math::approx_equal(rotation_x.magnitude_squared(), T{1})
            || !genesis::math::approx_equal(rotation_y.magnitude_squared(), T{1})
            || !genesis::math::approx_equal(rotation_z.magnitude_squared(), T{1})
        ) {
            return std::nullopt;
        }

        const T determinant = rotation_x.dot(rotation_y.cross(rotation_z));
        if (determinant < T{0}) {
            result.scale.x = -result.scale.x;
            rotation_x = -rotation_x;
        }

        const Matrix<3, 3, T, Layout> rotation_matrix {
            rotation_x.x, rotation_y.x, rotation_z.x,
            rotation_x.y, rotation_y.y, rotation_z.y,
            rotation_x.z, rotation_y.z, rotation_z.z,
        };

        result.orientation = Quaternion<T>::from_matrix3(rotation_matrix);
        result.orientation.normalize();

        return result;
    }

    template<MatrixLayout Layout = MatrixLayout::ColumnMajor, std::floating_point T>
    constexpr Vector<3, T> transform_point(
        const Matrix<4, 4, T, Layout>& matrix,
        const Vector<3, T>& point
    ) noexcept {
        const Vector<4, T> vec4 { point.x, point.y, point.z, T{1} };
        const Vector<4, T> result = matrix * vec4;
        return { result.x, result.y, result.z };
    }

    template<MatrixLayout Layout = MatrixLayout::ColumnMajor, std::floating_point T>
    constexpr Vector<3, T> transform_direction(
        const Matrix<4, 4, T, Layout>& matrix,
        const Vector<3, T>& direction
    ) noexcept {
        const Vector<4, T> vec4 { direction.x, direction.y, direction.z, T{0} };
        const Vector<4, T> result = matrix * vec4;
        return { result.x, result.y, result.z };
    }

    template<MatrixLayout Layout = MatrixLayout::ColumnMajor, std::floating_point T>
    constexpr std::optional<Vector<3, T>> transform_normal(
        const Matrix<4, 4, T, Layout>& matrix,
        const Vector<3, T>& normal
    ) noexcept {
        Matrix<3, 3, T, Layout> mat3 {};
        for (std::size_t row = 0; row < mat3.rows(); row++) {
            for (std::size_t col = 0; col < mat3.cols(); col++) {
                mat3(row, col) = matrix(row, col);
            }
        }

        std::optional<Matrix<3, 3, T, Layout>> inversed = mat3.inverse();
        if (!inversed.has_value()) {
            return std::nullopt;
        }

        return inversed->transposed() * normal;
    }

    template<MatrixLayout Layout = MatrixLayout::ColumnMajor, std::floating_point T>
    constexpr std::optional<Vector<3, T>> project_point(
        const Matrix<4, 4, T, Layout>& matrix,
        const Vector<3, T>& point
    ) noexcept {
        const Vector<4, T> vec4 { point.x, point.y, point.z, T{1} };
        const Vector<4, T> result = matrix * vec4;
        if (result.w == 0) {
            return std::nullopt;
        }

        return Vector<3, T>{ result.x / result.w, result.y / result.w, result.z / result.w };
    }

    template<MatrixLayout Layout = MatrixLayout::ColumnMajor, Handedness Hand = Handedness::RightHanded, std::floating_point T>
    requires (Hand == Handedness::RightHanded || Hand == Handedness::LeftHanded)
    Matrix<4, 4, T, Layout> look_at(
        const Vector<3, T>& eye,
        const Vector<3, T>& target,
        const Vector<3, T>& up
    ) {
        Vector<3, T> forward = target - eye;
        if (forward.magnitude_squared() == 0) {
            throw std::domain_error("Cannot construct a view matrix when eye and target coincide");
        }

        forward.normalize();

        Vector<3, T> right = Hand == Handedness::RightHanded ? forward.cross(up) : up.cross(forward);
        if (right.magnitude_squared() == 0) {
            throw std::domain_error("Cannot construct a view matrix with a zero or parallel up vector");
        }

        right.normalize();

        const Vector<3, T> camera_up = Hand == Handedness::RightHanded ? right.cross(forward) : forward.cross(right);

        constexpr T sign = Hand == Handedness::RightHanded ? T{-1} : T{-1};
        return Matrix<4, 4, T, Layout>{
            right.x, right.y, right.z, -(right.dot(eye)),
            camera_up.x, camera_up.y, camera_up.z, -(camera_up.dot(eye)),
            forward.x * sign, forward.y * sign, forward.z * sign, -sign * (forward.dot(eye)),
            T{0}, T{0}, T{0}, T{1}
        };
    }

    template<
        MatrixLayout Layout = MatrixLayout::ColumnMajor,
        Handedness Hand = Handedness::RightHanded,
        ClipDepthRange Depth = ClipDepthRange::ZeroToOne,
        std::floating_point T
    >
    requires (
        (Hand == Handedness::RightHanded || Hand == Handedness::LeftHanded)
        && (Depth == ClipDepthRange::ZeroToOne || Depth == ClipDepthRange::NegativeOneToOne)
    )
    Matrix<4, 4, T, Layout> perspective(
        const T fov_y,
        const T aspect_ratio,
        const T near_plane,
        const T far_plane
    ) {
        if (fov_y <= T{0} || fov_y >= std::numbers::pi_v<T>) {
            throw std::domain_error("Field of view must be between 0 and pi radians");
        }

        if (aspect_ratio <= T{0}) {
            throw std::domain_error("Aspect ratio must be greater than zero");
        }

        if (near_plane <= T{0}) {
            throw std::domain_error("Near plane must be greater than zero");
        }

        if (far_plane <= near_plane) {
            throw std::domain_error("Far plane must be greater than near plane");
        }

        if (
            !std::isfinite(fov_y)
            || !std::isfinite(aspect_ratio)
            || !std::isfinite(near_plane)
            || !std::isfinite(far_plane)
        ) {
            throw std::domain_error("Perspective projection parameters must be finite");
        }

        const T scale_y = T{1} / (std::tan(fov_y / T{2}));
        const T scale_x = scale_y / aspect_ratio;

        constexpr T sign = Hand == Handedness::RightHanded ? T{-1} : T{1};
        constexpr T depth_min = Depth == ClipDepthRange::ZeroToOne ? T{0} : T{-1};

        const T depth_scale = sign * ((far_plane - (depth_min * near_plane)) / (far_plane - near_plane));
        const T depth_offset = ((depth_min - T{1}) * far_plane * near_plane) / (far_plane - near_plane);

        return Matrix<4, 4, T, Layout> {
            scale_x, T{0}, T{0}, T{0},
            T{0}, scale_y, T{0}, T{0},
            T{0}, T{0}, depth_scale, depth_offset,
            T{0}, T{0}, sign, T{0}
        };
    }

    template<
        MatrixLayout Layout = MatrixLayout::ColumnMajor,
        Handedness Hand = Handedness::RightHanded,
        ClipDepthRange Depth = ClipDepthRange::ZeroToOne,
        std::floating_point T
    >
    requires (
        (Hand == Handedness::RightHanded || Hand == Handedness::LeftHanded)
        && (Depth == ClipDepthRange::ZeroToOne || Depth == ClipDepthRange::NegativeOneToOne)
    )
    Matrix<4, 4, T, Layout> orthographic(
        const T left,
        const T right,
        const T bottom,
        const T top,
        const T near_plane,
        const T far_plane
    ) {
        if (right <= left) {
            throw std::domain_error("Right boundary must be greater than left boundary");
        }

        if (top <= bottom) {
            throw std::domain_error("Top boundary must be greater than bottom boundary");
        }

        if (far_plane <= near_plane) {
            throw std::domain_error("Far plane must be greater than near plane");
        }

        if (
            !std::isfinite(left)
            || !std::isfinite(right)
            || !std::isfinite(bottom)
            || !std::isfinite(top)
            || !std::isfinite(near_plane)
            || !std::isfinite(far_plane)
        ) {
            throw std::domain_error("Orthographic projection parameters must be finite");
        }

        const T scale_x = T{2} / (right - left);
        const T scale_y = T{2} / (top - bottom);
        const T offset_x = -((right + left) / (right - left));
        const T offset_y = -((top + bottom) / (top - bottom));

        constexpr T sign = Hand == Handedness::RightHanded ? T{-1} : T{1};
        constexpr T depth_min = Depth == ClipDepthRange::ZeroToOne ? T{0} : T{-1};

        const T scale_z = sign * ((T{1} - depth_min) / (far_plane - near_plane));
        const T offset_z = ((depth_min * far_plane) - near_plane) / (far_plane - near_plane);

        return Matrix<4, 4, T, Layout> {
            scale_x, T{0}, T{0}, offset_x,
            T{0}, scale_y, T{0}, offset_y,
            T{0}, T{0}, scale_z, offset_z,
            T{0}, T{0}, T{0}, T{1}
        };
    }
}