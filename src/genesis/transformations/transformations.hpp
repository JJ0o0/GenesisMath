#pragma once

#include <genesis/transformations/conventions.hpp>
#include <genesis/utilities/approx_equal.hpp>
#include <genesis/quaternions/quaternion.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/utilities/constants.hpp>
#include <genesis/concepts/numeric.hpp>
#include <genesis/matrices/matrix.hpp>
#include <genesis/vectors/vector.hpp>

#include <stdexcept>
#include <concepts>
#include <optional>
#include <cstddef>
#include <cmath>

/**
 * @file transformations.hpp
 * @brief Provides geometric transformations and projection operations.
 *
 * Includes affine transformation construction, TRS decomposition,
 * point, direction and normal transformations, view matrices,
 * and perspective and orthographic projections.
 *
 * @since 0.5.0
 */

namespace genesis::math {
    /**
     * @brief Represents the components of a TRS transformation.
     *
     * Stores the translation, rotation, and scaling components
     * of a three-dimensional affine transformation.
     *
     * @tparam T Floating-point component type. Defaults to float.
     *
     * @note Default construction represents the identity transformation.
     * @note Const-qualified and volatile-qualified component types are not supported.
     * @see trs
     * @see decompose_trs
     *
     * @since 0.5.0
     */
    template<std::floating_point T = float>
    requires(Numeric<T>)
    struct TrsComponents {
        Vector<3, T> position {}; ///< Translation along each axis. @since 0.5.0
        Quaternion<T> orientation {}; ///< Rotation represented by a quaternion. @since 0.5.0
        Vector<3, T> scale { T{1}, T{1}, T{1} }; ///< Scaling factors along each axis. @since 0.5.0
    };

    /**
     * @brief Constructs a three-dimensional translation matrix.
     *
     * The resulting homogeneous transformation matrix is:
     *
     * \f[
     * \begin{bmatrix}
     * 1 & 0 & 0 & t_x \\
     * 0 & 1 & 0 & t_y \\
     * 0 & 0 & 1 & t_z \\
     * 0 & 0 & 0 & 1
     * \end{bmatrix}
     * \f]
     *
     * @tparam Layout Matrix storage layout. Defaults to column-major.
     * @tparam T Floating-point component type.
     * @param offset Translation along each axis.
     * @return A 4x4 homogeneous translation matrix.
     *
     * @note A zero offset produces the identity matrix.
     * @note Translation affects points but not directions.
     *
     * @since 0.5.0
     */
    template<MatrixLayout Layout = MatrixLayout::ColumnMajor, std::floating_point T>
    constexpr Matrix<4, 4, T, Layout> translation(const Vector<3, T>& offset) noexcept {
        auto result = Matrix<4, 4, T, Layout>::identity();
        result(0, 3) = offset.x;
        result(1, 3) = offset.y;
        result(2, 3) = offset.z;

        return result;
    }

    /**
     * @brief Constructs a three-dimensional scaling matrix.
     *
     * The resulting homogeneous transformation matrix is:
     *
     * \f[
     * \begin{bmatrix}
     * s_x & 0 & 0 & 0 \\
     * 0 & s_y & 0 & 0 \\
     * 0 & 0 & s_z & 0 \\
     * 0 & 0 & 0 & 1
     * \end{bmatrix}
     * \f]
     *
     * @tparam Layout Matrix storage layout. Defaults to column-major.
     * @tparam T Floating-point component type.
     * @param factors Scaling factors along each axis.
     * @return A 4x4 homogeneous scaling matrix.
     *
     * @note Unit scaling factors produce the identity matrix.
     * @note Negative scaling factors reflect the corresponding axes.
     * @note Zero scaling factors produce a singular transformation.
     *
     * @since 0.5.0
     */
    template<MatrixLayout Layout = MatrixLayout::ColumnMajor, std::floating_point T>
    constexpr Matrix<4, 4, T, Layout> scaling(const Vector<3, T>& factors) noexcept {
        auto result = Matrix<4, 4, T, Layout>::identity();
        result(0, 0) = factors.x;
        result(1, 1) = factors.y;
        result(2, 2) = factors.z;

        return result;
    }

    /**
     * @brief Constructs a three-dimensional rotation matrix.
     *
     * Converts a quaternion into a homogeneous rotation matrix.
     *
     * @tparam Layout Matrix storage layout. Defaults to column-major.
     * @tparam T Floating-point component type.
     * @param quaternion Quaternion representing the rotation.
     * @return A 4x4 homogeneous rotation matrix.
     *
     * @throws std::domain_error If the computed squared magnitude
     * of the quaternion is zero.
     *
     * @note The quaternion does not need to be normalized.
     * @note Rotation follows the right-hand rule and uses column vectors.
     * @see Quaternion::to_matrix4
     *
     * @since 0.5.0
     */
    template<MatrixLayout Layout = MatrixLayout::ColumnMajor, std::floating_point T>
    constexpr Matrix<4, 4, T, Layout> rotation(const Quaternion<T>& quaternion) {
        return quaternion.template to_matrix4<Layout>();
    }

