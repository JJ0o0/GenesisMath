#pragma once

#include <genesis/vectors/vector2.hpp>
#include <genesis/vectors/vector3.hpp>
#include <genesis/vectors/vector4.hpp>

#include <gtest/gtest.h>

namespace genesis::math::tests {
    using VectorTypes = testing::Types<Vector2, Vector3, Vector4>;

    template<typename T>
    class VectorTest : public testing::Test {};
}