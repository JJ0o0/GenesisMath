#pragma once

namespace genesis::math {
    enum class Handedness {
        RightHanded,
        LeftHanded
    };

    enum class ClipDepthRange {
        NegativeOneToOne,
        ZeroToOne
    };
}