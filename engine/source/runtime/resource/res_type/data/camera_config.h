#pragma once
#include "runtime/core/meta/reflection/reflection.h"

#include "runtime/core/math/vector2.h"
#include "runtime/core/math/vector3.h"

namespace Piccolo
{
    REFLECTION_TYPE(CameraPose)
    /// 封装 CameraPose 类型相关的数据和操作。
    CLASS(CameraPose, Fields)
    {
        REFLECTION_BODY(CameraPose);

    public:
        /// 保存位置。
        Vector3 m_position;
        /// 保存观察目标。
        Vector3 m_target;
        /// 保存上方向。
        Vector3 m_up;
    };

    REFLECTION_TYPE(CameraConfig)
    /// 保存相机配置所需的配置与运行数据。
    CLASS(CameraConfig, Fields)
    {
        REFLECTION_BODY(CameraConfig);

    public:
        /// 保存姿态。
        CameraPose m_pose;
        /// 保存宽高比。
        Vector2    m_aspect;
        /// 保存远裁剪面。
        float      m_z_far;
        /// 保存近裁剪面。
        float      m_z_near;
    };
} // namespace Piccolo