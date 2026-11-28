#pragma once

#include "runtime/core/math/vector3.h"

namespace Piccolo
{
    // Motor publishes these animation inputs after resolving the current frame's collisions.
    struct LocomotionMotion
    {
        Vector3 horizontal_displacement {Vector3::ZERO}; // Collision-resolved, in world space.
        float horizontal_distance {0.f};
        float horizontal_speed {0.f};
        float speed_ratio {0.f};
        bool wants_move {false};
        bool airborne {false};
        bool just_landed {false};
    };
}
