#pragma once

#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/utilities/approx_equal.hpp>
#include <genesis/vectors/vector_traits.hpp>
#include <genesis/concepts/numeric.hpp>

#include <type_traits>
#include <stdexcept>
#include <optional>
#include <concepts>
#include <utility>
#include <cstddef>
#include <cstdlib>
#include <cassert>
#include <limits>
#include <array>

/**
 * @file matrix.hpp
 * @brief Defines the generic matrix type and predefined matrix aliases.
 * @since 0.3.0
 */

namespace genesis::math {
    /**
     * @brief Fixed-size matrix with configurable dimensions, component type and storage layout.
     *
     * Stores elements in contiguous memory using either row-major or
     * column-major ordering. All elements are initialized to zero by default.
     *
     * Elements are accessed using zero-based row and column indices,
     * regardless of the underlying storage layout.
     *
     * @tparam Rows Number of rows.
     * @tparam Cols Number of columns.
     * @tparam T Numeric component type. Defaults to float.
     * @tparam Layout Memory layout. Defaults to MatrixLayout::ColumnMajor.
     *
     * @note Both dimensions must be greater than zero.
     * @note The total number of elements must be representable by std::size_t.
     * @note The component type must satisfy the Numeric concept.
     * @note The storage layout must be either MatrixLayout::RowMajor
     *       or MatrixLayout::ColumnMajor.
     * @since 0.3.0
     */
    template<
        std::size_t Rows, std::size_t Cols, 
        Numeric T = float, 
        MatrixLayout Layout = MatrixLayout::ColumnMajor
    > requires(
        Rows > 0 
        && Cols > 0 
        && (Layout == MatrixLayout::RowMajor || Layout == MatrixLayout::ColumnMajor)
        && (Rows <= (std::numeric_limits<std::size_t>::max() / Cols))
    )
    struct Matrix {
        public:
            /// @brief Type of the matrix components.
            /// @since 0.3.0
            using value_type = T;

            /**
             * @brief Constructs a zero-initialized matrix.
             *
             * @since 0.3.0
             */
            constexpr Matrix() noexcept = default;

            /**
             * @brief Constructs a matrix from a sequence of numeric values.
             *
             * Values are provided in row-major order, regardless of the
             * matrix's internal storage layout.
             *
             * @tparam Args Types of the initialization arguments.
             * @param args Values used to initialize the matrix elements.
             *
             * @note The number of arguments must equal Rows * Cols.
             * @note All argument types must satisfy the Numeric concept.
             * @note Floating-point arguments are not accepted when the
             *       matrix component type is integral.
             *
             * @warning Numeric conversions may result in precision loss
             *          or changes in value.
             *
             * @pre Conversions to floating-point component types must
             *      remain within the supported representable range.
             *
             * @since 0.3.0
             */
            template<
                typename... Args
            > requires(
                sizeof...(Args) == (Rows * Cols)
                && (Numeric<Args> && ...)
                && (!(std::is_integral_v<T> && std::is_floating_point_v<Args>) && ...)
            )
            constexpr explicit Matrix(Args... args) noexcept {
                const std::array<T, Rows * Cols> values = { static_cast<T>(args)... };
                for (std::size_t row = 0; row < Rows; row++) {
                    for (std::size_t col = 0; col < Cols; col++) {
                        (*this)(row, col) = values[row * Cols + col];
                    }
                }
            }

            /**
             * @brief Compares two matrices for exact numerical equality.
             *
             * Matrices are equal when all corresponding elements are equal,
             * regardless of their storage layouts.
             *
             * @tparam OtherLayout Storage layout of the other matrix.
             * @param other Matrix to compare against.
             * @return True if all corresponding elements are equal.
             *
             * @note Both matrices must have the same dimensions and component type.
             * @note Floating-point comparisons are exact, without a tolerance.
             * @note A matrix containing NaN does not compare equal to itself.
             *
             * @since 0.3.0
             */
            template<MatrixLayout OtherLayout>
            constexpr bool operator==(const Matrix<Rows, Cols, T, OtherLayout>& other) const noexcept {
                for (std::size_t row = 0; row < Rows; row++) {
                    for (std::size_t col = 0; col < Cols; col++) {
                        if ((*this)(row, col) != other(row, col)) {
                            return false;
                        }
                    }
                }

                return true;
            }

