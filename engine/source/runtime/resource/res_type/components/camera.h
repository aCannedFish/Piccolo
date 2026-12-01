#pragma once
#include "runtime/core/math/quaternion.h"
#include "runtime/core/meta/reflection/reflection.h"

namespace Piccolo
{
    REFLECTION_TYPE(CameraParameter)
    /// 封装 CameraParameter 类型相关的数据和操作。
    CLASS(CameraParameter, Fields)
    {
        REFLECTION_BODY(CameraParameter);

    public:
        /// 保存当前对象使用的m_fov 数据。
        float m_fov {50.f};

        /// 释放 CameraParameter 实例所需的状态。
        virtual ~CameraParameter() {}
    };

    REFLECTION_TYPE(FirstPersonCameraParameter)
    /// 封装 FirstPersonCameraParameter 类型相关的数据和操作。
    CLASS(FirstPersonCameraParameter : public CameraParameter, Fields)
    {
        REFLECTION_BODY(FirstPersonCameraParameter);

    public:
        /// 保存当前对象使用的m_vertical_offset 数据。
        float m_vertical_offset {0.6f};
    };

    REFLECTION_TYPE(ThirdPersonCameraParameter)
    /// 封装 ThirdPersonCameraParameter 类型相关的数据和操作。
    CLASS(ThirdPersonCameraParameter : public CameraParameter, WhiteListFields)
    {
        REFLECTION_BODY(ThirdPersonCameraParameter);

    public:
        META(Enable)
        /// 保存当前对象使用的m_horizontal_offset 数据。
        float m_horizontal_offset {3.f};
        META(Enable)
        /// 保存当前对象使用的m_vertical_offset 数据。
        float      m_vertical_offset {2.5f};
        /// 保存当前对象使用的m_cursor_pitch 数据。
        Quaternion m_cursor_pitch;
        /// 保存当前对象使用的m_cursor_yaw 数据。
        Quaternion m_cursor_yaw;
    };

    REFLECTION_TYPE(FreeCameraParameter)
    /// 封装 FreeCameraParameter 类型相关的数据和操作。
    CLASS(FreeCameraParameter : public CameraParameter, Fields)
    {
        REFLECTION_BODY(FreeCameraParameter);

    public:
        /// 保存当前对象使用的m_speed 数据。
        float m_speed {1.f};
    };

    REFLECTION_TYPE(CameraComponentRes)
    /// 保存相机组件所需的配置与运行数据。
    CLASS(CameraComponentRes, Fields)
    {
        REFLECTION_BODY(CameraComponentRes);

    public:
        /// 保存当前对象使用的m_parameter 数据。
        Reflection::ReflectionPtr<CameraParameter> m_parameter;

        /// 构造 CameraComponentRes 实例所需的状态。
        CameraComponentRes() = default;
        /// 构造 CameraComponentRes 实例所需的状态。
        CameraComponentRes(const CameraComponentRes& res);

        /// 释放 CameraComponentRes 实例所需的状态。
        ~CameraComponentRes();
    };
} // namespace Piccolo