#include <genesis/transformations/transformations.hpp>
#include <genesis/transformations/conventions.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>
#include <genesis/vectors/vector4.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector2.hpp>
#include <genesis/vectors/vector.hpp>

#include <optional>
#include <concepts>

using namespace genesis::math;

template<typename T>
concept ValidTrsComponents = requires {
    typename TrsComponents<T>;
};

template<typename V, MatrixLayout Layout>
concept HasTranslation = requires (const V& offset) {
    { translation<Layout>(offset) } noexcept -> std::same_as<Matrix<4, 4, typename V::value_type, Layout>>;
};

template<typename V, MatrixLayout Layout>
concept HasScaling = requires (const V& factors) {
    { scaling<Layout>(factors) } noexcept -> std::same_as<Matrix<4, 4, typename V::value_type, Layout>>;
};

template<typename Q, MatrixLayout Layout>
concept HasRotation = requires (const Q& quaternion) {
    { rotation<Layout>(quaternion) } -> std::same_as<Matrix<4, 4, typename Q::value_type, Layout>>;
    requires (!noexcept(rotation<Layout>(quaternion)));
};

template<typename V, typename Q, MatrixLayout Layout>
concept HasTrs = requires (const V& position, const Q& orientation, const V& scale) {
    { trs<Layout>(position, orientation, scale) } -> std::same_as<Matrix<4, 4, typename V::value_type, Layout>>;
    requires (!noexcept(trs<Layout>(position, orientation, scale)));
};

template<typename M, typename V>
concept HasTransformPoint = requires (const M& matrix, const V& point) {
    { transform_point(matrix, point) } noexcept -> std::same_as<Vector<3, typename V::value_type>>;
};

template<typename M, typename V>
concept HasTransformDirection = requires (const M& matrix, const V& direction) {
    { transform_direction(matrix, direction) } noexcept -> std::same_as<Vector<3, typename V::value_type>>;
};

template<typename M, typename V>
concept HasTransformNormal = requires (const M& matrix, const V& normal) {
    { transform_normal(matrix, normal) } noexcept -> std::same_as<std::optional<Vector<3, typename V::value_type>>>;
};

template<typename V, MatrixLayout Layout, Handedness Hand>
concept HasLookAt = requires (const V& eye, const V& target, const V& up) {
    { look_at<Layout, Hand>(eye, target, up) } -> std::same_as<Matrix<4, 4, typename V::value_type, Layout>>;
    requires (!noexcept(look_at<Layout, Hand>(eye, target, up)));
};

template<typename T, MatrixLayout Layout, Handedness Hand, ClipDepthRange Depth>
concept HasPerspective = requires (const T fov_y, const T aspect_ratio, const T near_plane, const T far_plane) {
    { perspective<Layout, Hand, Depth>(fov_y, aspect_ratio, near_plane, far_plane) } -> std::same_as<Matrix<4, 4, T, Layout>>;
    requires (!noexcept(perspective<Layout, Hand, Depth>(fov_y, aspect_ratio, near_plane, far_plane)));
};

template<typename T, MatrixLayout Layout, Handedness Hand, ClipDepthRange Depth>
concept HasOrthographic = requires (const T left, const T right, const T bottom, const T top, const T near_plane, const T far_plane) {
    { orthographic<Layout, Hand, Depth>(left, right, bottom, top, near_plane, far_plane) } -> std::same_as<Matrix<4, 4, T, Layout>>;
    requires (!noexcept(orthographic<Layout, Hand, Depth>(left, right, bottom, top, near_plane, far_plane)));
};

template<typename M, typename V>
concept HasProjectPoint = requires (const M& matrix, const V& point) {
    { project_point(matrix, point) } noexcept -> std::same_as<std::optional<Vector<3, typename V::value_type>>>;
};

template<typename M>
concept HasDecomposeTrs = requires (const M& matrix) {
    { decompose_trs(matrix) } -> std::same_as<std::optional<TrsComponents<typename M::value_type>>>;
    requires (!noexcept(decompose_trs(matrix)));
};

static_assert(
    ValidTrsComponents<float>
    && ValidTrsComponents<double>
    && ValidTrsComponents<long double>,
    "TrsComponents must support floating-point component types"
);

static_assert(
    !ValidTrsComponents<int>
    && !ValidTrsComponents<unsigned int>
    && !ValidTrsComponents<bool>
    && !ValidTrsComponents<void>
    && !ValidTrsComponents<float*>
    && !ValidTrsComponents<const float>
    && !ValidTrsComponents<volatile float>
    && !ValidTrsComponents<const volatile double>,
    "TrsComponents must reject non-floating-point component types"
);

