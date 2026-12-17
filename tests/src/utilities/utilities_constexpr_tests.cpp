#include <genesis/utilities/interpolation.hpp>
#include <genesis/utilities/approx_equal.hpp>
#include <genesis/utilities/geometry.hpp>
#include <genesis/utilities/angles.hpp>
#include <genesis/utilities/scalar.hpp>
#include <genesis/vectors/vector.hpp>

#include <concepts>
#include <numbers>

using namespace genesis::math;

template<std::floating_point T>
constexpr bool check_angles() noexcept {
    return
        degrees_to_radians(T{0}) == T{0}
        && radians_to_degrees(T{0}) == T{0}
        && approx_equal(degrees_to_radians(T{180}), std::numbers::pi_v<T>)
        && approx_equal(radians_to_degrees(-std::numbers::pi_v<T> / T{2}), T{-90})
        && approx_equal(radians_to_degrees(degrees_to_radians(T{37})), T{37});
}

template<std::floating_point T>
constexpr bool check_interpolation() noexcept {
    return
        inverse_lerp(T{20}, T{60}, T{30}) == T{0.25}
        && inverse_lerp(T{60}, T{20}, T{30}) == T{0.75}
        && inverse_lerp(T{0}, T{10}, T{-5}) == T{-0.5}
        && inverse_lerp(T{3}, T{3}, T{9}) == T{0}
        && remap(T{30}, T{20}, T{60}, T{0}, T{100}) == T{25}
        && remap(T{15}, T{0}, T{10}, T{0}, T{100}) == T{150}
        && remap(T{5}, T{2}, T{2}, T{-7}, T{9}) == T{-7}
        && smoothstep(T{0}, T{1}, T{0.25}) == T{0.15625}
        && smoothstep(T{0}, T{1}, T{-1}) == T{0}
        && smoothstep(T{0}, T{1}, T{2}) == T{1}
        && smoothstep(T{3}, T{3}, T{4}) == T{0}
        && smootherstep(T{0}, T{1}, T{0.25}) == T{0.103515625}
        && smootherstep(T{0}, T{1}, T{-1}) == T{0}
        && smootherstep(T{0}, T{1}, T{2}) == T{1}
        && smootherstep(T{3}, T{3}, T{4}) == T{0};
}

template<std::floating_point T>
constexpr bool check_saturate() noexcept {
    return saturate(T{-2}) == T{0}
        && saturate(T{0}) == T{0}
        && saturate(T{0.25}) == T{0.25}
        && saturate(T{1}) == T{1}
        && saturate(T{2}) == T{1};
}

template<Numeric T>
constexpr bool check_geometry() noexcept {
    using V = Vector<2, T>;
    using R = typename V::real_type;
    using Promoted = Vector<2, R>;

    const V v { T{3}, T{1} };
    const V onto { T{2}, T{2} };
    const V zero {};

    const auto p = project(v, onto);
    const auto r = reject(v, onto);
    const auto reflected = reflect(v, onto);

    return p.has_value() && r.has_value() && reflected.has_value()
        && *p == Promoted{ R{2}, R{2} }
        && *r == Promoted{ R{1}, R{-1} }
        && *reflected == Promoted{ R{-1}, R{-3} }
        && !project(v, zero).has_value()
        && !reject(v, zero).has_value()
        && !reflect(v, zero).has_value();
}

constexpr bool check_fractional_integer_geometry() noexcept {
    using V = Vector<3, int>;
    using R = Vector<3, double>;
    const V v { 1, 0, 0 };
    const V onto { 1, 1, 0 };
    const auto p = project(v, onto);
    const auto r = reject(v, onto);
    const auto reflected = reflect(v, onto);
    return p && *p == R{ 0.5, 0.5, 0.0 }
        && r && *r == R{ 0.5, -0.5, 0.0 }
        && reflected && *reflected == R{ 0.0, -1.0, 0.0 };
}

constexpr bool check_four_dimensions() noexcept {
    using V = Vector<4, double>;
    const V v { 1, 2, 3, 4 };
    const V onto { 0, 0, 0, 2 };
    const auto p = project(v, onto);
    const auto r = reject(v, onto);
    const auto reflected = reflect(v, onto);
    return p && *p == V{ 0, 0, 0, 4 }
        && r && *r == V{ 1, 2, 3, 0 }
        && reflected && *reflected == V{ 1, 2, 3, -4 };
}

static_assert(check_angles<float>());
static_assert(check_angles<double>());
static_assert(check_angles<long double>());
static_assert(check_interpolation<float>());
static_assert(check_interpolation<double>());
static_assert(check_interpolation<long double>());
static_assert(check_saturate<float>());
static_assert(check_saturate<double>());
static_assert(check_saturate<long double>());
static_assert(check_geometry<float>());
static_assert(check_geometry<double>());
static_assert(check_geometry<long double>());
static_assert(check_geometry<int>());
static_assert(check_geometry<unsigned int>());
static_assert(check_fractional_integer_geometry());
static_assert(check_four_dimensions());
