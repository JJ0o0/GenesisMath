#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <cstddef>
#include <limits>

using namespace genesis::math;

constexpr std::size_t MAX = std::numeric_limits<std::size_t>::max();

template<std::size_t Rows, std::size_t Cols, typename T = float, MatrixLayout Layout = MatrixLayout::ColumnMajor>
concept ValidMatrix = requires {
    typename Matrix<Rows, Cols, T, Layout>;
};

static_assert(
    ValidMatrix<1, 1>
    && ValidMatrix<2, 2>
    && ValidMatrix<3, 3>
    && ValidMatrix<4, 4>
    && ValidMatrix<2, 3>
    && ValidMatrix<3, 2>
    && ValidMatrix<1, 4>
    && ValidMatrix<4, 1>,
    "Positive matrix dimensions should be accepted"
);

static_assert(
    !ValidMatrix<0, 0>
    && !ValidMatrix<0, 3>
    && !ValidMatrix<3, 0>,
    "Zero matrix dimensions should be rejected"
);

static_assert(
    ValidMatrix<4, 4, float>
    && ValidMatrix<4, 4, double>
    && ValidMatrix<4, 4, long double>
    && ValidMatrix<4, 4, int>
    && ValidMatrix<4, 4, unsigned int>
    && !ValidMatrix<4, 4, bool>
    && !ValidMatrix<4, 4, char>
    && !ValidMatrix<4, 4, const float>
    && !ValidMatrix<4, 4, float*>,
    "Matrix component types should satisfy the Numeric concept"
);

static_assert(
    ValidMatrix<4, 4, float, MatrixLayout::RowMajor>
    && ValidMatrix<4, 4, float, MatrixLayout::ColumnMajor>
    && !ValidMatrix<4, 4, float, static_cast<MatrixLayout>(42)>,
    "Only supported matrix storage layouts should be accepted"
);

static_assert(
    !ValidMatrix<MAX, 2>
    && !ValidMatrix<2, MAX>
    && !ValidMatrix<MAX, MAX>
    && !ValidMatrix<MAX / 2 + 1, 2>,
    "Matrix dimensions causing element count overflow should be rejected"
);