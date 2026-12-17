#include <genesis/transformations/transformations.hpp>
#include <genesis/vectors/vector3.hpp>

#include <vectors/vector_helpers.hpp>

#include <gtest/gtest.h>

#include <limits>

using namespace genesis::math;
using namespace genesis::math::tests;

TEST(DecomposeTrsTest, Identity) {
    const auto matrix = Matrix4x4::identity();

    const auto result = decompose_trs(matrix);
    ASSERT_TRUE(result.has_value());
    expect_vector3(result->position, Vector3{ 0, 0,  0});
    expect_vector3(result->scale, Vector3{ 1, 1, 1 });

    const auto rebuilt = trs(result->position, result->orientation, result->scale);
    for (std::size_t row = 0; row < matrix.rows(); row++) {
        for (std::size_t col = 0; col < matrix.cols(); col++) {
            EXPECT_NEAR(rebuilt(row, col), matrix(row, col), 1e-5f);
        }
    }
}

TEST(DecomposeTrsTest, Translation) {
    const auto matrix = translation(Vector3{ 2, -3, 5 });

    const auto result = decompose_trs(matrix);
    ASSERT_TRUE(result.has_value());
    expect_vector3(result->position, Vector3{ 2, -3, 5 });
    expect_vector3(result->scale, Vector3{ 1, 1, 1 });

    const auto rebuilt = trs(result->position, result->orientation, result->scale);
    for (std::size_t row = 0; row < matrix.rows(); row++) {
        for (std::size_t col = 0; col < matrix.cols(); col++) {
            EXPECT_NEAR(rebuilt(row, col), matrix(row, col), 1e-5f);
        }
    }      
}

TEST(DecomposeTrsTest, Scaling) {
    const auto matrix = scaling(Vector3{ 2, 3, 4 });

    const auto result = decompose_trs(matrix);
    ASSERT_TRUE(result.has_value());
    expect_vector3(result->position, Vector3{ 0, 0, 0 });
    expect_vector3(result->scale, Vector3{ 2, 3, 4 });

    const auto rebuilt = trs(result->position, result->orientation, result->scale);
    for (std::size_t row = 0; row < matrix.rows(); row++) {
        for (std::size_t col = 0; col < matrix.cols(); col++) {
            EXPECT_NEAR(rebuilt(row, col), matrix(row, col), 1e-5f);
        }
    }
}

TEST(DecomposeTrsTest, Reflection) {
    const auto matrix = scaling(Vector3{ -2, 3, 4 });

    const auto result = decompose_trs(matrix);
    ASSERT_TRUE(result.has_value());
    expect_vector3(result->position, Vector3{ 0, 0, 0 });
    expect_vector3(result->scale, Vector3{ -2, 3, 4 });

    const auto rebuilt = trs(result->position, result->orientation, result->scale);
    for (std::size_t row = 0; row < matrix.rows(); row++) {
        for (std::size_t col = 0; col < matrix.cols(); col++) {
            EXPECT_NEAR(rebuilt(row, col), matrix(row, col), 1e-5f);
        }
    }
}

TEST(DecomposeTrsTest, RowMajor) {
    const auto matrix = trs<MatrixLayout::RowMajor>(Vector3{ 2, -3, 5 }, Quaternion<float>::identity(), Vector3{ 2, 3, 4 });

    const auto result = decompose_trs(matrix);
    ASSERT_TRUE(result.has_value());
    expect_vector3(result->position, Vector3{ 2, -3, 5 });
    expect_vector3(result->scale, Vector3{ 2, 3, 4 });

    const auto rebuilt = trs(result->position, result->orientation, result->scale);
    for (std::size_t row = 0; row < matrix.rows(); row++) {
        for (std::size_t col = 0; col < matrix.cols(); col++) {
            EXPECT_NEAR(rebuilt(row, col), matrix(row, col), 1e-5f);
        }
    }
}

TEST(DecomposeTrsTest, CombinedTransformation) {
    const Quaternion<float> orientation{0, 0, 1, 0};
    const auto matrix = trs(Vector3{ 2, -3, 5 }, orientation, Vector3{ 2, 3, 4 });

    const auto result = decompose_trs(matrix);
    ASSERT_TRUE(result.has_value());
    expect_vector3(result->position, Vector3{2,-3,5});
    expect_vector3(result->scale, Vector3{2,3,4});

    const auto rebuilt = trs(result->position, result->orientation, result->scale);
    for (std::size_t row = 0; row < matrix.rows(); row++) {
        for (std::size_t col = 0; col < matrix.cols(); col++) {
            EXPECT_NEAR(rebuilt(row, col), matrix(row, col), 1e-5f);
        }
    }
}

TEST(DecomposeTrsTest, NonAffine) {
    auto matrix = Matrix4x4::identity();
    matrix(3, 0) = 1;
    EXPECT_FALSE(decompose_trs(matrix).has_value());
}

TEST(DecomposeTrsTest, Shear) {
    auto matrix = Matrix4x4::identity();
    matrix(0, 1) = 0.5f;
    EXPECT_FALSE(decompose_trs(matrix).has_value());
}

TEST(DecomposeTrsTest, NonFinite) {
    auto matrix = Matrix4x4::identity();
    matrix(0, 3) = std::numeric_limits<float>::quiet_NaN();
    EXPECT_FALSE(decompose_trs(matrix).has_value());
}

TEST(DecomposeTrsTest, ZeroScale) {
    auto matrix = Matrix4x4::identity();
    matrix(1, 1) = 0;
    EXPECT_FALSE(decompose_trs(matrix).has_value());
}
