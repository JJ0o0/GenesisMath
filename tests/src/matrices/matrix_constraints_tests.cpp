#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <genesis/vectors/vector_traits.hpp>
#include <genesis/vectors/vector2.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector4.hpp>
#include <genesis/vectors/vector.hpp>

#include <type_traits>
#include <concepts>
#include <optional>
#include <cstddef>
#include <limits>

using namespace genesis::math;

constexpr std::size_t MAX = std::numeric_limits<std::size_t>::max();

template<std::size_t Rows, std::size_t Cols, typename T = float, MatrixLayout Layout = MatrixLayout::ColumnMajor>
concept ValidMatrix = requires {
    typename Matrix<Rows, Cols, T, Layout>;
};

template<typename M>
concept HasIdentity = requires {
    { M::identity() } -> std::same_as<M>;
};

template<typename M>
concept HasTranspose = requires(M& m) {
    { m.transpose() } noexcept -> std::same_as<M&>;
};

template<typename M>
concept HasTransposed = requires(const M& m) {
    { m.transposed() } noexcept -> std::same_as<Matrix<M::cols(), M::rows(), typename M::value_type, M::layout()>>;
};

template<typename A, typename B>
concept MatrixEqualityComparable = requires(const A& a, const B& b) {
    { a == b } noexcept -> std::same_as<bool>;
    { a != b } noexcept -> std::same_as<bool>;
    { a.strict_equal(b) } noexcept -> std::same_as<bool>;
};

template<typename A, typename B>
concept MatrixAdditiveCompatible = requires(A& a, const A& const_a, const B& b) {
    { const_a + b } noexcept -> std::same_as<A>;
    { const_a - b } noexcept -> std::same_as<A>;
    { a += b } noexcept -> std::same_as<A&>;
    { a -= b } noexcept -> std::same_as<A&>;
};

template<typename A, typename B>
concept MatrixMultiplicativeCompatible = requires(const A& a, const B& b) {
    { a * b } noexcept -> std::same_as<Matrix<A::rows(), B::cols(), typename A::value_type, A::layout()>>;
};

template<typename A, typename B>
concept MatrixCompoundMultiplicativeCompatible = requires(A& a, const B& b) {
    { a *= b } noexcept -> std::same_as<A&>;
};

template<typename M, typename V>
concept MatrixVectorMultiplicativeCompatible = requires(const M& m, const V& v) {
    { m * v } noexcept -> std::same_as<VectorType_t<M::rows(), typename M::value_type>>;
};

template<typename M, typename S>
concept MatrixScalarCompatible = requires(M& m, const M& const_m, S scalar) {
    { const_m * scalar } noexcept -> std::same_as<M>;
    { scalar * const_m } noexcept -> std::same_as<M>;
    { const_m / scalar } noexcept -> std::same_as<M>;
    { m *= scalar } noexcept -> std::same_as<M&>;
    { m /= scalar } noexcept -> std::same_as<M&>;
};

template<typename M>
concept HasTrace = requires (const M& m) {
    { m.trace() } noexcept -> std::same_as<typename M::value_type>;
};

template<typename M>
concept HasDeterminant = requires (const M& m) {
    { m.determinant() } noexcept -> std::same_as<typename M::value_type>;
};

template<typename M>
concept HasInverse = requires (const M& m) {
    { m.inverse() } noexcept -> std::same_as<std::optional<M>>;
};