            /**
             * @brief Compares two matrices for strict equality.
             *
             * Unlike operator==, this comparison also requires both matrices
             * to use the same storage layout.
             *
             * @tparam OtherLayout Storage layout of the other matrix.
             * @param other Matrix to compare against.
             * @return True if the storage layouts and all corresponding
             *         elements are equal.
             *
             * @note This operation compares numerical values, not their
             *       binary representations.
             *
             * @since 0.3.0
             */
            template<MatrixLayout OtherLayout>
            constexpr bool strict_equal(const Matrix<Rows, Cols, T, OtherLayout>& other) const noexcept {
                if constexpr (Layout != OtherLayout) {
                    return false;
                } else {
                    return (*this) == other;
                }
            }

            /**
             * @brief Checks whether this matrix is approximately equal to another.
             *
             * Compares corresponding elements using absolute and relative
             * floating-point tolerances, independently of the storage layout.
             *
             * @tparam OtherLayout Storage layout of the other matrix.
             * @param other The matrix to compare with.
             * @param abs_tol Absolute tolerance.
             * @param rel_tol Relative tolerance.
             * @return True if all corresponding elements are approximately equal.
             *
             * @note Available only for floating-point component types.
             * @note Time complexity is O(Rows * Cols).
             *
             * @see genesis::math::approx_equal
             *
             * @since 0.3.1
             */
            template<MatrixLayout OtherLayout>
            constexpr bool approx_equal(
                const Matrix<Rows, Cols, T, OtherLayout>& other,
                T abs_tol = T{8} * std::numeric_limits<T>::epsilon(),
                T rel_tol = T{8} * std::numeric_limits<T>::epsilon()
            ) const noexcept requires(std::is_floating_point_v<T>) {
                for (std::size_t row = 0; row < Rows; row++) {
                    for (std::size_t col = 0; col < Cols; col++) {
                        if (!genesis::math::approx_equal(
                            (*this)(row, col), other(row, col),
                            abs_tol, rel_tol
                        )) {
                            return false;
                        }
                    }
                }
            
                return true;
            }

            /**
             * @brief Returns a mutable reference to the element at the specified position.
             *
             * @param row Zero-based row index.
             * @param col Zero-based column index.
             * @return Reference to the requested element.
             *
             * @pre row < Rows and col < Cols.
             * @warning Invalid indices terminate the program in both
             *          Debug and Release configurations.
             *
             * @see at()
             *
             * @since 0.3.0
             */
            constexpr T& operator()(std::size_t row, std::size_t col) noexcept {
                assert(row < Rows && col < Cols);

                if (row >= Rows || col >= Cols) {
                    std::abort();
                }

                return m_data[index(row, col)];
            }

            /**
             * @brief Returns a const reference to the element at the specified position.
             *
             * @param row Zero-based row index.
             * @param col Zero-based column index.
             * @return Const reference to the requested element.
             *
             * @pre row < Rows and col < Cols.
             * @warning Invalid indices terminate the program in both
             *          Debug and Release configurations.
             *
             * @see at()
             *
             * @since 0.3.0
             */
            constexpr const T& operator()(std::size_t row, std::size_t col) const noexcept {
                assert(row < Rows && col < Cols);

                if (row >= Rows || col >= Cols) {
                    std::abort();
                }

                return m_data[index(row, col)];
            }

            /**
             * @brief Adds another matrix to this matrix element-wise.
             *
             * @tparam OtherLayout Storage layout of the other matrix.
             * @param other Matrix to add.
             * @return Reference to this matrix.
             *
             * @note Both matrices must have the same dimensions and component type.
             * @note The storage layout of this matrix is preserved.
             *
             * @warning Signed integer arithmetic overflow results in undefined behavior.
             *
             * @since 0.3.0
             */
            template<MatrixLayout OtherLayout>
            constexpr Matrix& operator+=(const Matrix<Rows, Cols, T, OtherLayout>& other) noexcept {
                for (std::size_t row = 0; row < Rows; row++) {
                    for (std::size_t col = 0; col < Cols; col++) {
                        (*this)(row, col) += other(row, col);
                    }
                }

                return *this;
            }

