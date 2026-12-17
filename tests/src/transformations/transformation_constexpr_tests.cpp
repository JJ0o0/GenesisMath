#include <genesis/transformations/transformations.hpp>
#include <genesis/quaternions/quaternion.hpp>
#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>
#include <genesis/vectors/vector.hpp>

#include <concepts>
#include <optional>

using namespace genesis::math;

template<MatrixLayout Layout, std::floating_point T>
constexpr bool check_constexpr_trs() {
    const Vector<3, T> position { T{2}, T{-3}, T{5} };
    const Vector<3, T> scale { T{2}, T{3}, T{4} };
    const Quaternion<T> orientation { T{0}, T{0}, T{0}, T{1}};

    const Matrix<4, 4, T, Layout> translation_expected {
        T{1}, T{0}, T{0}, T{2},
        T{0}, T{1}, T{0}, T{-3},
        T{0}, T{0}, T{1}, T{5},
        T{0}, T{0}, T{0}, T{1},
    };

    const Matrix<4, 4, T, Layout> scale_expected {
        T{2}, T{0}, T{0}, T{0},
        T{0}, T{3}, T{0}, T{0},
        T{0}, T{0}, T{4}, T{0},
        T{0}, T{0}, T{0}, T{1},
    };

    const Matrix<4, 4, T, Layout> rotation_expected {
        T{-1}, T{0}, T{0}, T{0},
        T{0}, T{-1}, T{0}, T{0},
        T{0}, T{0}, T{1}, T{0},
        T{0}, T{0}, T{0}, T{1},
    };

    const Matrix<4, 4, T, Layout> trs_expected {
        T{-2}, T{0}, T{0}, T{2},
        T{0}, T{-3}, T{0}, T{-3},
        T{0}, T{0}, T{4}, T{5},
        T{0}, T{0}, T{0}, T{1},
    };

    return (
        translation<Layout>(position) == translation_expected
        && scaling<Layout>(scale) == scale_expected
        && rotation<Layout>(orientation) == rotation_expected
        && trs<Layout>(position, orientation, scale) == trs_expected
    );
}

template<MatrixLayout Layout, std::floating_point T>
constexpr bool check_constexpr_transformations() noexcept {
    const Matrix<4, 4, T, Layout> matrix {
        T{2}, T{0}, T{0}, T{4},
        T{0}, T{4}, T{0}, T{8},
        T{0}, T{0}, T{8}, T{16},
        T{0}, T{0}, T{0}, T{1},
    };

    const Vector<3, T> vec3 { T{1}, T{2}, T{4} };

    const std::optional<Vector<3, T>> normal = transform_normal(matrix, vec3);
    if (!normal.has_value()) {
        return false;
    }

    return 
        transform_point(matrix, vec3) == Vector<3, T>{ T{6}, T{16}, T{48} }
        && transform_direction(matrix, vec3) == Vector<3, T>{ T{2}, T{8}, T{32} }
        && *normal == Vector<3, T>{ T{0.5}, T{0.5}, T{0.5} };
}

template<MatrixLayout Layout, std::floating_point T>
constexpr bool check_constexpr_projection() noexcept {
    const Matrix<4, 4, T, Layout> matrix {
        T{1}, T{0}, T{0}, T{0},
        T{0}, T{1}, T{0}, T{0},
        T{0}, T{0}, T{-2}, T{-2},
        T{0}, T{0}, T{-1}, T{0},
    };

    const Vector<3, T> point = { T{1}, T{2}, T{-2} };
    const Vector<3, T> invalid_point = { T{1}, T{2}, T{0} };

    const std::optional<Vector<3, T>> projected = project_point(matrix, point);
    const std::optional<Vector<3, T>> projected_invalid = project_point(matrix, invalid_point);

    return 
        (projected.has_value() && projected.value() == Vector<3, T>{ T{0.5}, T{1}, T{1} })
        && !projected_invalid.has_value();
}

static_assert(
    check_constexpr_trs<MatrixLayout::ColumnMajor, float>()
    && check_constexpr_trs<MatrixLayout::ColumnMajor, double>()
    && check_constexpr_trs<MatrixLayout::ColumnMajor, long double>(),
    "TRS operations must support constant evaluation with column-major storage"
);

static_assert(
    check_constexpr_trs<MatrixLayout::RowMajor, float>()
    && check_constexpr_trs<MatrixLayout::RowMajor, double>()
    && check_constexpr_trs<MatrixLayout::RowMajor, long double>(),
    "TRS operations must support constant evaluation with row-major storage"
);

static_assert(
    check_constexpr_transformations<MatrixLayout::ColumnMajor, float>()
    && check_constexpr_transformations<MatrixLayout::ColumnMajor, double>()
    && check_constexpr_transformations<MatrixLayout::ColumnMajor, long double>(),
    "Affine transformations must support constant evaluation with column-major storage"
);

static_assert(
    check_constexpr_transformations<MatrixLayout::RowMajor, float>()
    && check_constexpr_transformations<MatrixLayout::RowMajor, double>()
    && check_constexpr_transformations<MatrixLayout::RowMajor, long double>(),
    "Affine transformations must support constant evaluation with row-major storage"
);

static_assert(
    check_constexpr_projection<MatrixLayout::ColumnMajor, float>()
    && check_constexpr_projection<MatrixLayout::ColumnMajor, double>()
    && check_constexpr_projection<MatrixLayout::ColumnMajor, long double>(),
    "Point projection must support constant evaluation with column-major storage"
);

static_assert(
    check_constexpr_projection<MatrixLayout::RowMajor, float>()
    && check_constexpr_projection<MatrixLayout::RowMajor, double>()
    && check_constexpr_projection<MatrixLayout::RowMajor, long double>(),
    "Point projection must support constant evaluation with row-major storage"
);