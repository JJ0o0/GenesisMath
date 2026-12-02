#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

using namespace genesis::math;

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