            /**
             * @brief Returns the element-wise sum of two matrices.
             *
             * @tparam OtherLayout Storage layout of the other matrix.
             * @param other Matrix to add.
             * @return A new matrix containing the sum.
             *
             * @note Both matrices must have the same dimensions and component type.
             * @note The result preserves the storage layout of the left-hand operand.
             * @note Neither operand is modified.
             *
             * @warning Signed integer arithmetic overflow results in undefined behavior.
             *
             * @since 0.3.0
             */
            template<MatrixLayout OtherLayout>
            constexpr Matrix operator+(const Matrix<Rows, Cols, T, OtherLayout>& other) const noexcept {
                Matrix result = *this;
                result += other;
                return result;
            }

            /**
             * @brief Subtracts another matrix from this matrix element-wise.
             *
             * @tparam OtherLayout Storage layout of the other matrix.
             * @param other Matrix to subtract.
             * @return Reference to this matrix.
             *
             * @note Both matrices must have the same dimensions and component type.
             * @note The storage layout of this matrix is preserved.
             *
             * @warning Signed integer arithmetic overflow results in undefined behavior.
             *
             * @since 0.3.0
             */            
            template<MatrixLayout OtherLayout>
            constexpr Matrix& operator-=(const Matrix<Rows, Cols, T, OtherLayout>& other) noexcept {
                for (std::size_t row = 0; row < Rows; row++) {
                    for (std::size_t col = 0; col < Cols; col++) {
                        (*this)(row, col) -= other(row, col);
                    }
                }

                return *this;
            }

            /**
             * @brief Returns the element-wise difference between two matrices.
             *
             * @tparam OtherLayout Storage layout of the other matrix.
             * @param other Matrix to subtract.
             * @return A new matrix containing the difference.
             *
             * @note Both matrices must have the same dimensions and component type.
             * @note The result preserves the storage layout of the left-hand operand.
             * @note Neither operand is modified.
             *
             * @warning Signed integer arithmetic overflow results in undefined behavior.
             *
             * @since 0.3.0
             */
            template<MatrixLayout OtherLayout>
            constexpr Matrix operator-(const Matrix<Rows, Cols, T, OtherLayout>& other) const noexcept {
                Matrix result = *this;
                result -= other;
                return result;
            }

            /**
             * @brief Multiplies all matrix elements by a scalar.
             *
             * @tparam S Numeric type of the scalar.
             * @param scalar Scalar multiplier.
             * @return Reference to this matrix.
             *
             * @note The scalar is converted to the matrix component type before multiplication.
             * @note Floating-point scalars are not accepted for integral matrices.
             * @note The storage layout is preserved.
             *
             * @warning Numeric conversions may result in precision loss or changes in value.
             * @warning Signed integer arithmetic overflow results in undefined behavior.
             *
             * @since 0.3.0
             */
            template<Numeric S>
            requires(!(std::is_integral_v<T> && std::is_floating_point_v<S>))
            constexpr Matrix& operator*=(const S scalar) noexcept {
                const T value = static_cast<T>(scalar);
                for (T& element : m_data) {
                    element *= value;
                }

                return *this;
            }

            /**
             * @brief Returns the product of this matrix and a scalar.
             *
             * @tparam S Numeric type of the scalar.
             * @param scalar Scalar multiplier.
             * @return A new matrix containing the scaled elements.
             *
             * @note The original matrix is not modified.
             * @note The result preserves the component type and storage layout.
             * @see operator*=
             *
             * @since 0.3.0
             */
            template<Numeric S>
            requires(!(std::is_integral_v<T> && std::is_floating_point_v<S>))
            constexpr Matrix operator*(const S scalar) const noexcept {
                Matrix result = *this;
                result *= scalar;
                return result;
            }
            
