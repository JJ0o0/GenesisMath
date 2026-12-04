#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <matrices/matrix_helpers.hpp>

#include <utility>
#include <cstddef>

using namespace genesis::math;
using genesis::math::tests::make_sequential_matrix;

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