template<typename A, typename B>
concept HasApproxEqual = requires(const A& a, const B& b) {
    { a.approx_equal(b) } noexcept -> std::same_as<bool>;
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

static_assert(
    std::is_constructible_v<Matrix2x2, float, float, float, float>
    && std::is_constructible_v<Matrix2x2, int, int, int, int>
    && !std::is_constructible_v<Matrix2x2, int, int>
    && !std::is_constructible_v<Matrix2x2, int, int, int>
    && !std::is_constructible_v<Matrix2x2, int, int, int, int, int>
    && !std::is_constructible_v<Matrix2x2, bool, bool, bool, bool>
    && !std::is_constructible_v<Matrix2x2, char, char, char, char>
    && !std::is_constructible_v<Matrix2x2, float, float, float, bool>,
    "Matrix variadic constructor must enforce the exact argument count and accept only supported numeric types"
);

static_assert(
    std::is_constructible_v<Matrix<2, 2, int>, int, int, int, int>
    && std::is_constructible_v<Matrix<2, 2, int>, short, long, int, unsigned int>
    && std::is_constructible_v<Matrix<2, 2, float>, double, double, double, double>
    && std::is_constructible_v<Matrix<2, 2, double>, int, float, double, long double>
    && std::is_constructible_v<Matrix<2, 2, double>, float, float, float, float>
    && !std::is_constructible_v<Matrix<2, 2, int>, float, float, float, float>
    && !std::is_constructible_v<Matrix<2, 2, int>, double, double, double, double>
    && !std::is_constructible_v<Matrix<2, 2, int>, int, int, float, int>,
    "Matrix variadic constructor must reject floating-point arguments when the component type is integral"
);

static_assert(
    std::is_constructible_v<Matrix<1, 1>, float>
    && !std::is_convertible_v<float, Matrix<1, 1>>,
    "Matrix variadic constructor should prevent implicit conversions"
);

static_assert(
    std::is_copy_constructible_v<Matrix<1, 1>>
    && std::is_move_constructible_v<Matrix<1, 1>>
    && std::is_copy_constructible_v<Matrix4x4>
    && std::is_move_constructible_v<Matrix4x4>
    && std::is_copy_constructible_v<Matrix<2, 3, float, MatrixLayout::RowMajor>>
    && std::is_move_constructible_v<Matrix<2, 3, float, MatrixLayout::RowMajor>>
    && std::is_copy_constructible_v<Matrix<2, 2, int>>
    && std::is_move_constructible_v<Matrix<2, 2, int>>,
    "Matrix should support copy and move construction"
);

static_assert(
    HasIdentity<Matrix<1, 1>>
    && HasIdentity<Matrix2x2>
    && HasIdentity<Matrix3x3>
    && HasIdentity<Matrix4x4>
    && HasIdentity<Matrix<5, 5>>
    && HasIdentity<Matrix<3, 3, int>>
    && HasIdentity<Matrix<3, 3, double, MatrixLayout::RowMajor>>
    && !HasIdentity<Matrix<2, 3>>
    && !HasIdentity<Matrix<3, 2>>
    && !HasIdentity<Matrix<1, 4>>
    && !HasIdentity<Matrix<4, 1>>
    && !HasIdentity<Matrix<2, 3, float, MatrixLayout::RowMajor>>,
    "Square matrices must provide an identity matrix"
);

static_assert(
    MatrixEqualityComparable<Matrix2x2, Matrix2x2>
    && MatrixEqualityComparable<Matrix3x3, Matrix3x3>
    && MatrixEqualityComparable<Matrix<2, 3>, Matrix<2, 3>>
    && MatrixEqualityComparable<Matrix<2, 2, int>, Matrix<2, 2, int>>
    && MatrixEqualityComparable<Matrix2x2, Matrix<2, 2, float, MatrixLayout::RowMajor>>
    && MatrixEqualityComparable<Matrix<2, 2, float, MatrixLayout::RowMajor>, Matrix2x2>,
    "Compatible matrices must support equality comparisons"
);

static_assert(
    !MatrixEqualityComparable<Matrix2x2, Matrix3x3>
    && !MatrixEqualityComparable<Matrix<2, 3>, Matrix<3, 2>>
    && !MatrixEqualityComparable<Matrix2x2, Matrix<2, 2, double>>
    && !MatrixEqualityComparable<Matrix2x2, Matrix<2, 2, int>>
    && !MatrixEqualityComparable<Matrix2x2, int>,
    "Incompatible matrices must not support equality comparisons"
);

static_assert(
    MatrixAdditiveCompatible<Matrix2x2, Matrix2x2>
    && MatrixAdditiveCompatible<Matrix3x3, Matrix3x3>
    && MatrixAdditiveCompatible<Matrix4x4, Matrix4x4>
    && MatrixAdditiveCompatible<Matrix<2, 3>, Matrix<2, 3>>
    && MatrixAdditiveCompatible<Matrix<3, 2>, Matrix<3, 2>>
    && MatrixAdditiveCompatible<Matrix<1, 1>, Matrix<1, 1>>
    && MatrixAdditiveCompatible<Matrix<2, 2, int>, Matrix<2, 2, int>>
    && MatrixAdditiveCompatible<Matrix<2, 2, double>, Matrix<2, 2, double>>
    && MatrixAdditiveCompatible<Matrix<2, 3, float, MatrixLayout::RowMajor>, Matrix<2, 3>>
    && MatrixAdditiveCompatible<Matrix<2, 3>, Matrix<2, 3, float, MatrixLayout::RowMajor>>,
    "Matrix additive operators must support matching dimensions and component types regardless of storage layout"
);

static_assert(
    !MatrixAdditiveCompatible<Matrix2x2, Matrix3x3>
    && !MatrixAdditiveCompatible<Matrix<2, 3>, Matrix<3, 2>>
    && !MatrixAdditiveCompatible<Matrix<2, 3>, Matrix<2, 4>>
    && !MatrixAdditiveCompatible<Matrix<2, 3>, Matrix<3, 3>>
    && !MatrixAdditiveCompatible<Matrix2x2, Matrix<2, 2, double>>
    && !MatrixAdditiveCompatible<Matrix2x2, Matrix<2, 2, int>>
    && !MatrixAdditiveCompatible<Matrix<2, 2, int>, Matrix<2, 2, unsigned int>>
    && !MatrixAdditiveCompatible<Matrix2x2, float>,
    "Matrix additive operators must reject incompatible dimensions and component types"
);

static_assert(
    MatrixScalarCompatible<Matrix2x2, float>
    && MatrixScalarCompatible<Matrix3x3, int>
    && MatrixScalarCompatible<Matrix4x4, double>
    && MatrixScalarCompatible<Matrix<2, 3>, float>
    && MatrixScalarCompatible<Matrix<3, 2, float, MatrixLayout::RowMajor>, int>
    && MatrixScalarCompatible<Matrix<2, 2, int>, int>
    && MatrixScalarCompatible<Matrix<2, 2, unsigned int>, unsigned int>
    && MatrixScalarCompatible<Matrix<3, 3, double>, long double>,
    "Matrix scalar operators must support compatible numeric types"
);

static_assert(
    !MatrixScalarCompatible<Matrix2x2, bool>
    && !MatrixScalarCompatible<Matrix2x2, char>
    && !MatrixScalarCompatible<Matrix2x2, float*>
    && !MatrixScalarCompatible<Matrix<2, 2, int>, float>
    && !MatrixScalarCompatible<Matrix<2, 2, int>, double>
    && !MatrixScalarCompatible<Matrix<2, 2, unsigned int>, long double>,
    "Matrix scalar operators must reject incompatible scalar types"
);

static_assert(
    HasTranspose<Matrix<1, 1>>
    && HasTranspose<Matrix2x2>
    && HasTranspose<Matrix3x3>
    && HasTranspose<Matrix4x4>
    && HasTranspose<Matrix<3, 3, int>>
    && HasTranspose<Matrix<3, 3, double, MatrixLayout::RowMajor>>,
    "Square matrices must support in-place transposition"
);

static_assert(
    !HasTranspose<Matrix<2, 3>>
    && !HasTranspose<Matrix<3, 2>>
    && !HasTranspose<Matrix<1, 4>>
    && !HasTranspose<Matrix<4, 1>>
    && !HasTranspose<Matrix<2, 3, float, MatrixLayout::RowMajor>>,
    "Non-square matrices must not support in-place transposition"
);

static_assert(
    HasTransposed<Matrix<1, 1>>
    && HasTransposed<Matrix2x2>
    && HasTransposed<Matrix4x4>
    && HasTransposed<Matrix<2, 3>>
    && HasTransposed<Matrix<3, 2>>
    && HasTransposed<Matrix<1, 4>>
    && HasTransposed<Matrix<4, 1>>
    && HasTransposed<Matrix<2, 3, float, MatrixLayout::RowMajor>>
    && HasTransposed<Matrix<3, 2, double>>
    && HasTransposed<Matrix<2, 2, int>>,
    "Matrix transposition must preserve component type and storage layout while swapping dimensions"
);

static_assert(
    MatrixMultiplicativeCompatible<Matrix2x2, Matrix2x2>
    && MatrixMultiplicativeCompatible<Matrix4x4, Matrix4x4>
    && MatrixMultiplicativeCompatible<Matrix<2, 3>, Matrix<3, 2>>
    && MatrixMultiplicativeCompatible<Matrix<2, 3>, Matrix<3, 4>>
    && MatrixMultiplicativeCompatible<Matrix<1, 4>, Matrix<4, 1>>
    && MatrixMultiplicativeCompatible<Matrix<4, 1>, Matrix<1, 4>>
    && MatrixMultiplicativeCompatible<Matrix<2, 2, int>, Matrix<2, 2, int>>
    && MatrixMultiplicativeCompatible<Matrix<2, 3, float, MatrixLayout::RowMajor>, Matrix<3, 2>>,
    "Matrix multiplication must support compatible dimensions and preserve the left-hand component type and storage layout"
);

static_assert(
    !MatrixMultiplicativeCompatible<Matrix2x2, Matrix3x3>
    && !MatrixMultiplicativeCompatible<Matrix<2, 3>, Matrix<2, 3>>
    && !MatrixMultiplicativeCompatible<Matrix<2, 3>, Matrix<4, 2>>
    && !MatrixMultiplicativeCompatible<Matrix2x2, Matrix<2, 2, double>>
    && !MatrixMultiplicativeCompatible<Matrix2x2, Matrix<2, 2, int>>,
    "Matrix multiplication must reject incompatible dimensions and component types"
);

static_assert(
    MatrixCompoundMultiplicativeCompatible<Matrix2x2, Matrix2x2>
    && MatrixCompoundMultiplicativeCompatible<Matrix4x4, Matrix4x4>
    && MatrixCompoundMultiplicativeCompatible<Matrix<2, 3>, Matrix3x3>
    && MatrixCompoundMultiplicativeCompatible<Matrix<3, 2>, Matrix2x2>
    && MatrixCompoundMultiplicativeCompatible<Matrix<1, 4>, Matrix4x4>
    && MatrixCompoundMultiplicativeCompatible<Matrix<4, 1>, Matrix<1, 1>>
    && MatrixCompoundMultiplicativeCompatible<Matrix<2, 3, float, MatrixLayout::RowMajor>, Matrix3x3>,
    "Matrix compound multiplication must preserve the dimensions of the left-hand operand"
);

static_assert(
    !MatrixCompoundMultiplicativeCompatible<Matrix2x2, Matrix3x3>
    && !MatrixCompoundMultiplicativeCompatible<Matrix<2, 3>, Matrix<3, 2>>
    && !MatrixCompoundMultiplicativeCompatible<Matrix<2, 3>, Matrix<3, 4>>
    && !MatrixCompoundMultiplicativeCompatible<Matrix2x2, Matrix<2, 2, double>>
    && !MatrixCompoundMultiplicativeCompatible<const Matrix2x2, Matrix2x2>,
    "Matrix compound multiplication must reject incompatible matrices and const left-hand operands"
);

static_assert(
    MatrixVectorMultiplicativeCompatible<Matrix2x2, Vector2>
    && MatrixVectorMultiplicativeCompatible<Matrix3x3, Vector3>
    && MatrixVectorMultiplicativeCompatible<Matrix4x4, Vector4>
    && MatrixVectorMultiplicativeCompatible<Matrix<2, 3>, Vector3>
    && MatrixVectorMultiplicativeCompatible<Matrix<3, 4>, Vector4>
    && MatrixVectorMultiplicativeCompatible<Matrix<3, 2, float, MatrixLayout::RowMajor>, Vector2>
    && MatrixVectorMultiplicativeCompatible<Matrix<3, 2, int>, Vector2i>
    && MatrixVectorMultiplicativeCompatible<Matrix<2, 3, double>, Vector3d>
    && MatrixVectorMultiplicativeCompatible<Matrix<4, 3, unsigned int>, Vector<3, unsigned int>>,
    "Matrix-vector multiplication must support compatible dimensions and component types"
);

static_assert(
    !MatrixVectorMultiplicativeCompatible<Matrix2x2, Vector3>
    && !MatrixVectorMultiplicativeCompatible<Matrix4x4, Vector2>
    && !MatrixVectorMultiplicativeCompatible<Matrix<1, 3>, Vector3>
    && !MatrixVectorMultiplicativeCompatible<Matrix<5, 3>, Vector3>
    && !MatrixVectorMultiplicativeCompatible<Matrix<3, 3, double>, Vector3>
    && !MatrixVectorMultiplicativeCompatible<Matrix<3, 3, int>, Vector3>
    && !MatrixVectorMultiplicativeCompatible<Matrix<2, 3, double>, Vector3i>
    && !MatrixVectorMultiplicativeCompatible<Matrix<5, 3, int>, Vector3i>,
    "Matrix-vector multiplication must reject incompatible dimensions and component types"
);

static_assert(
    HasTrace<Matrix<1, 1>>
    && HasTrace<Matrix2x2>
    && HasTrace<Matrix3x3>
    && HasTrace<Matrix4x4>
    && HasTrace<Matrix<3, 3, int>>
    && HasTrace<Matrix<3, 3, double, MatrixLayout::RowMajor>>,
    "Square matrices must support trace computation"
);

static_assert(
    !HasTrace<Matrix<2, 3>>
    && !HasTrace<Matrix<3, 2>>
    && !HasTrace<Matrix<1, 4>>
    && !HasTrace<Matrix<4, 1>>,
    "Non-square matrices must not support trace computation"
);

static_assert(
    HasDeterminant<Matrix<1, 1>>
    && HasDeterminant<Matrix2x2>
    && HasDeterminant<Matrix3x3>
    && HasDeterminant<Matrix4x4>
    && HasDeterminant<Matrix<5, 5>>
    && HasDeterminant<Matrix<4, 4, int>>
    && HasDeterminant<Matrix<4, 4, double, MatrixLayout::RowMajor>>
    && HasDeterminant<Matrix<4, 4, long double>>,
    "Square matrices with signed component types must support determinant computation"
);

static_assert(
    !HasDeterminant<Matrix<2, 3>>
    && !HasDeterminant<Matrix<3, 2>>
    && !HasDeterminant<Matrix<2, 2, unsigned int>>
    && !HasDeterminant<Matrix<4, 4, unsigned int>>,
    "Determinant must reject non-square matrices and unsigned component types"
);

static_assert(
    HasInverse<Matrix<1, 1>>
    && HasInverse<Matrix2x2>
    && HasInverse<Matrix3x3>
    && HasInverse<Matrix4x4>
    && HasInverse<Matrix<5, 5>>
    && HasInverse<Matrix<3, 3, double, MatrixLayout::RowMajor>>
    && HasInverse<Matrix<4, 4, long double>>,
    "Square floating-point matrices must support inversion"
);

static_assert(
    !HasInverse<Matrix<2, 3>>
    && !HasInverse<Matrix<3, 2>>
    && !HasInverse<Matrix<2, 2, int>>
    && !HasInverse<Matrix<4, 4, unsigned int>>,
    "Matrix inversion must reject non-square matrices and integral component types"
);

static_assert(
    HasApproxEqual<Matrix2x2, Matrix2x2>
    && HasApproxEqual<Matrix3x3, Matrix3x3>
    && HasApproxEqual<Matrix4x4, Matrix4x4>
    && HasApproxEqual<Matrix<2, 3>, Matrix<2, 3>>
    && HasApproxEqual<Matrix<2, 3, float, MatrixLayout::RowMajor>, Matrix<2, 3, float, MatrixLayout::ColumnMajor>>
    && HasApproxEqual<Matrix<3, 3, double>, Matrix<3, 3, double>>
    && HasApproxEqual<Matrix<3, 3, long double>, Matrix<3, 3, long double>>,
    "Approximate matrix equality must support compatible floating-point matrices"
);

static_assert(
    !HasApproxEqual<Matrix<2, 3>, Matrix<3, 2>>
    && !HasApproxEqual<Matrix<2, 2, int>, Matrix<2, 2, int>>
    && !HasApproxEqual<Matrix<2, 2, unsigned int>, Matrix<2, 2, unsigned int>>
    && !HasApproxEqual<Matrix<2, 2, float>, Matrix<2, 2, double>>,
    "Approximate matrix equality must reject incompatible matrices"
);