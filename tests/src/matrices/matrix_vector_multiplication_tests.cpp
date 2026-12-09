#include <genesis/matrices/matrix_layout.hpp>
#include <genesis/matrices/matrix.hpp>
#include <genesis/vectors/vector4.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector2.hpp>

#include <matrices/matrix_fixtures.hpp>
#include <matrices/matrix_helpers.hpp>

#include <gtest/gtest.h>

#include <type_traits>

using namespace genesis::math;
using namespace genesis::math::tests;

TEST(MatrixVectorMultiplicationTest, Multiplication) {
    const Matrix<2, 3> matrix {
        1, 2, 3,
        4, 5, 6
    };

    const Vector3 vec3 { 1, 2, 3 };

    auto result = matrix * vec3;
    static_assert(std::is_same_v<Vector2, decltype(result)>);

    EXPECT_EQ(result.x, 14.0f);
    EXPECT_EQ(result.y, 32.0f);
}

TEST(MatrixVectorMultiplicationTest, CrossLayoutMultiplication) {
    const Matrix<3, 2, float, MatrixLayout::RowMajor> matrix {
        1, 2, 
        3, 4, 
        5, 6
    };

    const Vector2 vec2 { 2, 3 };

    auto result = matrix * vec2;
    static_assert(std::is_same_v<Vector3, decltype(result)>);

    EXPECT_EQ(result.x, 8.0f);
    EXPECT_EQ(result.y, 18.0f);
    EXPECT_EQ(result.z, 28.0f);
}

TEST(MatrixVectorMultiplicationTest, Translation) {
    const Matrix4x4 matrix {
        1, 0, 0, 5,
        0, 1, 0, 10,
        0, 0, 1, 15,
        0, 0, 0, 1
    };

    const Vector4 vec4 { 1, 2, 3, 1 };

    auto result = matrix * vec4;
    static_assert(std::is_same_v<Vector4, decltype(result)>);

    EXPECT_EQ(result.x, 6.0f);
    EXPECT_EQ(result.y, 12.0f);
    EXPECT_EQ(result.z, 18.0f);
    EXPECT_EQ(result.w, 1.0f);
}