            /**
             * @brief Returns the product of two matrices.
             *
             * @tparam OtherCols Number of columns of the other matrix.
             * @tparam OtherLayout Storage layout of the other matrix.
             * @param other Matrix to multiply by.
             * @return A new matrix with Rows rows and OtherCols columns.
             *
             * @note The number of columns of this matrix must match
             *       the number of rows of the other matrix.
             * @note The result preserves the component type and storage
             *       layout of the left-hand operand.
             * @note Neither operand is modified.
             *
             * @warning Signed integer arithmetic overflow results in undefined behavior.
             *
             * @since 0.3.0
             */
            template<std::size_t OtherCols, MatrixLayout OtherLayout>
            constexpr Matrix<Rows, OtherCols, T, Layout> operator*(
                const Matrix<Cols, OtherCols, T, OtherLayout>& other
            ) const noexcept {
                Matrix<Rows, OtherCols, T, Layout> result;

                if constexpr (Layout == MatrixLayout::ColumnMajor) {
                    for (std::size_t col = 0; col < OtherCols; col++) {
                        for (std::size_t k = 0; k < Cols; k++) {
                            for (std::size_t row = 0; row < Rows; row++) {
                                result(row, col) += (*this)(row, k) * other(k, col);
                            }
                        }
                    }
                } else {
                    for (std::size_t row = 0; row < Rows; row++) {
                        for (std::size_t col = 0; col < OtherCols; col++) {
                            for (std::size_t k = 0; k < Cols; k++) {
                                result(row, col) += (*this)(row, k) * other(k, col);
                            }
                        }
                    }
                }
                

                return result;
            }

            /**
             * @brief Multiplies this matrix by another matrix in-place.
             *
             * @tparam OtherLayout Storage layout of the other matrix.
             * @param other Square matrix to multiply by.
             * @return Reference to this matrix.
             *
             * @note The other matrix must have Cols rows and Cols columns.
             * @note The dimensions, component type and storage layout
             *       of this matrix are preserved.
             * @note The product is computed before modifying this matrix.
             * @note Self-multiplication is supported.
             *
             * @warning Signed integer arithmetic overflow results in undefined behavior.
             *
             * @since 0.3.0
             */
            template<MatrixLayout OtherLayout>
            constexpr Matrix& operator*=(const Matrix<Cols, Cols, T, OtherLayout>& other) noexcept {
                (*this) = (*this) * other;
                return *this;
            }

            /**
             * @brief Returns the product of this matrix and a column vector.
             *
             * The resulting vector is computed as:
             *
             * \f[
             * r_i = \sum_{k=0}^{Cols-1} A_{ik}v_k
             * \f]
             *
             * @tparam V Type of the input vector.
             * @param other Column vector to multiply by.
             * @return A new vector with Rows components.
             *
             * @note The number of matrix columns must match the vector dimension.
             * @note The matrix and vector must have the same component type.
             * @note Only result dimensions 2, 3, and 4 are supported.
             * @note The operation is independent of the matrix storage layout.
             * @note Neither operand is modified.
             * @note Supports both integral and floating-point component types.
             * @note Support for non-float vector components was introduced in 0.4.0.
             *
             * @warning Integral arithmetic is not checked for overflow.
             *
             * @see VectorLike
             * @see VectorType_t
             *
             * @since 0.3.0
             */
            template<VectorLike V>
            requires (
                Cols == V::size()
                && std::same_as<T, typename V::value_type>
                && (Rows >= 2 && Rows <= 4)
            )
            constexpr auto operator*(const V& other) const noexcept {
                VectorType_t<Rows, T> result{};
                for (std::size_t row = 0; row < Rows; row++) {
                    for (std::size_t k = 0; k < Cols; k++) {
                        result[row] += (*this)(row, k) * other[k];
                    }
                }

                return result;
            }

