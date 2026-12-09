#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>
#include <genesis/vectors/vector2.hpp>
#include <genesis/vectors/vector3.hpp>

#include <matrices/matrix_helpers.hpp>

#include <utility>
#include <cstddef>

using namespace genesis::math;
using namespace genesis::math::tests;

template<typename M>
constexpr bool check_constexpr_access() {
    M matrix;
    using Component = typename M::value_type;

    if (matrix(0, 0) != Component{}) {
        return false;
    }

    matrix(0, 0) = 10;
    if (matrix(0, 0) != 10) {
        return false;
    }

    if (matrix.at(0, 0) != 10) {
        return false;
    }

    matrix.at(0, 0) = 20;
    if (matrix.data()[0] != 20) {
        return false;
    }

    matrix.data()[0] = 30;
    
    const M& const_matrix = matrix;
    if (const_matrix(0, 0) != 30) {
        return false;
    }

    if (const_matrix.at(0, 0) != 30) {
        return false;
    }

    if (const_matrix.data()[0] != 30) {
        return false;
    }

    return true;
}

template<typename M>
constexpr bool check_constexpr_construction() {
    constexpr M matrix = make_sequential_matrix<M>(std::make_index_sequence<M::size()>());
    using Component = typename M::value_type;
    for (std::size_t row = 0; row < M::rows(); row++) {
        for (std::size_t col = 0; col < M::cols(); col++) {
            if (matrix(row, col) != static_cast<Component>(row * M::cols() + col + 1)) {
                return false;
            }
        }
    }

    return true;
}

template<typename M>
constexpr bool check_constexpr_identity() {
    constexpr M matrix = M::identity();
    using Component = typename M::value_type;
    for (std::size_t row = 0; row < M::rows(); row++) {
        for (std::size_t col = 0; col < M::cols(); col++) {
            if (matrix(row, col) != static_cast<Component>(row == col ? 1 : 0)) {
                return false;
            }
        }
    }

    return true;
}

template<typename M>
constexpr bool check_constexpr_equality() {
    using OtherMatrix = tests::OppositeLayoutMatrix<M>;

    M a = make_sequential_matrix<M>(std::make_index_sequence<M::size()>());
    M b = make_sequential_matrix<M>(std::make_index_sequence<M::size()>());
    OtherMatrix c = make_sequential_matrix<OtherMatrix>(std::make_index_sequence<OtherMatrix::size()>());

    if (
        !(a == b) || a != b
        || !a.strict_equal(b)
        || !(a == c) || a != c
        || a.strict_equal(c)
    ) {
        return false;
    }

    b(0, 0) = 10;
    c(0, 0) = 10;

    if (
        a == b || !(a != b)
        || a.strict_equal(b)
        || a == c || !(a != c)
        || a.strict_equal(c)
    ) {
        return false;
    }

    return true;
}

template<typename M>
constexpr bool check_constexpr_arithmetic() {
    using Component = typename M::value_type;
    using OtherMatrix = tests::OppositeLayoutMatrix<M>;

    M a = make_sequential_matrix<M>(std::make_index_sequence<M::size()>());
    OtherMatrix b = make_sequential_matrix<OtherMatrix>(std::make_index_sequence<OtherMatrix::size()>());

    auto sum = a + b;
    auto sub = a - b;
    for (std::size_t row = 0; row < M::rows(); row++) {
        for (std::size_t col = 0; col < M::cols(); col++) {
            const Component expected = static_cast<Component>(row * M::cols() + col + 1);
            
            if (
                sum(row, col) != static_cast<Component>(2 * expected)
                || sub(row, col) != Component{}
                || a(row, col) != expected
                || b(row, col) != expected
            ) {
                return false;
            }
        }
    }

    M& sum_result = (a += b);
    if (&sum_result != &a) {
        return false;
    }

    for (std::size_t row = 0; row < M::rows(); row++) {
        for (std::size_t col = 0; col < M::cols(); col++) {
            const Component expected = static_cast<Component>(row * M::cols() + col + 1);
            
            if (
                a(row, col) != static_cast<Component>(2 * expected)
                || b(row, col) != expected
            ) {
                return false;
            }
        }
    }

    M& sub_result = (a -= b);
    if (&sub_result != &a) {
        return false;
    }

    for (std::size_t row = 0; row < M::rows(); row++) {
        for (std::size_t col = 0; col < M::cols(); col++) {
            const Component expected = static_cast<Component>(row * M::cols() + col + 1);
            
            if (
                a(row, col) != expected
                || b(row, col) != expected
            ) {
                return false;
            }
        }
    }

    return true;
}