static_assert(
    HasTranslation<Vector<3, float>, MatrixLayout::ColumnMajor>
    && HasTranslation<Vector<3, double>, MatrixLayout::RowMajor>
    && HasTranslation<Vector<3, long double>, MatrixLayout::ColumnMajor>,
    "Translation must support three-dimensional floating-point vectors"
);

static_assert(
    !HasTranslation<Vector<2, float>, MatrixLayout::ColumnMajor>
    && !HasTranslation<Vector<4, float>, MatrixLayout::ColumnMajor>
    && !HasTranslation<Vector<3, int>, MatrixLayout::ColumnMajor>
    && !HasTranslation<Vector<3, unsigned int>, MatrixLayout::RowMajor>,
    "Translation must reject unsupported vector dimensions and component types"
);

static_assert(
    !HasTranslation<Vector<3, float>, static_cast<MatrixLayout>(42)>,
    "Translation must reject invalid matrix layouts"
);

static_assert(
    HasScaling<Vector<3, float>, MatrixLayout::ColumnMajor>
    && HasScaling<Vector<3, double>, MatrixLayout::RowMajor>
    && HasScaling<Vector<3, long double>, MatrixLayout::ColumnMajor>,
    "Scaling must support three-dimensional floating-point vectors"
);

static_assert(
    !HasScaling<Vector<2, float>, MatrixLayout::ColumnMajor>
    && !HasScaling<Vector<4, float>, MatrixLayout::ColumnMajor>
    && !HasScaling<Vector<3, int>, MatrixLayout::ColumnMajor>
    && !HasScaling<Vector<3, unsigned int>, MatrixLayout::RowMajor>,
    "Scaling must reject unsupported vector dimensions and component types"
);

static_assert(
    !HasScaling<Vector<3, float>, static_cast<MatrixLayout>(42)>,
    "Scaling must reject invalid matrix layouts"
);

static_assert(
    HasRotation<Quaternion<float>, MatrixLayout::ColumnMajor>
    && HasRotation<Quaternion<double>, MatrixLayout::RowMajor>
    && HasRotation<Quaternion<long double>, MatrixLayout::ColumnMajor>,
    "Rotation must support floating-point quaternions"
);

static_assert(
    !HasRotation<Vector<3, float>, MatrixLayout::ColumnMajor>
    && !HasRotation<Vector<4, float>, MatrixLayout::ColumnMajor>
    && !HasRotation<float, MatrixLayout::RowMajor>
    && !HasRotation<int, MatrixLayout::RowMajor>,
    "Rotation must reject non-quaternion arguments"
);

static_assert(
    !HasRotation<Quaternion<float>, static_cast<MatrixLayout>(42)>,
    "Rotation must reject invalid matrix layouts"
);

static_assert(
    HasTrs<Vector<3, float>, Quaternion<float>, MatrixLayout::ColumnMajor>
    && HasTrs<Vector<3, double>, Quaternion<double>, MatrixLayout::RowMajor>
    && HasTrs<Vector<3, long double>, Quaternion<long double>, MatrixLayout::ColumnMajor>,
    "TRS must support compatible floating-point vectors and quaternions"
);

static_assert(
    !HasTrs<Vector<2, float>, Quaternion<float>, MatrixLayout::ColumnMajor>
    && !HasTrs<Vector<4, float>, Quaternion<float>, MatrixLayout::ColumnMajor>
    && !HasTrs<Vector<3, int>, Quaternion<float>, MatrixLayout::RowMajor>
    && !HasTrs<Vector<3, float>, Vector<4, float>, MatrixLayout::ColumnMajor>,
    "TRS must reject unsupported vector and orientation types"
);

static_assert(
    !HasTrs<Vector<3, float>, Quaternion<double>, MatrixLayout::ColumnMajor>
    && !HasTrs<Vector<3, double>, Quaternion<float>, MatrixLayout::RowMajor>,
    "TRS must reject mismatched component types"
);

static_assert(
    !HasTrs<Vector<3, float>, Quaternion<float>, static_cast<MatrixLayout>(42)>,
    "TRS must reject invalid matrix layouts"
);

static_assert(
    HasTransformPoint<Matrix4x4, Vector3>
    && HasTransformPoint<Matrix<4, 4, double, MatrixLayout::RowMajor>, Vector3d>
    && HasTransformPoint<Matrix<4, 4, long double>, Vector<3, long double>>,
    "Point transformation must support compatible floating-point matrices and vectors"
);