    /**
     * @brief Constructs a combined translation, rotation, and scaling matrix.
     *
     * The resulting transformation is computed as:
     *
     * \f[
     * M = T R S
     * \f]
     *
     * When applied to a column vector, scaling is performed first,
     * followed by rotation and translation.
     *
     * @tparam Layout Matrix storage layout. Defaults to column-major.
     * @tparam T Floating-point component type.
     * @param position Translation along each axis.
     * @param orientation Quaternion representing the rotation.
     * @param scale Scaling factors along each axis.
     * @return A 4x4 homogeneous affine transformation matrix.
     *
     * @throws std::domain_error If the computed squared magnitude
     * of the orientation quaternion is zero.
     *
     * @note The transformation is constructed directly without
     *       performing general matrix multiplication.
     * @warning Non-finite input components are not explicitly handled.
     *
     * @see translation
     * @see rotation
     * @see scaling
     * @see decompose_trs
     *
     * @since 0.5.0
     */
    template<MatrixLayout Layout = MatrixLayout::ColumnMajor, std::floating_point T>
    constexpr Matrix<4, 4, T, Layout> trs(
        const Vector<3, T>& position,
        const Quaternion<T>& orientation,
        const Vector<3, T>& scale
    ) {
        auto result = rotation<Layout, T>(orientation);
        for (std::size_t row = 0; row < 3; row++) { 
            result(row, 0) *= scale.x;
            result(row, 1) *= scale.y; 
            result(row, 2) *= scale.z;
        }

        result(0, 3) = position.x;
        result(1, 3) = position.y;
        result(2, 3) = position.z;

        return result;
    }

    /**
     * @brief Decomposes an affine matrix into its TRS components.
     *
     * Extracts translation from the last column and scaling from
     * the magnitudes of the three basis vectors.
     *
     * The normalized basis vectors are used to reconstruct
     * the rotation quaternion.
     *
     * @tparam Layout Matrix storage layout.
     * @tparam T Floating-point component type.
     * @param matrix Affine transformation matrix to decompose.
     * @return The extracted transformation components, or std::nullopt
     * if the matrix cannot be decomposed into supported TRS components.
     *
     * @note The last row must be exactly (0, 0, 0, 1).
     * @note Non-finite matrix components and zero or non-finite
     * computed scaling factors are rejected.
     * @note The extracted basis vectors must be approximately
     * orthonormal. Matrices containing unsupported shear are rejected.
     * @note Reflections are represented by assigning a negative
     * scaling factor to the X axis.
     * @note The resulting orientation quaternion is normalized.
     * @note TRS decomposition is not necessarily unique.
     *
     * @warning Extreme component values may cause overflow,
     * underflow, or a loss of numerical accuracy.
     *
     * @see TrsComponents
     * @see trs
     *
     * @since 0.5.0
     */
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

