#include <genesis/utilities/approx_equal.hpp>
#include <genesis/utilities/constants.hpp>

#include <concepts>
#include <numbers>

using namespace genesis::math;

template<std::floating_point T>
constexpr bool check_constants() noexcept {
    constexpr T reference_pi = std::numbers::pi_v<T>;
    return
        PI<T> == reference_pi
        && TWO_PI<T> == T{2} * reference_pi
        && HALF_PI<T> == reference_pi / T{2}
        && QUARTER_PI<T> == reference_pi / T{4}
        && approx_equal(INV_PI<T>, std::numbers::inv_pi_v<T>)
        && approx_equal(INV_TWO_PI<T>, std::numbers::inv_pi_v<T> / T{2})
        && DEG_TO_RAD<T> == reference_pi / T{180}
        && RAD_TO_DEG<T> == T{180} / reference_pi
        && E<T> == std::numbers::e_v<T>
        && SQRT_TWO<T> == std::numbers::sqrt2_v<T>;
}

template<std::floating_point T>
constexpr bool check_constant_types() noexcept {
    return
        std::same_as<decltype(PI<T>), const T>
        && std::same_as<decltype(TWO_PI<T>), const T>
        && std::same_as<decltype(HALF_PI<T>), const T>
        && std::same_as<decltype(QUARTER_PI<T>), const T>
        && std::same_as<decltype(INV_PI<T>), const T>
        && std::same_as<decltype(INV_TWO_PI<T>), const T>
        && std::same_as<decltype(DEG_TO_RAD<T>), const T>
        && std::same_as<decltype(RAD_TO_DEG<T>), const T>
        && std::same_as<decltype(E<T>), const T>
        && std::same_as<decltype(SQRT_TWO<T>), const T>;
}

static_assert(check_constants<float>(), "Incorrect float constants");
static_assert(check_constants<double>(), "Incorrect double constants");
static_assert(check_constants<long double>(), "Incorrect long double constants");

static_assert(check_constant_types<float>(), "Incorrect float constant types");
static_assert(check_constant_types<double>(), "Incorrect double constant types");
static_assert(check_constant_types<long double>(), "Incorrect long double constant types");

static_assert(
    std::same_as<decltype(PI<>), const float>
    && std::same_as<decltype(TWO_PI<>), const float>
    && std::same_as<decltype(HALF_PI<>), const float>
    && std::same_as<decltype(QUARTER_PI<>), const float>
    && std::same_as<decltype(INV_PI<>), const float>
    && std::same_as<decltype(INV_TWO_PI<>), const float>
    && std::same_as<decltype(DEG_TO_RAD<>), const float>
    && std::same_as<decltype(RAD_TO_DEG<>), const float>
    && std::same_as<decltype(E<>), const float>
    && std::same_as<decltype(SQRT_TWO<>), const float>,
    "Mathematical constants must default to float"
);