            /**
             * @brief Divides all matrix elements by a scalar.
             *
             * @tparam S Numeric type of the scalar.
             * @param scalar Scalar divisor.
             * @return Reference to this matrix.
             *
             * @note The scalar is converted to the matrix component type before division.
             * @note Floating-point scalars are not accepted for integral matrices.
             * @note Integral division truncates toward zero.
             * @note Floating-point division follows the underlying floating-point arithmetic.
             * @note The storage layout is preserved.
             *
             * @warning Integral division by zero terminates the program.
             * @warning Dividing the minimum signed integral component value by -1
             *          terminates the program.
             * @warning Floating-point division by zero is not checked.
             * @warning Numeric conversions may result in precision loss or changes in value.
             *
             * @since 0.3.0
             */
            template<Numeric S>
            requires(!(std::is_integral_v<T> && std::is_floating_point_v<S>))
            constexpr Matrix& operator/=(const S scalar) noexcept {
                const T value = static_cast<T>(scalar);
                if constexpr (std::is_integral_v<T>) {
                    if (value == T{}) {
                        std::abort();
                    }
                }

                for (T& element : m_data) {
                    if constexpr (std::is_signed_v<T> && std::is_integral_v<T>) {
                        if (element == std::numeric_limits<T>::min() && value == T{-1}) {
                            std::abort();
                        }
                    }

                    element /= value;
                }

                return *this;
            }

            /**
             * @brief Returns the result of dividing this matrix by a scalar.
             *
             * @tparam S Numeric type of the scalar.
             * @param scalar Scalar divisor.
             * @return A new matrix containing the divided elements.
             *
             * @note The original matrix is not modified.
             * @note The result preserves the component type and storage layout.
             * @note Uses the same division behavior and validation as operator/=.
             *
             * @see operator/=
             *
             * @since 0.3.0
             */
            template<Numeric S>
            requires(!(std::is_integral_v<T> && std::is_floating_point_v<S>))
            constexpr Matrix operator/(const S scalar) const noexcept {
                Matrix result = *this;
                result /= scalar;
                return result;
            }

            /**
             * @brief Returns the transpose of this matrix.
             *
             * The rows and columns of the original matrix are exchanged.
             *
             * @return A new matrix with swapped dimensions.
             *
             * @note The original matrix is not modified.
             * @note The component type and storage layout are preserved.
             * @note Supports both square and rectangular matrices.
             *
             * @since 0.3.0
             */
            constexpr Matrix<Cols, Rows, T, Layout> transposed() const noexcept {
                Matrix<Cols, Rows, T, Layout> result;

                for (std::size_t row = 0; row < Rows; row++) {
                    for (std::size_t col = 0; col < Cols; col++) {
                        result(col, row) = (*this)(row, col);
                    }
                }

                return result;
            }

            /**
             * @brief Transposes this matrix in-place.
             *
             * Exchanges corresponding elements across the main diagonal
             * without allocating an additional matrix.
             *
             * @return Reference to this matrix.
             *
             * @note Available only for square matrices.
             * @note The component type and storage layout are preserved.
             *
             * @since 0.3.0
             */
            constexpr Matrix& transpose() noexcept requires(Rows == Cols) {
                for (std::size_t row = 0; row < Rows; row++) {
                    for (std::size_t col = row + 1; col < Cols; col++) {
                        std::swap((*this)(row, col), (*this)(col, row));
                    }
                }

                return *this;
            }

            /**
             * @brief Computes the trace of this matrix.
             *
             * The trace is the sum of the elements on the main diagonal.
             *
             * \f[
             * \mathrm{tr}(A) = \sum_{i=0}^{Rows-1} A_{ii}
             * \f]
             *
             * @return The sum of the diagonal elements.
             *
             * @note Available only for square matrices.
             * @note Independent of the storage layout.
             * @note Time complexity is O(Rows).
             *
             * @warning Signed integer arithmetic overflow results in undefined behavior.
             *
             * @since 0.3.0
             */
            constexpr T trace() const noexcept requires(Rows == Cols) {
                T result {};
                for (std::size_t i = 0; i < Rows; i++) {
                    result += (*this)(i, i);
                }

                return result;
            }