static_assert(
    !HasTransformPoint<Matrix3x3, Vector3>
    && !HasTransformPoint<Matrix<4, 3>, Vector3>
    && !HasTransformPoint<Matrix4x4, Vector2>
    && !HasTransformPoint<Matrix4x4, Vector4>
    && !HasTransformPoint<Matrix<4, 4, int>, Vector3i>,
    "Point transformation must reject unsupported dimensions and component types"
);

static_assert(
    !HasTransformPoint<Matrix4x4, Vector3d>
    && !HasTransformPoint<Matrix<4, 4, double>, Vector3>,
    "Point transformation must reject mismatched component types"
);

static_assert(
    HasTransformDirection<Matrix4x4, Vector3>
    && HasTransformDirection<Matrix<4, 4, double, MatrixLayout::RowMajor>, Vector3d>
    && HasTransformDirection<Matrix<4, 4, long double>, Vector<3, long double>>,
    "Direction transformation must support compatible floating-point matrices and vectors"
);

static_assert(
    !HasTransformDirection<Matrix3x3, Vector3>
    && !HasTransformDirection<Matrix<4, 3>, Vector3>
    && !HasTransformDirection<Matrix4x4, Vector2>
    && !HasTransformDirection<Matrix4x4, Vector4>
    && !HasTransformDirection<Matrix<4, 4, int>, Vector3i>,
    "Direction transformation must reject unsupported dimensions and component types"
);

static_assert(
    !HasTransformDirection<Matrix4x4, Vector3d>
    && !HasTransformDirection<Matrix<4, 4, double>, Vector3>,
    "Direction transformation must reject mismatched component types"
);

static_assert(
    HasTransformNormal<Matrix4x4, Vector3>
    && HasTransformNormal<Matrix<4, 4, double, MatrixLayout::RowMajor>, Vector3d>
    && HasTransformNormal<Matrix<4, 4, long double>, Vector<3, long double>>,
    "Normal transformation must support compatible floating-point matrices and vectors"
);

static_assert(
    !HasTransformNormal<Matrix3x3, Vector3>
    && !HasTransformNormal<Matrix<4, 3>, Vector3>
    && !HasTransformNormal<Matrix4x4, Vector2>
    && !HasTransformNormal<Matrix4x4, Vector4>
    && !HasTransformNormal<Matrix<4, 4, int>, Vector3i>,
    "Normal transformation must reject unsupported dimensions and component types"
);

static_assert(
    !HasTransformNormal<Matrix4x4, Vector3d>
    && !HasTransformNormal<Matrix<4, 4, double>, Vector3>,
    "Normal transformation must reject mismatched component types"
);

static_assert(
    HasLookAt<Vector3, MatrixLayout::ColumnMajor, Handedness::RightHanded>
    && HasLookAt<Vector3, MatrixLayout::RowMajor, Handedness::LeftHanded>
    && HasLookAt<Vector3d, MatrixLayout::RowMajor, Handedness::RightHanded>
    && HasLookAt<Vector<3, long double>, MatrixLayout::ColumnMajor, Handedness::LeftHanded>,
    "Look-at must support floating-point vectors and valid coordinate conventions"
);

static_assert(
    !HasLookAt<Vector2, MatrixLayout::ColumnMajor, Handedness::RightHanded>
    && !HasLookAt<Vector4, MatrixLayout::ColumnMajor, Handedness::LeftHanded>
    && !HasLookAt<Vector3i, MatrixLayout::RowMajor, Handedness::RightHanded>,
    "Look-at must reject unsupported vector dimensions and component types"
);

static_assert(
    !HasLookAt<Vector3, static_cast<MatrixLayout>(42), Handedness::RightHanded>
    && !HasLookAt<Vector3, MatrixLayout::ColumnMajor, static_cast<Handedness>(42)>,
    "Look-at must reject invalid matrix layouts and handedness values"
);

static_assert(
    HasPerspective<float, MatrixLayout::ColumnMajor, Handedness::RightHanded, ClipDepthRange::ZeroToOne>
    && HasPerspective<float, MatrixLayout::RowMajor, Handedness::RightHanded, ClipDepthRange::NegativeOneToOne>
    && HasPerspective<double, MatrixLayout::ColumnMajor, Handedness::LeftHanded, ClipDepthRange::ZeroToOne>
    && HasPerspective<long double, MatrixLayout::RowMajor, Handedness::LeftHanded, ClipDepthRange::NegativeOneToOne>,
    "Perspective projection must support valid floating-point types and projection conventions"
);