template<typename M>
constexpr bool check_constexpr_scalar_arithmetic() {
    using Component = typename M::value_type;

    M a = make_sequential_matrix<M>(std::make_index_sequence<M::size()>());
    M result_a = a * 2;
    M result_b = 2 * a;
    M result_c = a / 1;

    for (std::size_t row = 0; row < M::rows(); row++) {
        for (std::size_t col = 0; col < M::cols(); col++) {
            const Component expected = static_cast<Component>(row * M::cols() + col + 1);
            
            if (
                result_a(row, col) != static_cast<Component>(2 * expected)
                || result_b(row, col) != static_cast<Component>(2 * expected)
                || result_c(row, col) != expected
                || a(row, col) != expected
            ) {
                return false;
            }
        }
    }

    M& result_mult = (a *= 2);
    if (&result_mult != &a || a != result_a) {
        return false;
    }

    M& result_div = (a /= 2);
    if (&result_div != &a || a != result_c) {
        return false;
    }

    return true;
}

template<typename M>
constexpr bool check_constexpr_transposition() {
    using Component = typename M::value_type;

    M a = make_sequential_matrix<M>(std::make_index_sequence<M::size()>());
    auto transposed = a.transposed();

    for (std::size_t row = 0; row < M::rows(); row++) {
        for (std::size_t col = 0; col < M::cols(); col++) {
            const Component expected = static_cast<Component>(row * M::cols() + col + 1);
            
            if (
                transposed(col, row) != expected
                || a(row, col) != expected
            ) {
                return false;
            }
        }
    }

    if (transposed.transposed() != a) {
        return false;
    }

    if constexpr (M::is_square()) {
        M copy = a;
        M& transpose = a.transpose();
        if (&transpose != &a) {
            return false;
        }

        if (a != transposed) {
            return false;
        }

        a.transpose();

        if (a != copy) {
            return false;
        }
    }

    return true;
}

constexpr bool check_constexpr_multiplication() {
    Matrix2x2 a {
        1, 2,
        3, 4
    };

    const Matrix2x2 b {
        5, 6,
        7, 8
    };

    const Matrix2x2 expected {
        19, 22,
        43, 50
    };

    const Matrix2x2 result = a * b;

    if (result != expected) {
        return false;
    }

    Matrix2x2& referenced = a *= b;
    if (&referenced != &a) {
        return false;
    }

    if (a != expected) {
        return false;
    }

    return true;
}

constexpr bool check_constexpr_vector_multiplication() {
    const Matrix<2, 3> matrix {
        1, 2, 3,
        4, 5, 6
    };

    const Vector3 vec3 { 1, 2, 3 };
    const Vector2 expected { 14, 32 };
    const Vector2 result = matrix * vec3;

    return result.x == expected.x && result.y == expected.y;
}

constexpr bool check_constexpr_inverse() {
    const Matrix2x2 matrix {
        0, 2,
        1, 3
    };

    const Matrix2x2 expected {
        -1.5f, 1.0f,
        0.5f, 0.0f
    };

    const auto inversed = matrix.inverse();
    if (!inversed.has_value()) {
        return false;
    }

    if (inversed.value() != expected) {
        return false;
    }

    if ((inversed.value() * matrix) != Matrix2x2::identity()) {
        return false;
    }

    return true;
}

constexpr bool check_constexpr_approx_equal() {
    const Matrix<2, 2, float, MatrixLayout::ColumnMajor> a {
        1, 2,
        3, 4
    };

    const Matrix<2, 2, float, MatrixLayout::RowMajor> b {
        1.0625f, 2.0625f,
        3.0625f, 4.0625f
    };

    return (
        a.approx_equal(a)
        && a.approx_equal(b, 0.125f, 0.0f)
        && !a.approx_equal(b, 0.03125f, 0.0f)
    );
}

static_assert(
    check_constexpr_access<Matrix<1, 1>>()
    && check_constexpr_access<Matrix4x4>()
    && check_constexpr_access<Matrix<2, 3>>()
    && check_constexpr_access<Matrix<3, 2, float, MatrixLayout::RowMajor>>()
    && check_constexpr_access<Matrix<3, 3, double>>()
    && check_constexpr_access<Matrix<2, 2, int>>()
    && check_constexpr_access<Matrix<2, 2, unsigned int>>()
    && check_constexpr_access<Matrix<3, 3, long double>>(),
    "Matrix accessors should support constant evaluation"
);

static_assert(
    check_constexpr_construction<Matrix<1, 1>>()
    && check_constexpr_construction<Matrix4x4>()
    && check_constexpr_construction<Matrix<2, 3>>()
    && check_constexpr_construction<Matrix<3, 2, float, MatrixLayout::RowMajor>>()
    && check_constexpr_construction<Matrix<3, 3, double>>()
    && check_constexpr_construction<Matrix<2, 2, int>>()
    && check_constexpr_construction<Matrix<2, 2, unsigned int>>()
    && check_constexpr_construction<Matrix<3, 3, long double>>(),
    "Matrix variadic constructor should support constant evaluation"
);