            /**
             * @brief Computes the determinant of this matrix.
             *
             * Uses direct formulas for matrices of orders one through four,
             * including a specialized 4x4 formula based on complementary
             * 2x2 minors. Uses the Bareiss algorithm for larger matrices.
             *
             * @return The determinant of this matrix.
             *
             * @note Available only for square matrices with signed component types.
             * @note The original matrix is not modified.
             * @note Independent of the storage layout.
             * @note Partial pivoting is used by the general Bareiss
             *       algorithm for floating-point component types.
             * @note A zero determinant indicates a singular matrix in exact arithmetic.
             * @note Time complexity is O(Rows^3) for the general algorithm.
             * @note Auxiliary space complexity is O(Rows^2) for the general algorithm.
             *
             * @warning Signed integer arithmetic overflow results in undefined behavior.
             * @warning Intermediate values may exceed the representable range
             *          even when the final determinant is representable.
             * @warning Floating-point computations are subject to rounding errors,
             *          overflow, and underflow.
             *
             * @since 0.3.0
             */
            constexpr T determinant() const noexcept requires(Rows == Cols && std::is_signed_v<T>) {
                if constexpr (Rows == 1) {
                    return (*this)(0, 0);
                } else if constexpr (Rows == 2) {
                    return ((*this)(0, 0) * (*this)(1, 1)) - ((*this)(0, 1) * (*this)(1, 0));
                } else if constexpr (Rows == 3) {
                    const T a = (*this)(0, 0);
                    const T b = (*this)(0, 1);
                    const T c = (*this)(0, 2);
                    const T d = (*this)(1, 0);
                    const T e = (*this)(1, 1);
                    const T f = (*this)(1, 2);
                    const T g = (*this)(2, 0);
                    const T h = (*this)(2, 1);
                    const T i = (*this)(2, 2);

                    return ((a * e * i) + (b * f * g) + (c * d * h)) - ((c * e * g) + (b * d * i) + (a * f * h));
                } else if constexpr (Rows == 4) {
                    const T a = (*this)(0, 0);
                    const T b = (*this)(0, 1);
                    const T c = (*this)(0, 2);
                    const T d = (*this)(0, 3);
                    const T e = (*this)(1, 0);
                    const T f = (*this)(1, 1);
                    const T g = (*this)(1, 2);
                    const T h = (*this)(1, 3);
                    const T i = (*this)(2, 0);
                    const T j = (*this)(2, 1);
                    const T k = (*this)(2, 2);
                    const T l = (*this)(2, 3);
                    const T m = (*this)(3, 0);
                    const T n = (*this)(3, 1);
                    const T o = (*this)(3, 2);
                    const T p = (*this)(3, 3);

                    const T s0 = (a * f) - (b * e);
                    const T s1 = (a * g) - (c * e);
                    const T s2 = (a * h) - (d * e);
                    const T s3 = (b * g) - (c * f);
                    const T s4 = (b * h) - (d * f);
                    const T s5 = (c * h) - (d * g);
                    const T c0 = (i * n) - (j * m);
                    const T c1 = (i * o) - (k * m);
                    const T c2 = (i * p) - (l * m);
                    const T c3 = (j * o) - (k * n);
                    const T c4 = (j * p) - (l * n);
                    const T c5 = (k * p) - (l * o);

                    return (s0 * c5) - (s1 * c4) + (s2 * c3) + (s3 * c2) - (s4 * c1) + (s5 * c0);
                } else {
                    Matrix result = (*this);
                    T previous_pivot = 1;
                    T sign = 1;

                    for (std::size_t k = 0; k < Rows - 1; k++) {
                        std::size_t pivot_row = k;
                        if constexpr (std::is_floating_point_v<T>) {
                            for (std::size_t row = k + 1; row < Rows; row++) {
                                const T rk_abs = result(row, k) < T{} ? -result(row, k) : result(row, k);
                                const T pk_abs = result(pivot_row, k) < T{} ? -result(pivot_row, k) : result(pivot_row, k);
                                if (rk_abs > pk_abs) {
                                    pivot_row = row;
                                }
                            }
                        } else {
                            while (pivot_row < Rows && result(pivot_row, k) == T{}) {
                                pivot_row++;
                            }
                        }

                        if (pivot_row == Rows || result(pivot_row, k) == T{}) {
                            return T{};
                        }

                        if (pivot_row != k) {
                            for (std::size_t col = 0; col < Cols; col++) {
                                std::swap(result(k, col), result(pivot_row, col));
                            }

                            sign = -sign;
                        }

                        const T pivot = result(k, k);
                        for (std::size_t row = k + 1; row < Rows; row++) {
                            for (std::size_t col = k + 1; col < Cols; col++) {
                                result(row, col) = ((pivot * result(row, col)) - (result(row, k) * result(k, col))) / previous_pivot;
                            }

                            result(row, k) = 0;
                        }

                        previous_pivot = pivot;
                    }

                    return sign * result(Rows - 1, Cols - 1);
                }
            }

