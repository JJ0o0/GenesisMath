#include <gtest/gtest.h>

#include <genesis/vectors/vector3.hpp>

#include <array>

using namespace genesis::math;

struct CrossProductCase {
    Vector3 a;
    Vector3 b;
    Vector3 expected;
};

static constexpr std::array<CrossProductCase, 9> cross_product_cases = {
    CrossProductCase{
        { 1.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f }
    },
    CrossProductCase{
        { 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f },
        { 1.0f, 0.0f, 0.0f }
    },
    CrossProductCase{
        { 0.0f, 0.0f, 1.0f },
        { 1.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f }
    },
    CrossProductCase{
        { 2.0f, 3.0f, 4.0f },
        { 5.0f, 6.0f, 7.0f },
        { -3.0f, 6.0f, -3.0f }
    },
    CrossProductCase{
        { 1.0f, 2.0f, 3.0f },
        { 2.0f, 4.0f, 6.0f },
        { 0.0f, 0.0f, 0.0f }
    },
    CrossProductCase{
        { 1.0f, 2.0f, 3.0f },
        { -1.0f, -2.0f, -3.0f },
        { 0.0f, 0.0f, 0.0f }
    },
    CrossProductCase{
        { 0.0f, 0.0f, 0.0f },
        { 2.0f, 3.0f, 4.0f },
        { 0.0f, 0.0f, 0.0f }
    },
    CrossProductCase{
        { 0.5f, 1.0f, 1.5f },
        { 2.0f, 1.0f, 0.5f },
        { -1.0f, 2.75f, -1.5f }
    },
    CrossProductCase{
        { -2.0f, 3.0f, -4.0f },
        { 1.0f, -2.0f, 3.0f },
        { 1.0f, 2.0f, 1.0f }
    }
};

class CrossProductTest : public testing::TestWithParam<CrossProductCase> {};

#pragma region CrossProduct

TEST_P(CrossProductTest, CrossProduct) {
    const auto& param = GetParam();
    const Vector3 cross = param.a.cross(param.b);
    EXPECT_FLOAT_EQ(cross.x, param.expected.x);
    EXPECT_FLOAT_EQ(cross.y, param.expected.y);
    EXPECT_FLOAT_EQ(cross.z, param.expected.z);
}

TEST_P(CrossProductTest, CrossProductAntiCommutativity) {
    const auto& param = GetParam();
    const Vector3 cross_a = param.a.cross(param.b);
    const Vector3 cross_b = -(param.b.cross(param.a));
    EXPECT_FLOAT_EQ(cross_a.x, cross_b.x);
    EXPECT_FLOAT_EQ(cross_a.y, cross_b.y);
    EXPECT_FLOAT_EQ(cross_a.z, cross_b.z);
}

TEST_P(CrossProductTest, CrossProductOrthogonality) {
    const auto& param = GetParam();
    const Vector3 cross = param.a.cross(param.b);
    const float dot_a = cross.dot(param.a);
    const float dot_b = cross.dot(param.b);
    EXPECT_NEAR(dot_a, 0.0f, 1e-6f);
    EXPECT_NEAR(dot_b, 0.0f, 1e-6f);
}

TEST_P(CrossProductTest, CrossProductParallelVectors) {
    const auto& param = GetParam();
    
    const Vector3 parallel = param.a * 2.0f;
    const Vector3 antiparallel = param.a * -2.0f;
    const Vector3 parallel_cross = param.a.cross(parallel);
    const Vector3 antiparallel_cross = param.a.cross(antiparallel);
    EXPECT_EQ(parallel_cross, Vector3{});
    EXPECT_EQ(antiparallel_cross, Vector3{});
}

TEST_P(CrossProductTest, CrossProductSelf) {
    const auto& param = GetParam();
    const Vector3 cross = param.a.cross(param.a);
    EXPECT_EQ(cross, Vector3{});
}

TEST_P(CrossProductTest, CrossProductZeroVector) {
    const auto& param = GetParam();
    const Vector3 cross = param.a.cross(Vector3{});
    const Vector3 cross_inv = Vector3{}.cross(param.a);
    EXPECT_EQ(cross, Vector3{});
    EXPECT_EQ(cross_inv, Vector3{});
}

TEST_P(CrossProductTest, CrossProductMagnitude) {
    const auto& param = GetParam();

    const Vector3 cross = param.a.cross(param.b);
    const float cross_squared_mag = cross.magnitude_squared();

    const float a_squared_mag = param.a.magnitude_squared();
    const float b_squared_mag = param.b.magnitude_squared();
    const float dot = param.a.dot(param.b);

    const float expected_squared_mag = (a_squared_mag * b_squared_mag) - (dot * dot);
    EXPECT_NEAR(cross_squared_mag, expected_squared_mag, 1e-6f);
}

#pragma endregion

INSTANTIATE_TEST_SUITE_P(Vector3Test, CrossProductTest, testing::ValuesIn(cross_product_cases));