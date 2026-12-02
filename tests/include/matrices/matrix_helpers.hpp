#pragma once

#include <cstddef>

namespace genesis::math::tests {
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
}