            /**
             * @brief Computes the inverse of this matrix.
             *
             * Uses Gauss-Jordan elimination with partial pivoting.
             *
             * The inverse satisfies:
             *
             * \f[
             * AA^{-1} = A^{-1}A = I
             * \f]
             *
             * @return The inverse matrix, or std::nullopt if a zero pivot
             *         is encountered.
             *
             * @note Available only for square floating-point matrices.
             * @note The original matrix is not modified.
             * @note The component type and storage layout are preserved.
             * @note Time complexity is O(Rows^3).
             * @note Auxiliary space complexity is O(Rows^2).
             *
             * @warning Floating-point computations are subject to rounding errors,
             *          overflow, and underflow.
             * @warning Nearly singular matrices may produce numerically
             *          inaccurate results.
             * @warning Non-finite input values are not explicitly handled.
             *
             * @since 0.3.0
             */
            constexpr std::optional<Matrix> inverse() const noexcept requires(Rows == Cols && std::is_floating_point_v<T>) {
                Matrix working = (*this);
                Matrix result = identity();

                for (std::size_t k = 0; k < Rows; k++) {
                    std::size_t pivot_row = k;
                    for (std::size_t row = k + 1; row < Rows; row++) {
                        const T rk_abs = working(row, k) < T{} ? -working(row, k) : working(row, k);
                        const T pk_abs = working(pivot_row, k) < T{} ? -working(pivot_row, k) : working(pivot_row, k);
                        if (rk_abs > pk_abs) {
                            pivot_row = row;
                        }
                    }

                    if (working(pivot_row, k) == T{}) {
                        return std::nullopt;
                    }

                    if (pivot_row != k) {
                        for (std::size_t col = 0; col < Cols; col++) {
                            std::swap(working(k, col), working(pivot_row, col));
                            std::swap(result(k, col), result(pivot_row, col));
                        }
                    }

                    const T pivot = working(k, k);
                    for (std::size_t col = 0; col < Cols; col++) {
                        working(k, col) /= pivot;
                        result(k, col) /= pivot;
                    }

                    for (std::size_t row = 0; row < Rows; row++) {
                        if (row == k) {
                            continue;
                        }

                        const T factor = working(row, k);
                        for (std::size_t col = 0; col < Cols; col++) {
                            working(row, col) -= factor * working(k, col);
                            result(row, col) -= factor * result(k, col);
                        }
                    }
                }

                return result;
            } 

            /**
             * @brief Returns a mutable pointer to the underlying storage.
             *
             * @return Pointer to the first element of the contiguous storage.
             *
             * @note Elements are arranged according to the matrix storage layout.
             *
             * @since 0.3.0
             */
            constexpr T* data() noexcept {
                return m_data.data();
            }

            /**
             * @brief Returns a pointer to the read-only underlying storage.
             *
             * @return Pointer to the first element of the contiguous storage.
             *
             * @note Elements are arranged according to the matrix storage layout.
             *
             * @since 0.3.0
             */
            constexpr const T* data() const noexcept {
                return m_data.data();
            }

            /**
             * @brief Returns a mutable reference to an element with bounds checking.
             *
             * @param row Zero-based row index.
             * @param col Zero-based column index.
             * @return Reference to the requested element.
             *
             * @throws std::out_of_range If the row or column index is out of bounds.
             *
             * @since 0.3.1
             */
            constexpr T& at(std::size_t row, std::size_t col) {
                if (row >= Rows || col >= Cols) {
                    throw std::out_of_range("Matrix index out of range");
                }

                return m_data[index(row, col)];
            }

            /**
             * @brief Returns a const reference to an element with bounds checking.
             *
             * @param row Zero-based row index.
             * @param col Zero-based column index.
             * @return Const reference to the requested element.
             *
             * @throws std::out_of_range If the row or column index is out of bounds.
             *
             * @since 0.3.1
             */
            constexpr const T& at(std::size_t row, std::size_t col) const {
                if (row >= Rows || col >= Cols) {
                    throw std::out_of_range("Matrix index out of range");
                }

                return m_data[index(row, col)];
            }

