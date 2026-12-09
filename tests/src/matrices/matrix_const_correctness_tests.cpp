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

template<typename A, typename B>
concept HasConstCompoundAddition = requires(const A& a, const B& b) {
    a += b;
};

template<typename A, typename B>
concept HasConstCompoundSubtraction = requires(const A& a, const B& b) {
    a -= b;
};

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

static_assert(
    !HasConstCompoundAddition<Matrix<1, 1>, Matrix<1, 1>>
    && !HasConstCompoundAddition<Matrix2x2, Matrix2x2>
    && !HasConstCompoundAddition<Matrix3x3, Matrix3x3>
    && !HasConstCompoundAddition<Matrix4x4, Matrix4x4>
    && !HasConstCompoundAddition<Matrix<2, 3>, Matrix<2, 3>>
    && !HasConstCompoundAddition<Matrix<3, 2>, Matrix<3, 2>>
    && !HasConstCompoundAddition<Matrix<2, 3, float, MatrixLayout::RowMajor>,Matrix<2, 3>>
    && !HasConstCompoundAddition<Matrix<2, 3>, Matrix<2, 3, float, MatrixLayout::RowMajor>>
    && !HasConstCompoundAddition<Matrix<2, 2, int>, Matrix<2, 2, int>>
    && !HasConstCompoundAddition<Matrix<3, 3, double>, Matrix<3, 3, double>>,
    "Matrix compound addition must reject const left-hand operands"
);

static_assert(
    !HasConstCompoundSubtraction<Matrix<1, 1>, Matrix<1, 1>>
    && !HasConstCompoundSubtraction<Matrix2x2, Matrix2x2>
    && !HasConstCompoundSubtraction<Matrix3x3, Matrix3x3>
    && !HasConstCompoundSubtraction<Matrix4x4, Matrix4x4>
    && !HasConstCompoundSubtraction<Matrix<2, 3>, Matrix<2, 3>>
    && !HasConstCompoundSubtraction<Matrix<3, 2>, Matrix<3, 2>>
    && !HasConstCompoundSubtraction<Matrix<2, 3, float, MatrixLayout::RowMajor>, Matrix<2, 3>>
    && !HasConstCompoundSubtraction<Matrix<2, 3>, Matrix<2, 3, float, MatrixLayout::RowMajor>>
    && !HasConstCompoundSubtraction<Matrix<2, 2, int>, Matrix<2, 2, int>>
    && !HasConstCompoundSubtraction<Matrix<3, 3, double>, Matrix<3, 3, double>>,
    "Matrix compound subtraction must reject const left-hand operands"
);