static_assert(
    check_constexpr_identity<Matrix<1, 1>>()
    && check_constexpr_identity<Matrix2x2>()
    && check_constexpr_identity<Matrix3x3>()
    && check_constexpr_identity<Matrix4x4>()
    && check_constexpr_identity<Matrix<5, 5>>()
    && check_constexpr_identity<Matrix<3, 3, float, MatrixLayout::RowMajor>>()
    && check_constexpr_identity<Matrix<3, 3, double>>()
    && check_constexpr_identity<Matrix<2, 2, int>>()
    && check_constexpr_identity<Matrix<2, 2, unsigned int>>(),
    "Matrix identity must be constructible at compile time"
);

static_assert(
    check_constexpr_equality<Matrix<1, 1>>()
    && check_constexpr_equality<Matrix2x2>()
    && check_constexpr_equality<Matrix4x4>()
    && check_constexpr_equality<Matrix<2, 3>>()
    && check_constexpr_equality<Matrix<3, 2, float, MatrixLayout::RowMajor>>()
    && check_constexpr_equality<Matrix<3, 3, double>>()
    && check_constexpr_equality<Matrix<3, 3, long double>>()
    && check_constexpr_equality<Matrix<2, 2, int>>()
    && check_constexpr_equality<Matrix<2, 2, unsigned int>>(),
    "Matrix equality comparisons must support constant evaluation"
);

static_assert(
    check_constexpr_arithmetic<Matrix<1, 1>>()
    && check_constexpr_arithmetic<Matrix2x2>()
    && check_constexpr_arithmetic<Matrix3x3>()
    && check_constexpr_arithmetic<Matrix4x4>()
    && check_constexpr_arithmetic<Matrix<2, 3>>()
    && check_constexpr_arithmetic<Matrix<3, 2, float, MatrixLayout::RowMajor>>()
    && check_constexpr_arithmetic<Matrix<3, 3, double>>()
    && check_constexpr_arithmetic<Matrix<3, 3, long double>>()
    && check_constexpr_arithmetic<Matrix<2, 2, int>>()
    && check_constexpr_arithmetic<Matrix<2, 2, unsigned int>>(),
    "Matrix additive operators must support constant evaluation"
);

static_assert(
    check_constexpr_scalar_arithmetic<Matrix<1, 1>>()
    && check_constexpr_scalar_arithmetic<Matrix2x2>()
    && check_constexpr_scalar_arithmetic<Matrix4x4>()
    && check_constexpr_scalar_arithmetic<Matrix<2, 3>>()
    && check_constexpr_scalar_arithmetic<Matrix<3, 2, float, MatrixLayout::RowMajor>>()
    && check_constexpr_scalar_arithmetic<Matrix<3, 3, double>>()
    && check_constexpr_scalar_arithmetic<Matrix<2, 2, int>>()
    && check_constexpr_scalar_arithmetic<Matrix<2, 2, unsigned int>>(),
    "Matrix scalar operators must support constant evaluation"
);

static_assert(
    check_constexpr_transposition<Matrix<1, 1>>()
    && check_constexpr_transposition<Matrix2x2>()
    && check_constexpr_transposition<Matrix3x3>()
    && check_constexpr_transposition<Matrix4x4>()
    && check_constexpr_transposition<Matrix<2, 3>>()
    && check_constexpr_transposition<Matrix<3, 2>>()
    && check_constexpr_transposition<Matrix<1, 4>>()
    && check_constexpr_transposition<Matrix<4, 1>>()
    && check_constexpr_transposition<Matrix<2, 3, float, MatrixLayout::RowMajor>>()
    && check_constexpr_transposition<Matrix<3, 3, double>>()
    && check_constexpr_transposition<Matrix<2, 2, int>>(),
    "Matrix transposition must support constant evaluation"
);

static_assert(
    check_constexpr_multiplication(),
    "Matrix multiplication must support constant evaluation"
);

static_assert(
    check_constexpr_vector_multiplication(),
    "Matrix-vector multiplication must support constant evaluation"
);

static_assert(
    Matrix2x2{1, 2, 3, 4}.trace() == 5.0f,
    "Matrix trace must support constant evaluation"
);

static_assert(
    Matrix4x4{2, 1, 3, 4, 0, 3, 2, 1, 0, 0, 4, 2, 0, 0, 0, 5}.determinant() == 120.0f
    && Matrix<4, 4, int>{2, 1, 3, 4, 0, 3, 2, 1, 0, 0, 4, 2, 0, 0, 0, 5}.determinant() == 120,
    "Matrix determinant must support constant evaluation"
);

static_assert(
    check_constexpr_inverse(),
    "Matrix inversion must support constant evaluation"
);

static_assert(
    check_constexpr_approx_equal(),
    "Matrix approximate equality must support constant evaluation"
);