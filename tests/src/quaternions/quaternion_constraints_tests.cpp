#include <genesis/quaternions/quaternion.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <type_traits>
#include <concepts>
#include <utility>
#include <cstddef>

using namespace genesis::math;

template<typename T>
concept ValidQuaternion = requires {
    typename Quaternion<T>;
};

template<typename Q>
concept HasQuaternionAccess = requires (Q& q, const Q& cq, std::size_t index) {
    { q[index] } noexcept -> std::same_as<typename Q::value_type&>;
    { cq[index] } noexcept -> std::same_as<const typename Q::value_type&>;
    { q.at(index) } -> std::same_as<typename Q::value_type&>;
    { cq.at(index) } -> std::same_as<const typename Q::value_type&>;

    requires (!noexcept(q.at(index)));
    requires (!noexcept(cq.at(index)));
};

template<typename Q>
concept HasQuaternionArithmetic = requires (Q& q, const Q& a, const Q& b, typename Q::value_type scalar) {
    { q += b } noexcept -> std::same_as<Q&>;
    { q -= b } noexcept -> std::same_as<Q&>;
    { q *= b } noexcept -> std::same_as<Q&>;
    { q *= scalar } noexcept -> std::same_as<Q&>;
    { q /= scalar } noexcept -> std::same_as<Q&>;
    { a + b } noexcept -> std::same_as<Q>;
    { a - b } noexcept -> std::same_as<Q>;
    { a * b } noexcept -> std::same_as<Q>;
    { a * scalar } noexcept -> std::same_as<Q>;
    { scalar * a } noexcept -> std::same_as<Q>;
    { a / scalar } noexcept -> std::same_as<Q>;
    { -a } noexcept -> std::same_as<Q>;
};

template<typename Q>
concept HasQuaternionGeometry = requires (Q& q, const Q& a, const Q& b) {
    { a.conjugated() } noexcept -> std::same_as<Q>;
    { a.magnitude_squared() } noexcept -> std::same_as<typename Q::value_type>;
    { a.magnitude() } noexcept -> std::same_as<typename Q::value_type>;
    { a.dot(b) } noexcept -> std::same_as<typename Q::value_type>;
    { a.normalized() } noexcept -> std::same_as<Q>;
    { q.normalize() } noexcept -> std::same_as<Q&>;
    { a.inverse() } -> std::same_as<Q>;

    requires (!noexcept(a.inverse()));
};

template<typename Q>
concept HasQuaternionComparison = requires (const Q& a, const Q& b, typename Q::value_type tolerance) {
    { a == b } noexcept -> std::same_as<bool>;
    { a != b } noexcept -> std::same_as<bool>;
    { a.approx_equal(b) } noexcept -> std::same_as<bool>;
    { a.approx_equal(b, tolerance, tolerance) } noexcept -> std::same_as<bool>;
};

template<typename Q>
concept HasQuaternionRotation = requires (const Q& q, const Vector<3, typename Q::value_type>& vector, typename Q::value_type angle) {
    { q.rotate(vector) } -> std::same_as<Vector<3, typename Q::value_type>>;
    { Q::from_axis_angle(vector, angle) } -> std::same_as<Q>;

    requires (!noexcept(q.rotate(vector)));
    requires (!noexcept(Q::from_axis_angle(vector, angle)));
};

template<typename Q, MatrixLayout Layout>
concept HasQuaternionConversion = requires (
    const Q& q, 
    const Matrix<3, 3, typename Q::value_type, Layout>& m3,
    const Matrix<4, 4, typename Q::value_type, Layout>& m4
) {
    { q.template to_matrix3<Layout>() } -> std::same_as<Matrix<3, 3, typename Q::value_type, Layout>>;
    { q.template to_matrix4<Layout>() } -> std::same_as<Matrix<4, 4, typename Q::value_type, Layout>>;
    { Q::from_matrix3(m3) } -> std::same_as<Q>;
    { Q::from_matrix4(m4) } -> std::same_as<Q>;

    requires (!noexcept(q.template to_matrix3<Layout>()));
    requires (!noexcept(q.template to_matrix4<Layout>()));
    requires (!noexcept(Q::from_matrix3(m3)));
    requires (!noexcept(Q::from_matrix4(m4)));
};

template<typename Q>
concept HasQuaternionInterpolation = requires (const Q& a, const Q& b, typename Q::value_type t) {
    { a.lerp(b, t) } noexcept -> std::same_as<Q>;
    { a.nlerp(b, t) } noexcept -> std::same_as<Q>;
    { a.slerp(b, t) } noexcept -> std::same_as<Q>;
}; 

static_assert(
    ValidQuaternion<float>
    && ValidQuaternion<double>
    && ValidQuaternion<long double>,
    "Quaternion must support floating-point component types"
);

