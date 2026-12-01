#pragma once

#include "runtime/core/math/vector3.h"

namespace Piccolo
{
    // Motor publishes these animation inputs after resolving the current frame's collisions.
    /// 封装 LocomotionMotion 类型相关的数据和操作。
    struct LocomotionMotion
    {
        Vector3 horizontal_displacement {Vector3::ZERO}; // Collision-resolved, in world space.
        /// 保存当前对象使用的horizontal_distance 数据。
        float horizontal_distance {0.f};
        /// 保存当前对象使用的horizontal_speed 数据。
        float horizontal_speed {0.f};
        /// 保存当前对象使用的speed_ratio 数据。
        float speed_ratio {0.f};
        /// 记录wants_move 数据是否成立或启用。
        bool wants_move {false};
        /// 记录airborne 数据是否成立或启用。
        bool airborne {false};
        /// 记录just_landed 数据是否成立或启用。
        bool just_landed {false};
    };
}
