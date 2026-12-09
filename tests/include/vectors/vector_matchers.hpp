#pragma once

#include <gmock/gmock.h>
#include <cmath>

namespace genesis::math::tests {
    MATCHER_P2(VectorNear, expected, epsilon, "") {
        bool result = (std::abs(arg.x - expected.x) <= epsilon) && (std::abs(arg.y - expected.y) <= epsilon);
        if constexpr (requires {arg.z; expected.z;}) {
            result = result && (std::abs(arg.z - expected.z) <= epsilon);
        }

        if constexpr (requires {arg.w; expected.w;}) {
            result = result && (std::abs(arg.w - expected.w) <= epsilon);
        }

        return result;
    }
}