static_assert(
    !HasPerspective<int, MatrixLayout::ColumnMajor, Handedness::RightHanded, ClipDepthRange::ZeroToOne>
    && !HasPerspective<unsigned int, MatrixLayout::RowMajor, Handedness::LeftHanded, ClipDepthRange::NegativeOneToOne>
    && !HasPerspective<bool, MatrixLayout::ColumnMajor, Handedness::RightHanded, ClipDepthRange::ZeroToOne>,
    "Perspective projection must reject non-floating-point component types"
);

static_assert(
    !HasPerspective<float, static_cast<MatrixLayout>(42), Handedness::RightHanded, ClipDepthRange::ZeroToOne>
    && !HasPerspective<float, MatrixLayout::ColumnMajor, static_cast<Handedness>(42), ClipDepthRange::ZeroToOne>
    && !HasPerspective<float, MatrixLayout::ColumnMajor, Handedness::RightHanded, static_cast<ClipDepthRange>(42)>,
    "Perspective projection must reject invalid projection conventions"
);

static_assert(
    HasOrthographic<float, MatrixLayout::ColumnMajor, Handedness::RightHanded, ClipDepthRange::ZeroToOne>
    && HasOrthographic<float, MatrixLayout::RowMajor, Handedness::RightHanded, ClipDepthRange::NegativeOneToOne>
    && HasOrthographic<double, MatrixLayout::ColumnMajor, Handedness::LeftHanded, ClipDepthRange::ZeroToOne>
    && HasOrthographic<long double, MatrixLayout::RowMajor, Handedness::LeftHanded, ClipDepthRange::NegativeOneToOne>,
    "Orthographic projection must support valid floating-point types and projection conventions"
);

static_assert(
    !HasOrthographic<int, MatrixLayout::ColumnMajor, Handedness::RightHanded, ClipDepthRange::ZeroToOne>
    && !HasOrthographic<unsigned int, MatrixLayout::RowMajor, Handedness::LeftHanded, ClipDepthRange::NegativeOneToOne>
    && !HasOrthographic<bool, MatrixLayout::ColumnMajor, Handedness::RightHanded, ClipDepthRange::ZeroToOne>,
    "Orthographic projection must reject non-floating-point component types"
);

static_assert(
    !HasOrthographic<float, static_cast<MatrixLayout>(42), Handedness::RightHanded, ClipDepthRange::ZeroToOne>
    && !HasOrthographic<float, MatrixLayout::ColumnMajor, static_cast<Handedness>(42), ClipDepthRange::ZeroToOne>
    && !HasOrthographic<float, MatrixLayout::ColumnMajor, Handedness::RightHanded, static_cast<ClipDepthRange>(42)>,
    "Orthographic projection must reject invalid projection conventions"
);

static_assert(
    HasProjectPoint<Matrix4x4, Vector3>
    && HasProjectPoint<Matrix<4, 4, double, MatrixLayout::RowMajor>, Vector3d>
    && HasProjectPoint<Matrix<4, 4, long double>, Vector<3, long double>>,
    "Point projection must support compatible floating-point matrices and vectors"
);

static_assert(
    !HasProjectPoint<Matrix3x3, Vector3>
    && !HasProjectPoint<Matrix<4, 3>, Vector3>
    && !HasProjectPoint<Matrix4x4, Vector2>
    && !HasProjectPoint<Matrix4x4, Vector4>
    && !HasProjectPoint<Matrix<4, 4, int>, Vector3i>,
    "Point projection must reject unsupported dimensions and component types"
);

static_assert(
    !HasProjectPoint<Matrix4x4, Vector3d>
    && !HasProjectPoint<Matrix<4, 4, double>, Vector3>,
    "Point projection must reject mismatched component types"
);

static_assert(
    HasDecomposeTrs<Matrix4x4>
    && HasDecomposeTrs<Matrix<4, 4, double, MatrixLayout::RowMajor>>
    && HasDecomposeTrs<Matrix<4, 4, long double>>,
    "TRS decomposition must support 4x4 floating-point matrices"
);

static_assert(
    !HasDecomposeTrs<Matrix2x2>
    && !HasDecomposeTrs<Matrix3x3>
    && !HasDecomposeTrs<Matrix<3, 4>>
    && !HasDecomposeTrs<Matrix<4, 3>>
    && !HasDecomposeTrs<Matrix<5, 5>>,
    "TRS decomposition must reject unsupported matrix dimensions"
);

static_assert(
    !HasDecomposeTrs<Matrix<4, 4, int>>
    && !HasDecomposeTrs<Matrix<4, 4, unsigned int>>
    && !HasDecomposeTrs<Vector4>
    && !HasDecomposeTrs<Quaternion<float>>,
    "TRS decomposition must reject unsupported component and argument types"
);