static_assert(
    !ValidQuaternion<int>
    && !ValidQuaternion<unsigned int>
    && !ValidQuaternion<bool>
    && !ValidQuaternion<void>
    && !ValidQuaternion<float*>
    && !ValidQuaternion<const float>
    && !ValidQuaternion<volatile float>
    && !ValidQuaternion<const volatile float>,
    "Quaternion must reject non-floating-point component types"
);

static_assert(
    std::same_as<Quaternion<>, Quaternion<float>>,
    "Quaternion must use float as its default component type"
);

static_assert(
    std::same_as<Quaternion<float>::value_type, float>
    && std::same_as<Quaternion<double>::value_type, double>
    && std::same_as<Quaternion<long double>::value_type, long double>,
    "Quaternion must preserve its component type"
);

static_assert(
    Quaternion<float>::size() == 4
    && Quaternion<double>::size() == 4
    && Quaternion<long double>::size() == 4,
    "Quaternion must always contain four components"
);

static_assert(
    std::is_nothrow_default_constructible_v<Quaternion<float>>
    && std::is_nothrow_default_constructible_v<Quaternion<double>>
    && std::is_nothrow_constructible_v<Quaternion<float>, float, float, float, float>
    && std::is_nothrow_constructible_v<Quaternion<double>, double, double, double, double>,
    "Quaternion must support noexcept default and component-wise construction"
);

static_assert(
    !std::is_constructible_v<Quaternion<float>, float>
    && !std::is_constructible_v<Quaternion<float>, float, float>
    && !std::is_constructible_v<Quaternion<float>, float, float, float>
    && !std::is_constructible_v<Quaternion<float>, float, float, float, float, float>
    && !std::is_constructible_v<Quaternion<float>, float, float, float, const char*>,
    "Quaternion must reject invalid argument counts and unsupported argument types"
);

static_assert(
    HasQuaternionAccess<Quaternion<float>>
    && HasQuaternionAccess<Quaternion<double>>
    && HasQuaternionAccess<Quaternion<long double>>,
    "Quaternion component access must preserve const-correctness and exception guarantees"
);

static_assert(
    HasQuaternionArithmetic<Quaternion<float>>
    && HasQuaternionArithmetic<Quaternion<double>>
    && HasQuaternionArithmetic<Quaternion<long double>>,
    "Quaternion arithmetic must preserve return types and noexcept guarantees"
);

static_assert(
    HasQuaternionGeometry<Quaternion<float>>
    && HasQuaternionGeometry<Quaternion<double>>
    && HasQuaternionGeometry<Quaternion<long double>>,
    "Quaternion geometry operations must preserve return types and exception guarantees"
);

static_assert(
    HasQuaternionComparison<Quaternion<float>>
    && HasQuaternionComparison<Quaternion<double>>
    && HasQuaternionComparison<Quaternion<long double>>,
    "Quaternion comparisons must preserve return types and noexcept guarantees"
);

static_assert(
    HasQuaternionRotation<Quaternion<float>>
    && HasQuaternionRotation<Quaternion<double>>
    && HasQuaternionRotation<Quaternion<long double>>,
    "Quaternion rotation operations must preserve return types and exception guarantees"
);

static_assert(
    HasQuaternionConversion<Quaternion<float>, MatrixLayout::RowMajor>
    && HasQuaternionConversion<Quaternion<float>, MatrixLayout::ColumnMajor>
    && HasQuaternionConversion<Quaternion<double>, MatrixLayout::RowMajor>
    && HasQuaternionConversion<Quaternion<double>, MatrixLayout::ColumnMajor>
    && HasQuaternionConversion<Quaternion<long double>, MatrixLayout::RowMajor>
    && HasQuaternionConversion<Quaternion<long double>, MatrixLayout::ColumnMajor>,
    "Quaternion matrix conversions must preserve component types, layouts and exception guarantees"
);

static_assert(
    HasQuaternionInterpolation<Quaternion<float>>
    && HasQuaternionInterpolation<Quaternion<double>>
    && HasQuaternionInterpolation<Quaternion<long double>>,
    "Quaternion interpolation must preserve return types and noexcept guarantees"
);

static_assert(
    std::same_as<decltype(std::declval<const Quaternion<float>&>().to_matrix3()), Matrix<3, 3, float, MatrixLayout::ColumnMajor>>
    && std::same_as<decltype(std::declval<const Quaternion<float>&>().to_matrix4()), Matrix<4, 4, float, MatrixLayout::ColumnMajor>>,
    "Quaternion matrix conversions must use ColumnMajor by default"
);

static_assert(
    std::same_as<decltype(Quaternion<float>::identity()), Quaternion<float>>
    && std::same_as<decltype(Quaternion<double>::identity()), Quaternion<double>>
    && std::same_as<decltype(Quaternion<long double>::identity()), Quaternion<long double>>
    && noexcept(Quaternion<float>::identity())
    && noexcept(Quaternion<double>::identity())
    && noexcept(Quaternion<long double>::identity()),
    "Quaternion identity must preserve component types and noexcept guarantees"
);