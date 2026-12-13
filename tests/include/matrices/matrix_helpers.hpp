#pragma once

#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>

#include <gtest/gtest.h>

#include <concepts>
#include <cstddef>
#include <utility>

namespace genesis::math::tests {
    template<typename M>
    using OppositeLayoutMatrix = Matrix<
        M::rows(), M::cols(), 
        typename M::value_type, 
        M::layout() == MatrixLayout::ColumnMajor 
            ? MatrixLayout::RowMajor 
            : MatrixLayout::ColumnMajor
    >;

    template<typename M, std::size_t... Indices>
    constexpr M make_sequential_matrix(std::index_sequence<Indices...>) {
        using Component = typename M::value_type;
        return M { static_cast<Component>(Indices + 1)... };
    }

    template<typename M>
    void fill_sequential(M& matrix) {
        using Component = typename M::value_type;

        for (std::size_t row = 0; row < M::rows(); row++) {
            for (std::size_t col = 0; col < M::cols(); col++) {
                matrix(row, col) = static_cast<Component>(row * M::cols() + col + 1);
            }
        }
    }

    template<typename M>
    void fill_sequential_checked(M& matrix) {
        using Component = typename M::value_type;

        for (std::size_t row = 0; row < M::rows(); row++) {
            for (std::size_t col = 0; col < M::cols(); col++) {
                matrix.at(row, col) = static_cast<Component>(row * M::cols() + col + 1);
            }
        }
    }

    template<typename M>
    void fill_sequential_data(M& matrix) {
        using Component = typename M::value_type;

        Component* data = matrix.data();
        for (std::size_t i = 0; i < M::size(); i++) {
            data[i] = static_cast<Component>(i + 1);
        }
    }

    template<std::size_t R, std::size_t C, std::floating_point T, MatrixLayout L1, MatrixLayout L2>
    void expect_matrix_near(
        const Matrix<R, C, T, L1>& actual,
        const Matrix<R, C, T, L2>& expected,
        T tolerance = static_cast<T>(1e-6L)
    ) {
        for (std::size_t row = 0; row < R; ++row) {
            for (std::size_t col = 0; col < C; ++col) {
                EXPECT_NEAR(actual(row, col), expected(row, col), tolerance) << "Matrix element (" << row << ", " << col << ")";
            }
        }
    }
}