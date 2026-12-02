#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <type_traits>
#include <utility>

using namespace genesis::math;

template<typename M>
constexpr bool check_const_correctness() {
    using Component = typename M::value_type;

    return 
        std::is_same_v<decltype(std::declval<M&>()(0, 0)), Component&>
        && std::is_same_v<decltype(std::declval<const M&>()(0, 0)), const Component&>
        && std::is_same_v<decltype(std::declval<M&>().at(0, 0)), Component&>
        && std::is_same_v<decltype(std::declval<const M&>().at(0, 0)), const Component&>
        && std::is_same_v<decltype(std::declval<M&>().data()), Component*>
        && std::is_same_v<decltype(std::declval<const M&>().data()), const Component*>;
}

static_assert(
    check_const_correctness<Matrix<1, 1>>()
    && check_const_correctness<Matrix2x2>()
    && check_const_correctness<Matrix3x3>()
    && check_const_correctness<Matrix4x4>()
    && check_const_correctness<Matrix<2, 3>>()
    && check_const_correctness<Matrix<3, 2>>()
    && check_const_correctness<Matrix<2, 3, float, MatrixLayout::RowMajor>>()
    && check_const_correctness<Matrix<3, 3, double>>()
    && check_const_correctness<Matrix<2, 2, int>>()
    && check_const_correctness<Matrix<2, 2, unsigned int>>()
    && check_const_correctness<Matrix<3, 3, long double>>(),
    "Matrix accessors should preserve const correctness"
);