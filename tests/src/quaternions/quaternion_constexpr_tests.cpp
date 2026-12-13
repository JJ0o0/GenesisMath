#include <genesis/quaternions/quaternion.hpp>
#include <genesis/vectors/vector.hpp>
#include <genesis/matrices/matrix.hpp>
#include <genesis/matrices/matrix_layout.hpp>

#include <cstddef>

using namespace genesis::math;

using Q = Quaternion<float>;
using V = Vector<3, float>;

constexpr Q a { 1.0f, 2.0f, 3.0f, 4.0f };
constexpr Q b { 5.0f, 6.0f, 7.0f, 8.0f };
constexpr Q unit { 0.5f, -0.5f, 0.5f, -0.5f };
constexpr Q non_unit { 2.0f, 0.0f, 0.0f, 0.0f };
constexpr Q rotation { 0.0f, 0.0f, 0.0f, 1.0f };
constexpr V vector { 1.0f, 2.0f, 3.0f };

template<MatrixLayout Layout>
constexpr bool check_matrix4_conversion() {
    const auto matrix = rotation.to_matrix4<Layout>();

    for (std::size_t row = 0; row < 4; ++row) {
        for (std::size_t col = 0; col < 4; ++col) {
            const float expected = row != col ? 0.0f : row < 2 ? -1.0f : 1.0f;
            if (matrix(row, col) != expected) {
                return false;
            }
        }
    }

    return true;
}

template<MatrixLayout Layout>
constexpr bool check_matrix3_conversion() {
    const auto matrix = rotation.to_matrix3<Layout>();

    return
        matrix(0, 0) == -1.0f
        && matrix(0, 1) == 0.0f
        && matrix(0, 2) == 0.0f
        && matrix(1, 0) == 0.0f
        && matrix(1, 1) == -1.0f
        && matrix(1, 2) == 0.0f
        && matrix(2, 0) == 0.0f
        && matrix(2, 1) == 0.0f
        && matrix(2, 2) == 1.0f;
}

static_assert(
    Q{} == Q{ 1.0f, 0.0f, 0.0f, 0.0f },
    "Quaternion default construction must be constexpr"
);

static_assert(
    Q::identity() == Q{ 1.0f, 0.0f, 0.0f, 0.0f },
    "Quaternion identity must be constexpr"
);

static_assert(
    Q::size() == 4,
    "Quaternion size must be constexpr"
);

static_assert(
    a[0] == 1.0f && a[1] == 2.0f
    && a[2] == 3.0f && a[3] == 4.0f,
    "Quaternion index access must be constexpr"
);

static_assert(
    a.at(0) == 1.0f && a.at(1) == 2.0f
    && a.at(2) == 3.0f && a.at(3) == 4.0f,
    "Quaternion checked access must be constexpr"
);

static_assert(
    [] {
        Q q{};
        q[0] = 2.0f;
        q[1] = 3.0f;
        q.at(2) = 4.0f;
        q.at(3) = 5.0f;

        return q == Q{ 2.0f, 3.0f, 4.0f, 5.0f };
    }(),
    "Quaternion mutable access must be constexpr"
);

static_assert(
    a + b == Q{ 6.0f, 8.0f, 10.0f, 12.0f },
    "Quaternion addition must be constexpr"
);

static_assert(
    a - b == Q{ -4.0f, -4.0f, -4.0f, -4.0f },
    "Quaternion subtraction must be constexpr"
);

static_assert(
    a * b == Q{ -60.0f, 12.0f, 30.0f, 24.0f },
    "Quaternion Hamilton product must be constexpr"
);

static_assert(
    a * 2.0f == Q{ 2.0f, 4.0f, 6.0f, 8.0f },
    "Quaternion scalar multiplication must be constexpr"
);

static_assert(
    2.0f * a == Q{ 2.0f, 4.0f, 6.0f, 8.0f },
    "Quaternion reverse scalar multiplication must be constexpr"
);

static_assert(
    a / 2.0f == Q{ 0.5f, 1.0f, 1.5f, 2.0f },
    "Quaternion scalar division must be constexpr"
);

static_assert(
    -a == Q{ -1.0f, -2.0f, -3.0f, -4.0f },
    "Quaternion unary negation must be constexpr"
);

static_assert(
    a == a && a != b,
    "Quaternion comparison must be constexpr"
);

static_assert(
    a.approx_equal(a) && !a.approx_equal(b),
    "Quaternion approximate comparison must be constexpr"
);

static_assert(
    [] {
        Q q = a;
        q += b;
        return q == Q{ 6.0f, 8.0f, 10.0f, 12.0f };
    }(),
    "Quaternion compound addition must be constexpr"
);

static_assert(
    [] {
        Q q = a;
        q -= b;
        return q == Q{ -4.0f, -4.0f, -4.0f, -4.0f };
    }(),
    "Quaternion compound subtraction must be constexpr"
);

static_assert(
    [] {
        Q q = a;
        q *= b;
        return q == Q{ -60.0f, 12.0f, 30.0f, 24.0f };
    }(),
    "Quaternion compound Hamilton product must be constexpr"
);

static_assert(
    [] {
        Q q = a;
        q *= q;
        return q == Q{ -28.0f, 4.0f, 6.0f, 8.0f };
    }(),
    "Quaternion self multiplication must be constexpr"
);

static_assert(
    [] {
        Q q = a;
        q *= 2.0f;
        return q == Q{ 2.0f, 4.0f, 6.0f, 8.0f };
    }(),
    "Quaternion compound scalar multiplication must be constexpr"
);

static_assert(
    [] {
        Q q = a;
        q /= 2.0f;
        return q == Q{ 0.5f, 1.0f, 1.5f, 2.0f };
    }(),
    "Quaternion compound scalar division must be constexpr"
);

static_assert(
    a.conjugated() == Q{ 1.0f, -2.0f, -3.0f, -4.0f },
    "Quaternion conjugation must be constexpr"
);

static_assert(
    a.magnitude_squared() == 30.0f,
    "Quaternion squared magnitude must be constexpr"
);

static_assert(
    a.dot(b) == 70.0f,
    "Quaternion dot product must be constexpr"
);

static_assert(
    unit.inverse() == unit.conjugated(),
    "Quaternion inverse must be constexpr"
);

static_assert(
    non_unit.inverse() == Q{ 0.5f, 0.0f, 0.0f, 0.0f },
    "Non-unit quaternion inverse must be constexpr"
);

static_assert(
    a.lerp(b, 0.5f) == Q{ 3.0f, 4.0f, 5.0f, 6.0f },
    "Quaternion linear interpolation must be constexpr"
);

static_assert(
    Q::identity().rotate(vector) == vector,
    "Quaternion identity rotation must be constexpr"
);

static_assert(
    rotation.rotate(vector) == V{ -1.0f, -2.0f, 3.0f },
    "Quaternion vector rotation must be constexpr"
);

static_assert(
    check_matrix3_conversion<MatrixLayout::ColumnMajor>()
    && check_matrix3_conversion<MatrixLayout::RowMajor>(),
    "Quaternion Matrix3 conversion must be constexpr"
);

static_assert(
    check_matrix4_conversion<MatrixLayout::ColumnMajor>()
    && check_matrix4_conversion<MatrixLayout::RowMajor>(),
    "Quaternion Matrix4 conversion must be constexpr"
);