            /**
             * @brief Creates an identity matrix.
             *
             * All elements on the main diagonal are set to one,
             * while all remaining elements are set to zero.
             *
             * @return The identity matrix.
             *
             * @note Available only for square matrices.
             *
             * @since 0.3.0
             */
            constexpr static Matrix identity() noexcept requires(Rows == Cols) {
                Matrix result;
                for (std::size_t i = 0; i < Rows; i++) {
                    result(i, i) = static_cast<T>(1);
                }

                return result;
            }

            /**
             * @brief Returns the number of rows.
             * @return Number of rows in the matrix.
             *
             * @since 0.3.0
             */
            static constexpr std::size_t rows() noexcept {
                return Rows;
            }

            /**
             * @brief Returns the number of columns.
             * @return Number of columns in the matrix.
             *
             * @since 0.3.0
             */
            static constexpr std::size_t cols() noexcept {
                return Cols;
            }

            /**
             * @brief Returns the total number of elements.
             * @return Product of the number of rows and columns.
             *
             * @since 0.3.0
             */
            static constexpr std::size_t size() noexcept {
                return Rows * Cols;
            }

            /**
             * @brief Returns the matrix storage layout.
             * @return Row-major or column-major storage layout.
             *
             * @since 0.3.0
             */
            static constexpr MatrixLayout layout() noexcept {
                return Layout;
            }

            /**
             * @brief Checks whether the matrix is square.
             * @return True if the number of rows equals the number of columns,
             *         false otherwise.
             *
             * @since 0.3.0
             */
            static constexpr bool is_square() noexcept {
                return Rows == Cols;
            }
        private:
            /// @brief Contiguous, zero-initialized storage for the matrix elements.
            /// @since 0.3.0
            std::array<T, Rows * Cols> m_data {};

            /**
             * @brief Converts a row and column pair into a linear storage index.
             *
             * The index is calculated according to the selected storage layout:
             *
             * Row-major:
             * @f[
             *     i = r \cdot Cols + c
             * @f]
             *
             * Column-major:
             * @f[
             *     i = c \cdot Rows + r
             * @f]
             *
             * @param row Zero-based row index.
             * @param col Zero-based column index.
             * @return Linear index into the underlying storage.
             *
             * @pre row < Rows and col < Cols.
             * @note This function does not perform bounds checking.
             *
             * @since 0.3.0
             */
            static constexpr std::size_t index(std::size_t row, std::size_t col) noexcept {
                if constexpr (Layout == MatrixLayout::RowMajor) {
                    return (row * Cols) + col;
                } else {
                    return (col * Rows) + row;
                }
            }
    };

    /**
     * @brief Returns the product of a scalar and a matrix.
     *
     * @tparam Rows Number of matrix rows.
     * @tparam Cols Number of matrix columns.
     * @tparam T Numeric component type of the matrix.
     * @tparam Layout Matrix storage layout.
     * @tparam S Numeric type of the scalar.
     *
     * @param scalar Scalar multiplier.
     * @param other Matrix to multiply.
     * @return A new matrix containing the scaled elements.
     *
     * @note Equivalent to multiplying the matrix by the scalar.
     * @note The original matrix is not modified.
     * @note The result preserves the component type and storage layout.
     *
     * @since 0.3.0
     */
    template<std::size_t Rows, std::size_t Cols, Numeric T, MatrixLayout Layout, Numeric S>
    requires(!(std::is_integral_v<T> && std::is_floating_point_v<S>))
    constexpr Matrix<Rows, Cols, T, Layout> operator*(const S scalar, const Matrix<Rows, Cols, T, Layout>& other) noexcept {
        return other * scalar;
    }

    /// @brief 2x2 matrix with float components and column-major storage.
    /// @since 0.3.0
    using Matrix2x2 = Matrix<2, 2>;

    /// @brief 3x3 matrix with float components and column-major storage.
    /// @since 0.3.0
    using Matrix3x3 = Matrix<3, 3>;

    /// @brief 4x4 matrix with float components and column-major storage.
    /// @since 0.3.0
    using Matrix4x4 = Matrix<4, 4>;
}