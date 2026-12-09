#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <type_traits>
#include <cstddef>

using namespace genesis::math;

template<typename M>
constexpr bool check_metadata(
    std::size_t expected_rows, std::size_t expected_cols, std::size_t expected_size,
    bool expected_square
) {
    return 
        M::rows() == expected_rows
        && M::cols() == expected_cols
        && M::size() == expected_size
        && M::is_square() == expected_square;
}

static_assert(
    std::is_same_v<Matrix<2, 2>::value_type, float>
    && std::is_same_v<Matrix<2, 2, float>::value_type, float>
    && std::is_same_v<Matrix<2, 2, double>::value_type, double>
    && std::is_same_v<Matrix<2, 2, long double>::value_type, long double>
    && std::is_same_v<Matrix<2, 2, int>::value_type, int>
    && std::is_same_v<Matrix<2, 2, unsigned int>::value_type, unsigned int>,
    "Matrix value_type should match the component type"
);

static_assert(
    std::is_same_v<Matrix2x2, Matrix<2, 2, float, MatrixLayout::ColumnMajor>>
    && std::is_same_v<Matrix3x3, Matrix<3, 3, float, MatrixLayout::ColumnMajor>>
    && std::is_same_v<Matrix4x4, Matrix<4, 4, float, MatrixLayout::ColumnMajor>>,
    "Predefined matrix aliases should match their expected specializations"
);

static_assert(
    check_metadata<Matrix<2, 3>>(2, 3, 6, false)
    && check_metadata<Matrix<3, 3>>(3, 3, 9, true)
    && check_metadata<Matrix<4, 4>>(4, 4, 16, true),
    "Matrix metadata should match the template parameters"
);

static_assert(
    Matrix<2, 3>::layout() == MatrixLayout::ColumnMajor
    && Matrix<2, 3, float, MatrixLayout::RowMajor>::layout() == MatrixLayout::RowMajor
    && Matrix<2, 3, float, MatrixLayout::ColumnMajor>::layout() == MatrixLayout::ColumnMajor,
    "Matrix layout should match the specified storage layout"
);