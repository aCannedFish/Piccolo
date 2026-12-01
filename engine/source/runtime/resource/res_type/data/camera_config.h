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
        /// 保存当前对象使用的位置。
        Vector3 m_position;
        /// 保存当前对象使用的m_target 数据。
        Vector3 m_target;
        /// 保存当前对象使用的m_up 数据。
        Vector3 m_up;
    };

    REFLECTION_TYPE(CameraConfig)
    /// 保存相机配置所需的配置与运行数据。
    CLASS(CameraConfig, Fields)
    {
        REFLECTION_BODY(CameraConfig);

    public:
        /// 保存当前对象使用的m_pose 数据。
        CameraPose m_pose;
        /// 保存当前对象使用的m_aspect 数据。
        Vector2    m_aspect;
        /// 保存当前对象使用的m_z_far 数据。
        float      m_z_far;
        /// 保存当前对象使用的m_z_near 数据。
        float      m_z_near;
    };
} // namespace Piccolo