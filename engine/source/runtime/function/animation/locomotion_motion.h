#pragma once

#include "runtime/core/math/vector3.h"

namespace Piccolo
{
    // Motor publishes these animation inputs after resolving the current frame's collisions.
    /// 封装 LocomotionMotion 类型相关的数据和操作。
    struct LocomotionMotion
    {
        Vector3 horizontal_displacement {Vector3::ZERO}; // Collision-resolved, in world space.
        /// 保存水平运动。
        float horizontal_distance {0.f};
        /// 保存水平运动速度。
        float horizontal_speed {0.f};
        /// 保存速度比例。
        float speed_ratio {0.f};
        /// 标记移动是否启用。
        bool wants_move {false};
        /// 标记腾空状态是否启用。
        bool airborne {false};
        /// 标记落地事件是否启用。
        bool just_landed {false};
    };
}