        for (std::size_t row = 0; row < 3; row++) {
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

    /**
     * @brief Transforms a three-dimensional point.
     *
     * The point is represented in homogeneous coordinates with
     * its fourth component equal to one:
     *
     * \f[
     * p' = M
     * \begin{bmatrix}
     * x \\ y \\ z \\ 1
     * \end{bmatrix}
     * \f]
     *
     * @tparam Layout Matrix storage layout.
     * @tparam T Floating-point component type.
     * @param matrix Transformation matrix.
     * @param point Point to transform.
     * @return The first three components of the transformed point.
     *
     * @note Translation affects the resulting point.
     * @note Homogeneous division is not performed.
     * @see project_point
     * @see transform_direction
     *
     * @since 0.5.0
     */
    template<MatrixLayout Layout = MatrixLayout::ColumnMajor, std::floating_point T>
    constexpr Vector<3, T> transform_point(
        const Matrix<4, 4, T, Layout>& matrix,
        const Vector<3, T>& point
    ) noexcept {
        const Vector<4, T> vec4 { point.x, point.y, point.z, T{1} };
        const Vector<4, T> result = matrix * vec4;
        return { result.x, result.y, result.z };
    }

    /**
     * @brief Transforms a three-dimensional direction vector.
     *
     * The direction is represented in homogeneous coordinates with
     * its fourth component equal to zero:
     *
     * \f[
     * d' = M
     * \begin{bmatrix}
     * x \\ y \\ z \\ 0
     * \end{bmatrix}
     * \f]
     *
     * @tparam Layout Matrix storage layout.
     * @tparam T Floating-point component type.
     * @param matrix Transformation matrix.
     * @param direction Direction vector to transform.
     * @return The first three components of the transformed direction.
     *
     * @note Translation does not affect the resulting direction.
     * @note The resulting direction is not automatically normalized.
     * @note Homogeneous division is not performed.
     *
     * @see transform_point
     * @see transform_normal
     *
     * @since 0.5.0
     */
    template<MatrixLayout Layout = MatrixLayout::ColumnMajor, std::floating_point T>
    constexpr Vector<3, T> transform_direction(
        const Matrix<4, 4, T, Layout>& matrix,
        const Vector<3, T>& direction
    ) noexcept {
        const Vector<4, T> vec4 { direction.x, direction.y, direction.z, T{0} };
        const Vector<4, T> result = matrix * vec4;
        return { result.x, result.y, result.z };
    }

    /**
     * @brief Transforms a three-dimensional surface normal.
     *
     * Applies the inverse transpose of the upper-left 3x3
     * linear block of the transformation matrix:
     *
     * \f[
     * n' = (A^{-1})^T n
     * \f]
     *
     * where A represents the linear transformation.
     *
     * This preserves the perpendicular relationship between
     * a surface normal and its transformed tangent vectors.
     *
     * @tparam Layout Matrix storage layout.
     * @tparam T Floating-point component type.
     * @param matrix Transformation matrix.
     * @param normal Normal vector to transform.
     * @return The transformed normal, or std::nullopt if
     * the linear block cannot be inverted.
     *
     * @note Translation does not affect the resulting normal.
     * @note The resulting normal is not automatically normalized.
     * @note Supports non-uniform scaling and invertible shear
     * transformations.
     *
     * @see transform_direction
     * @see Matrix::inverse
     *
     * @since 0.5.0
     */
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

    /**
     * @brief Transforms a point and performs homogeneous division.
     *
     * First computes the homogeneous coordinates:
     *
     * \f[
     * \begin{bmatrix}
     * x' \\ y' \\ z' \\ w'
     * \end{bmatrix}
     * =
     * M
     * \begin{bmatrix}
     * x \\ y \\ z \\ 1
     * \end{bmatrix}
     * \f]
     *
     * The resulting Cartesian coordinates are computed as:
     *
     * \f[
     * p' =
     * \begin{bmatrix}
     * x'/w' \\ y'/w' \\ z'/w'
     * \end{bmatrix}
     * \f]
     *
     * @tparam Layout Matrix storage layout.
     * @tparam T Floating-point component type.
     * @param matrix Transformation or projection matrix.
     * @param point Point to project.
     * @return The projected Cartesian coordinates, or
     * std::nullopt if the resulting homogeneous component is zero.
     *
     * @note Does not perform clipping or viewport transformation.
     * @note Negative homogeneous components are not rejected.
     *
     * @warning Values close to zero in the homogeneous component
     * may cause a loss of numerical accuracy.
     *
     * @see transform_point
     * @see perspective
     * @see orthographic
     *
     * @since 0.5.0
     */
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

    /**
     * @brief Constructs a view matrix from a camera position and target.
     *
     * Constructs an orthonormal camera basis from the viewing
     * direction and the supplied up vector.
     *
     * The resulting matrix transforms world-space coordinates
     * into view-space coordinates.
     *
     * @tparam Layout Matrix storage layout. Defaults to column-major.
     * @tparam Hand Coordinate system handedness. Defaults to right-handed.
     * @tparam T Floating-point component type.
     * @param eye Camera position in world space.
     * @param target Point towards which the camera is directed.
     * @param up Reference vector defining the camera's upward orientation.
     * @return A 4x4 view transformation matrix.
     *
     * @throws std::domain_error If the computed viewing direction
     * has zero squared magnitude.
     * @throws std::domain_error If the computed right vector
     * has zero squared magnitude.
     *
     * @note The supplied up vector does not need to be normalized.
     * @note In right-handed view space, the camera faces the negative Z axis.
     * @note In left-handed view space, the camera faces the positive Z axis.
     * @note The camera position maps to the view-space origin.
     *
     * @warning Nearly parallel viewing and up vectors may affect
     * numerical accuracy.
     *
     * @see Handedness
     *
     * @since 0.5.0
     */
    template<MatrixLayout Layout = MatrixLayout::ColumnMajor, Handedness Hand = Handedness::RightHanded, std::floating_point T>
    requires (Hand == Handedness::RightHanded || Hand == Handedness::LeftHanded)
    Matrix<4, 4, T, Layout> look_at(
        const Vector<3, T>& eye,
        const Vector<3, T>& target,
        const Vector<3, T>& up
    ) {
        Vector<3, T> forward = target - eye;
        const T forward_mag_sqrd = forward.magnitude_squared();
        if (forward_mag_sqrd == 0) {
            throw std::domain_error("Cannot construct a view matrix when eye and target coincide");
        }

        forward /= std::sqrt(forward_mag_sqrd);

        Vector<3, T> right = Hand == Handedness::RightHanded ? forward.cross(up) : up.cross(forward);
        const T right_mag_sqrd = right.magnitude_squared();
        if (right_mag_sqrd == 0) {
            throw std::domain_error("Cannot construct a view matrix with a zero or parallel up vector");
        }

        right /= std::sqrt(right_mag_sqrd);

        const Vector<3, T> camera_up = Hand == Handedness::RightHanded ? right.cross(forward) : forward.cross(right);

        constexpr T sign = Hand == Handedness::RightHanded ? T{-1} : T{1};
        return Matrix<4, 4, T, Layout>{
            right.x, right.y, right.z, -(right.dot(eye)),
            camera_up.x, camera_up.y, camera_up.z, -(camera_up.dot(eye)),
            forward.x * sign, forward.y * sign, forward.z * sign, -sign * (forward.dot(eye)),
            T{0}, T{0}, T{0}, T{1}
        };
    }

    /**
     * @brief Constructs a perspective projection matrix.
     *
     * Defines a symmetric perspective viewing frustum using
     * a vertical field of view, an aspect ratio, and near
     * and far clipping planes.
     *
     * The horizontal and vertical scaling factors are:
     *
     * \f[
     * s_y = \frac{1}{\tan(\theta/2)}
     * \f]
     *
     * \f[
     * s_x = \frac{s_y}{a}
     * \f]
     *
     * where theta is the vertical field of view and a is
     * the aspect ratio.
     *
     * @tparam Layout Matrix storage layout. Defaults to column-major.
     * @tparam Hand Coordinate system handedness. Defaults to right-handed.
     * @tparam Depth Normalized depth range. Defaults to [0, 1].
     * @tparam T Floating-point component type.
     * @param fov_y Vertical field of view in radians.
     * @param aspect_ratio Ratio of viewport width to height.
     * @param near_plane Positive distance to the near clipping plane.
     * @param far_plane Positive distance to the far clipping plane.
     * @return A 4x4 perspective projection matrix.
     *
     * @throws std::domain_error If the field of view is not
     * strictly between zero and pi radians.
     * @throws std::domain_error If the aspect ratio is not positive.
     * @throws std::domain_error If the near plane distance is not positive.
     * @throws std::domain_error If the far plane distance is not
     * greater than the near plane distance.
     * @throws std::domain_error If any parameter is non-finite.
     *
     * @note Near-plane depth maps to the lower bound of the
     * selected depth range, while far-plane depth maps to one.
     * @note Homogeneous division is required to obtain normalized
     * device coordinates.
     * @note No vertical-axis inversion is applied.
     *
     * @warning Extreme parameter values may affect numerical accuracy.
     *
     * @see Handedness
     * @see ClipDepthRange
     * @see project_point
     *
     * @since 0.5.0
     */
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
        if (fov_y <= T{0} || fov_y >= PI<T>) {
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

    /**
     * @brief Constructs an orthographic projection matrix.
     *
     * Maps an axis-aligned viewing volume into normalized device
     * coordinates without perspective foreshortening.
     *
     * The horizontal and vertical scaling factors are:
     *
     * \f[
     * s_x = \frac{2}{r-l}
     * \f]
     *
     * \f[
     * s_y = \frac{2}{t-b}
     * \f]
     *
     * where l, r, b, and t represent the left, right, bottom,
     * and top boundaries, respectively.
     *
     * @tparam Layout Matrix storage layout. Defaults to column-major.
     * @tparam Hand Coordinate system handedness. Defaults to right-handed.
     * @tparam Depth Normalized depth range. Defaults to [0, 1].
     * @tparam T Floating-point component type.
     * @param left Left boundary of the viewing volume.
     * @param right Right boundary of the viewing volume.
     * @param bottom Bottom boundary of the viewing volume.
     * @param top Top boundary of the viewing volume.
     * @param near_plane Near clipping plane parameter.
     * @param far_plane Far clipping plane parameter.
     * @return A 4x4 orthographic projection matrix.
     *
     * @throws std::domain_error If the right boundary is not
     * greater than the left boundary.
     * @throws std::domain_error If the top boundary is not
     * greater than the bottom boundary.
     * @throws std::domain_error If the far plane parameter is not
     * greater than the near plane parameter.
     * @throws std::domain_error If any parameter is non-finite.
     *
     * @note Near and far plane parameters may be negative.
     * @note Near-plane depth maps to the lower bound of the
     * selected depth range, while far-plane depth maps to one.
     * @note The homogeneous component remains one when
     * transforming a point.
     * @note No vertical-axis inversion is applied.
     *
     * @warning Extreme parameter values may affect numerical accuracy.
     *
     * @see Handedness
     * @see ClipDepthRange
     * @see perspective
     *
     * @since 0.5.0
     */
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