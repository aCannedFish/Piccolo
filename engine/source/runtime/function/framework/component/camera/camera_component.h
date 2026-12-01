#pragma once

#include "runtime/core/math/vector3.h"

#include "runtime/resource/res_type/components/camera.h"

#include "runtime/function/framework/component/component.h"

namespace Piccolo
{
    /// 封装 RenderCamera 类型相关的数据和操作。
    class RenderCamera;

    /// 列出相机可使用的离散取值。
    enum class CameraMode : unsigned char
    {
        third_person,
        first_person,
        free,
        invalid
    };

    REFLECTION_TYPE(CameraComponent)
    /// 封装 CameraComponent 类型相关的数据和操作。
    CLASS(CameraComponent : public Component, WhiteListFields)
    {
        REFLECTION_BODY(CameraComponent)

    public:
        /// 构造 CameraComponent 实例所需的状态。
        CameraComponent() = default;

        /// 执行 postLoadResource 对应的处理流程。
        void postLoadResource(std::weak_ptr<GObject> parent_object) override;

        /// 更新当前对象。
        void tick(float delta_time) override;

        /// 返回相机。
        CameraMode getCameraMode() const { return m_camera_mode; }
        /// 设置相机。
        void setCameraMode(CameraMode mode) { m_camera_mode = mode; }
        /// 返回位置。
        Vector3 getPosition() const { return m_position; }
        /// 返回forward 数据。
        Vector3 getForward() const { return m_forward; }

    private:
        /// 更新相机。
        void tickFirstPersonCamera(float delta_time);
        /// 更新相机。
        void tickThirdPersonCamera(float delta_time);
        /// 更新相机。
        void tickFreeCamera(float delta_time);

        META(Enable)
        /// 保存当前对象使用的相机。
        CameraComponentRes m_camera_res;

        /// 保存当前对象使用的相机。
        CameraMode m_camera_mode {CameraMode::invalid};

        /// 保存当前对象使用的位置。
        Vector3 m_position;

        /// 保存当前对象使用的m_forward 数据。
        Vector3 m_forward {Vector3::NEGATIVE_UNIT_Y};
        /// 保存当前对象使用的m_up 数据。
        Vector3 m_up {Vector3::UNIT_Z};
        /// 保存当前对象使用的m_left 数据。
        Vector3 m_left {Vector3::UNIT_X};
    };
} // namespace Piccolo
