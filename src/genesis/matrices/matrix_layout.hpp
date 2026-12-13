#pragma once

/**
 * @file matrix_layout.hpp
 * @brief Defines the supported matrix storage layouts.
 *
 * @since 0.3.0
 */

namespace genesis::math {
    /**
     * @brief Specifies the memory layout of matrix elements.
     *
     * The storage layout determines how matrix elements are arranged
     * in contiguous memory without changing their mathematical meaning.
     *
     * @since 0.3.0
     */
    enum class MatrixLayout {
        RowMajor,     ///< Stores elements row by row. @since 0.3.0
        ColumnMajor   ///< Stores elements column by column. @since 0.3.0
    };
}