#include <genesis/vectors/vector4.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector2.hpp>

#include <cstddef>
#include <utility>

using namespace genesis::math;

template<typename V>
constexpr bool check_constexpr_arithmetic() {
    V a{};
    V b{};

    for (std::size_t i = 0; i < V::size(); i++) {
        a[i] = static_cast<float>(i + 1);
        b[i] = a[i] * 2.0f;
    }

    const V sum = a + b;
    const V sub = b - a;
    const V mul = a * b;
    const V div = b / a;
    const V scalar_mul = a * 2.0f;
    const V reverse_mul = 2.0f * a;
    const V scalar_div = b / 2.0f;
    const V negated = -a;

    for (std::size_t i = 0; i < V::size(); i++) {
        const float expected = static_cast<float>(i + 1);
        if (
            sum[i] != expected * 3.0f
            || sub[i] != expected
            || mul[i] != expected * expected * 2.0f
            || div[i] != 2.0f
            || scalar_mul[i] != expected * 2.0f
            || reverse_mul[i] != expected * 2.0f
            || scalar_div[i] != expected
            || negated[i] != -expected
            || a[i] != expected
            || b[i] != expected * 2.0f
        ) {
            return false;
        }
    }

    V copy = a;
    V& reference = (copy += b);
    if (&reference != &copy || copy != sum || !(copy == sum)) {
        return false;
    }

    return true;
}

template<typename V>
constexpr bool check_constexpr_geometry() {
    V a{};
    V b{};

    for (std::size_t i = 0; i < V::size(); i++) {
        a[i] = 2.0f;
        b[i] = 4.0f;
    }

    return (
        a.dot(b) == 8.0f * static_cast<float>(V::size())
        && a.magnitude_squared() == 4.0f * static_cast<float>(V::size())
        && a.distance_squared(b) == 4.0f * static_cast<float>(V::size())
    );
}

template<typename V>
constexpr bool check_noexcept_operations() {
    using std::declval;

    return (
        noexcept(-declval<const V&>())
        && noexcept(declval<const V&>() + declval<const V&>())
        && noexcept(declval<const V&>() - declval<const V&>())
        && noexcept(declval<const V&>() * declval<const V&>())
        && noexcept(declval<const V&>() / declval<const V&>())

        && noexcept(declval<V&>() += declval<const V&>())
        && noexcept(declval<V&>() -= declval<const V&>())
        && noexcept(declval<V&>() *= declval<const V&>())
        && noexcept(declval<V&>() /= declval<const V&>())

        && noexcept(declval<const V&>() * 2.0f)
        && noexcept(2.0f * declval<const V&>())
        && noexcept(declval<const V&>() / 2.0f)
        && noexcept(declval<V&>() *= 2.0f)
        && noexcept(declval<V&>() /= 2.0f)

        && noexcept(declval<const V&>() == declval<const V&>())
        && noexcept(declval<const V&>() != declval<const V&>())

        && noexcept(declval<V&>()[0])
        && noexcept(declval<const V&>()[0])
        && noexcept(V::size())

        && noexcept(declval<const V&>().dot(declval<const V&>()))
        && noexcept(declval<const V&>().magnitude_squared())
        && noexcept(declval<const V&>().magnitude())
        && noexcept(declval<const V&>().distance_squared(declval<const V&>()))
        && noexcept(declval<const V&>().distance(declval<const V&>()))
        && noexcept(declval<const V&>().normalized())
        && noexcept(declval<V&>().normalize())
    );
}

template<typename V>
constexpr bool check_constexpr_at_access() {
    V v{};
    for (std::size_t i = 0; i < V::size(); i++) {
        v.at(i) = static_cast<float>(i + 1);
    }

    const V& const_v = v;
    for (std::size_t i = 0; i < V::size(); i++) {
        const float expected = static_cast<float>(i + 1);

        if (
            v.at(i) != expected
            || const_v.at(i) != expected
            || v[i] != expected
        ) {
            return false;
        }
    }

    return true;
}

template<typename V>
constexpr bool check_constexpr_approx_equal() {
    V a{};
    V b{};

    for (std::size_t i = 0; i < V::size(); i++) {
        a[i] = static_cast<float>(i + 1);
        b[i] = a[i] + 0.0625f;
    }

    return (
        a != b
        && a.approx_equal(a)
        && a.approx_equal(b, 0.125f, 0.0f)
        && !a.approx_equal(b, 0.03125f, 0.0f)
        && noexcept(a.approx_equal(b))
    );
}

static_assert(
    check_constexpr_arithmetic<Vector2>(),
    "Vector2 arithmetic must support constant evaluation"
);

static_assert(
    check_constexpr_arithmetic<Vector3>(),
    "Vector3 arithmetic must support constant evaluation"
);

static_assert(
    check_constexpr_arithmetic<Vector4>(),
    "Vector4 arithmetic must support constant evaluation"
);

static_assert(
    check_constexpr_geometry<Vector2>(),
    "Vector2 geometric operations must support constant evaluation"
);

static_assert(
    check_constexpr_geometry<Vector3>(),
    "Vector3 geometric operations must support constant evaluation"
);

static_assert(
    check_constexpr_geometry<Vector4>(),
    "Vector4 geometric operations must support constant evaluation"
);

static_assert(
    Vector3{1, 0, 0}.cross(Vector3{0, 1, 0}) == Vector3{0, 0, 1},
    "Vector3 cross product must support constant evaluation"
);

static_assert(
    check_noexcept_operations<Vector2>(),
    "Vector2 operations must be noexcept"
);

static_assert(
    check_noexcept_operations<Vector3>(),
    "Vector3 operations must be noexcept"
);

static_assert(
    check_noexcept_operations<Vector4>(),
    "Vector4 operations must be noexcept"
);

static_assert(
    noexcept(std::declval<const Vector3&>().cross(std::declval<const Vector3&>())),
    "Vector3 cross product must be noexcept"
);

static_assert(
    check_constexpr_at_access<Vector2>(),
    "Vector2 at() must support constant evaluation"
);

static_assert(
    check_constexpr_at_access<Vector3>(),
    "Vector3 at() must support constant evaluation"
);

static_assert(
    check_constexpr_at_access<Vector4>(),
    "Vector4 at() must support constant evaluation"
);

static_assert(
    check_constexpr_approx_equal<Vector2>(),
    "Vector2 approximate equality must support constant evaluation"
);

static_assert(
    check_constexpr_approx_equal<Vector3>(),
    "Vector3 approximate equality must support constant evaluation"
);

static_assert(
    check_constexpr_approx_equal<Vector4>(),
    "Vector4 approximate equality must support constant evaluation"
);