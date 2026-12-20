#include <genesis/vectors/vector_traits.hpp>
#include <genesis/vectors/vector.hpp>

#include <genesis/vectors/vector2.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector4.hpp>

#include <type_traits>
#include <concepts>
#include <cstddef>
#include <utility>

using namespace genesis::math;

using ConstVector3iRef = const Vector3i&;

template<std::size_t N, typename T>
concept ValidVector = requires {
    typename Vector<N, T>;
};

template<typename V, typename S>
concept VectorScalarCompatible = requires (V& v, const V& a, S scalar) {
    { v *= scalar } noexcept -> std::same_as<V&>;
    { v /= scalar } noexcept -> std::same_as<V&>;
    { a * scalar } noexcept -> std::same_as<V>;
    { scalar * a } noexcept -> std::same_as<V>;
    { a / scalar } noexcept -> std::same_as<V>;
};

template<typename V, typename S>
concept VectorScalarIncompatible = 
    !requires(V& v, S scalar) { v *= scalar; }
    && !requires(V& v, S scalar) { v /= scalar; }
    && !requires(const V& v, S scalar) { v * scalar; }
    && !requires(const V& v, S scalar) { scalar * v; }
    && !requires(const V& v, S scalar) { v / scalar; };

template<typename V>
concept HasCross = requires (const V& a, const V& b) {
    { a.cross(b) } noexcept -> std::same_as<Vector<3, typename V::real_type>>;
};

template<typename V>
concept HasNormalize = requires (V& v) {
    { v.normalize() } noexcept -> std::same_as<V&>;
};

template<typename V>
concept HasApproxEqual = requires (const V& a, const V& b) {
    { a.approx_equal(b) } noexcept -> std::same_as<bool>;
};

template<typename V>
concept HasUnaryNegation = requires (const V& v) {
    { -v } noexcept -> std::same_as<V>;
};

static_assert(
    ValidVector<2, float>
    && ValidVector<3, float>
    && ValidVector<4, float>,
    "Vector must support dimensions 2, 3 and 4"
);

static_assert(
    !ValidVector<0, float>
    && !ValidVector<1, float>
    && !ValidVector<5, float>,
    "Vector must reject unsupported dimensions"
);

static_assert(
    ValidVector<3, float>
    && ValidVector<3, double>
    && ValidVector<3, long double>
    && ValidVector<3, int>
    && ValidVector<3, unsigned int>,
    "Vector must support valid numeric component types"
);

static_assert(
    !ValidVector<3, void>
    && !ValidVector<3, bool>
    && !ValidVector<3, int*>,
    "Vector must reject unsupported component types"
);

static_assert(
    VectorScalarCompatible<Vector2i, int>
    && VectorScalarCompatible<Vector3i, short>
    && VectorScalarCompatible<Vector2, int>
    && VectorScalarCompatible<Vector3d, float>,
    "Vector scalar operators must support compatible numeric types"
);

static_assert(
    VectorScalarIncompatible<Vector2i, float>
    && VectorScalarIncompatible<Vector3i, double>
    && VectorScalarIncompatible<Vector4, bool>
    && VectorScalarIncompatible<Vector4, char>,
    "Vector scalar operators must reject incompatible scalar types"
);

static_assert(
    HasCross<Vector<3, float>>
    && HasCross<Vector<3, double>>
    && HasCross<Vector<3, int>>
    && HasCross<Vector<3, unsigned int>>,
    "Cross product must support three-dimensional numeric vectors"
);

static_assert(
    !HasCross<Vector<2, float>>
    && !HasCross<Vector<4, float>>
    && !HasCross<Vector<2, int>>
    && !HasCross<Vector<4, int>>,
    "Cross product must reject non-three-dimensional vectors"
);

static_assert(
    HasNormalize<Vector<2, float>>
    && HasNormalize<Vector<3, double>>
    && HasNormalize<Vector<4, long double>>,
    "In-place normalization must support floating-point vectors"
);

static_assert(
    !HasNormalize<Vector<2, int>>
    && !HasNormalize<Vector<3, unsigned int>>
    && !HasNormalize<Vector<4, int>>,
    "In-place normalization must reject integral vectors"
);

static_assert(
    HasApproxEqual<Vector<2, float>>
    && HasApproxEqual<Vector<3, double>>
    && HasApproxEqual<Vector<4, long double>>,
    "Approximate equality must support floating-point vectors"
);

static_assert(
    !HasApproxEqual<Vector<2, int>>
    && !HasApproxEqual<Vector<3, unsigned int>>
    && !HasApproxEqual<Vector<4, int>>,
    "Approximate equality must reject integral vectors"
);

