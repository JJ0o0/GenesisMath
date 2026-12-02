#pragma once

#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/concepts/numeric.hpp>

#include <stdexcept>
#include <cstddef>
#include <cassert>
#include <limits>
#include <array>

namespace genesis::math {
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
            using value_type = T;

            constexpr T& operator()(std::size_t row, std::size_t col) noexcept {
                assert(row < Rows && col < Cols);
                return m_data[index(row, col)];
            }

            constexpr const T& operator()(std::size_t row, std::size_t col) const noexcept {
                assert(row < Rows && col < Cols);
                return m_data[index(row, col)];
            }

            constexpr T* data() noexcept {
                return m_data.data();
            }

            constexpr const T* data() const noexcept {
                return m_data.data();
            }

            constexpr T& at(std::size_t row, std::size_t col) {
                if (row >= Rows || col >= Cols) {
                    throw std::out_of_range("Matrix index out of range");
                }

                return m_data[index(row, col)];
            }

            constexpr const T& at(std::size_t row, std::size_t col) const {
                if (row >= Rows || col >= Cols) {
                    throw std::out_of_range("Matrix index out of range");
                }

                return m_data[index(row, col)];
            }

            static constexpr std::size_t rows() noexcept {
                return Rows;
            }

            static constexpr std::size_t cols() noexcept {
                return Cols;
            }

            static constexpr std::size_t size() noexcept {
                return Rows * Cols;
            }

            static constexpr MatrixLayout layout() noexcept {
                return Layout;
            }

            static constexpr bool is_square() noexcept {
                return Rows == Cols;
            }
        private:
            std::array<T, Rows * Cols> m_data {};

            static constexpr std::size_t index(std::size_t row, std::size_t col) noexcept {
                if constexpr (Layout == MatrixLayout::RowMajor) {
                    return (row * Cols) + col;
                } else {
                    return (col * Rows) + row;
                }
            }
    };

    using Matrix2x2 = Matrix<2, 2>;
    using Matrix3x3 = Matrix<3, 3>;
    using Matrix4x4 = Matrix<4, 4>;
}