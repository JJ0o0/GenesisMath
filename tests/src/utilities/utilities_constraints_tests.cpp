#include <genesis/utilities/interpolation.hpp>
#include <genesis/utilities/constants.hpp>
#include <genesis/utilities/geometry.hpp>
#include <genesis/utilities/angles.hpp>
#include <genesis/utilities/scalar.hpp>
#include <genesis/vectors/vector.hpp>

#include <type_traits>
#include <concepts>
#include <optional>
#include <cstddef>

using namespace genesis::math;

template<typename T>
concept HasConstants = requires {
    PI<T>; TWO_PI<T>; HALF_PI<T>; QUARTER_PI<T>;
    INV_PI<T>; INV_TWO_PI<T>; DEG_TO_RAD<T>; RAD_TO_DEG<T>;
    E<T>; SQRT_TWO<T>;
};

template<typename T>
concept HasDegreesToRadians = requires (T value) {
    { degrees_to_radians(value) } noexcept -> std::same_as<T>;
};

template<typename T>
concept HasRadiansToDegrees = requires (T value) {
    { radians_to_degrees(value) } noexcept -> std::same_as<T>;
};

template<typename T>
concept HasWrapAngle = requires (T value) {
    { wrap_angle(value) } noexcept -> std::same_as<T>;
};

template<typename T>
concept HasInverseLerp = requires (T value) {
    { inverse_lerp(value, value, value) } noexcept -> std::same_as<T>;
};

template<typename T>
concept HasRemap = requires (T value) {
    { remap(value, value, value, value, value) } noexcept -> std::same_as<T>;
};

template<typename T>
concept HasSmoothstep = requires (T value) {
    { smoothstep(value, value, value) } noexcept -> std::same_as<T>;
};

template<typename T>
concept HasSmootherstep = requires (T value) {
    { smootherstep(value, value, value) } noexcept -> std::same_as<T>;
};

template<typename T>
concept HasSaturate = requires (T value) {
    { saturate(value) } noexcept -> std::same_as<T>;
};

template<typename T>
constexpr bool supports_scalar_utilities =
    HasDegreesToRadians<T> && HasRadiansToDegrees<T> && HasWrapAngle<T>
    && HasInverseLerp<T> && HasRemap<T> && HasSmoothstep<T>
    && HasSmootherstep<T> && HasSaturate<T>;

template<typename T>
constexpr bool rejects_scalar_utilities =
    !HasDegreesToRadians<T> && !HasRadiansToDegrees<T> && !HasWrapAngle<T>
    && !HasInverseLerp<T> && !HasRemap<T> && !HasSmoothstep<T>
    && !HasSmootherstep<T> && !HasSaturate<T>;

template<typename T>
concept HasAnyConstant = requires { PI<T>; }
    || requires { TWO_PI<T>; } || requires { HALF_PI<T>; }
    || requires { QUARTER_PI<T>; } || requires { INV_PI<T>; }
    || requires { INV_TWO_PI<T>; } || requires { DEG_TO_RAD<T>; }
    || requires { RAD_TO_DEG<T>; } || requires { E<T>; }
    || requires { SQRT_TWO<T>; };

template<typename V, typename W>
concept HasAngleBetween = requires (const V& a, const W& b) {
    angle_between(a, b);
};

template<typename V, typename W>
concept HasReflect = requires (const V& a, const W& b) {
    reflect(a, b);
};

template<typename V, typename W>
concept HasProject = requires (const V& a, const W& b) {
    project(a, b);
};

template<typename V, typename W>
concept HasReject = requires (const V& a, const W& b) {
    reject(a, b);
};

template<typename V, typename W>
concept HasRefract = requires (const V& a, const W& b) {
    refract(a, b, 1.0);
};

template<typename V, typename W>
constexpr bool rejects_geometry =
    !HasAngleBetween<V, W> && !HasReflect<V, W>
    && !HasProject<V, W> && !HasReject<V, W> && !HasRefract<V, W>;

template<std::size_t N, Numeric T>
constexpr bool check_geometry_api() noexcept {
    using V = Vector<N, T>;
    using R = std::conditional_t<std::is_floating_point_v<T>, T, double>;
    using Result = std::optional<Vector<N, R>>;
    return requires (const V& a, const V& b, R eta) {
        { angle_between(a, b) } noexcept -> std::same_as<std::optional<R>>;
        { reflect(a, b) } noexcept -> std::same_as<Result>;
        { project(a, b) } noexcept -> std::same_as<Result>;
        { reject(a, b) } noexcept -> std::same_as<Result>;
        { refract(a, b, eta) } noexcept -> std::same_as<Result>;
    };
}

template<typename T>
constexpr bool check_all_dimensions() noexcept {
    return check_geometry_api<2, T>()
        && check_geometry_api<3, T>()
        && check_geometry_api<4, T>();
}

static_assert(HasConstants<float> && HasConstants<double> && HasConstants<long double>);
static_assert(!HasAnyConstant<int> && !HasAnyConstant<unsigned int> && !HasAnyConstant<bool>);
static_assert(!HasAnyConstant<void> && !HasAnyConstant<float*> && !HasAnyConstant<float&>);

static_assert(supports_scalar_utilities<float>);
static_assert(supports_scalar_utilities<double>);
static_assert(supports_scalar_utilities<long double>);
static_assert(rejects_scalar_utilities<int>);
static_assert(rejects_scalar_utilities<unsigned int>);
static_assert(rejects_scalar_utilities<bool>);
static_assert(rejects_scalar_utilities<void>);
static_assert(rejects_scalar_utilities<float*>);

static_assert(check_all_dimensions<float>());
static_assert(check_all_dimensions<double>());
static_assert(check_all_dimensions<long double>());
static_assert(check_all_dimensions<int>());
static_assert(check_all_dimensions<unsigned int>());
static_assert(check_all_dimensions<signed char>());
static_assert(check_all_dimensions<unsigned char>());

static_assert(rejects_geometry<Vector<2, float>, Vector<3, float>>);
static_assert(rejects_geometry<Vector<3, float>, Vector<4, float>>);
static_assert(rejects_geometry<Vector<3, float>, Vector<3, double>>);
static_assert(rejects_geometry<Vector<3, int>, Vector<3, float>>);
static_assert(rejects_geometry<float, float>);
static_assert(rejects_geometry<Vector<3, float>, int>);