static_assert(
    HasUnaryNegation<Vector<2, float>>
    && HasUnaryNegation<Vector<3, double>>
    && HasUnaryNegation<Vector<4, int>>,
    "Unary negation must support signed vector component types"
);

static_assert(
    !HasUnaryNegation<Vector<2, unsigned int>>
    && !HasUnaryNegation<Vector<3, unsigned int>>
    && !HasUnaryNegation<Vector<4, unsigned int>>,
    "Unary negation must reject unsigned vector component types"
);

static_assert(
    std::is_constructible_v<Vector<2>>
    && std::is_constructible_v<Vector<2>, int, int>
    && std::is_constructible_v<Vector<3, double>, float, int, double>
    && std::is_constructible_v<Vector<4, int>, int, int, int, int>,
    "Vector must support default construction and valid numeric arguments"
);

static_assert(
    !std::is_constructible_v<Vector<2>, int>
    && !std::is_constructible_v<Vector<2>, int, const char*>
    && !std::is_constructible_v<Vector<3>, int, int>
    && !std::is_constructible_v<Vector<4>, int, int, int, int, int>,
    "Vector must reject incorrect argument counts and unsupported argument types"
);

static_assert(
    std::is_constructible_v<Vector2i, int, int>
    && std::is_constructible_v<Vector2i, short, long>
    && std::is_constructible_v<Vector2, int, float>
    && std::is_constructible_v<Vector3d, float, double, int>
    && !std::is_constructible_v<Vector2i, float, float>
    && !std::is_constructible_v<Vector3i, int, float, int>,
    "Vector constructor must reject floating-point arguments for integral component types"
);

static_assert(
    IsVector<Vector<2>>::value
    && IsVector<Vector<3, double>>::value
    && IsVector<Vector<4, int>>::value
    && !IsVector<int>::value
    && !IsVector<float>::value
    && !IsVector<const Vector<3>>::value,
    "IsVector must correctly identify vector template specializations"
);

static_assert(
    VectorLike<Vector<3>>
    && VectorLike<const Vector<3>>
    && VectorLike<Vector<3>&>
    && VectorLike<const Vector<3>&>
    && VectorLike<Vector<3>&&>
    && VectorLike<volatile Vector<3>>
    && !VectorLike<int>,
    "VectorLike must recognize vector types regardless of cv-ref qualifiers"
);

static_assert(
    std::same_as<VectorType_t<2>, Vector<2, float>>
    && std::same_as<VectorType_t<3, int>, Vector<3, int>>
    && std::same_as<VectorType_t<4, double>, Vector<4, double>>,
    "VectorType_t must resolve to the corresponding vector specialization"
);

static_assert(
    std::same_as<Vector2, Vector<2, float>>
    && std::same_as<Vector2i, Vector<2, int>>
    && std::same_as<Vector2d, Vector<2, double>>
    && std::same_as<Vector3, Vector<3, float>>
    && std::same_as<Vector3i, Vector<3, int>>
    && std::same_as<Vector3d, Vector<3, double>>
    && std::same_as<Vector4, Vector<4, float>>
    && std::same_as<Vector4i, Vector<4, int>>
    && std::same_as<Vector4d, Vector<4, double>>,
    "Public vector aliases must resolve to their corresponding specializations"
);

static_assert(
    std::same_as<Vector2::value_type, float>
    && std::same_as<Vector2::real_type, float>
    && std::same_as<Vector3d::value_type, double>
    && std::same_as<Vector3d::real_type, double>
    && std::same_as<Vector4i::value_type, int>
    && std::same_as<Vector4i::real_type, double>
    && std::same_as<Vector<3, unsigned int>::value_type, unsigned int>
    && std::same_as<Vector<3, unsigned int>::real_type, double>
    && std::same_as<Vector<4, long double>::value_type, long double>
    && std::same_as<Vector<4, long double>::real_type, long double>,
    "Vector metadata must preserve component types and promote integral geometry types"
);

static_assert(
    std::same_as<decltype(std::declval<ConstVector3iRef>().magnitude_squared()), double>
    && std::same_as<decltype(std::declval<ConstVector3iRef>().magnitude()), double>
    && std::same_as<decltype(std::declval<ConstVector3iRef>().distance_squared(std::declval<ConstVector3iRef>())), double>
    && std::same_as<decltype(std::declval<ConstVector3iRef>().distance(std::declval<ConstVector3iRef>())), double>
    && std::same_as<decltype(std::declval<ConstVector3iRef>().dot(std::declval<ConstVector3iRef>())), double>
    && std::same_as<decltype(std::declval<ConstVector3iRef>().normalized()), Vector3d>,
    "Integral vector geometry operations must return promoted floating-point types"
);