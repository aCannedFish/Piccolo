#pragma once

#include "runtime/core/math/transform.h"

#include "runtime/function/framework/component/camera/camera_component.h"
#include "runtime/function/framework/object/object.h"

#include <vector>

namespace Piccolo
{
    /// 封装 Character 类型相关的数据和操作。
    class Character
    {
        /// 保存当前对象使用的相机。
        inline static const float s_camera_blend_time {0.3f};

    public:
        /// 构造 Character 实例所需的状态。
        Character(std::shared_ptr<GObject> character_object);

        /// 返回对象。
        GObjectID getObjectID() const;
        /// 设置对象。
        void      setObject(std::shared_ptr<GObject> gobject);
        /// 返回对象。
        std::weak_ptr<GObject> getObject() const { return m_character_object; }

        /// 设置位置。
        void setPosition(const Vector3& position) { m_position = position; }
        /// 设置旋转。
        void setRotation(const Quaternion& rotation) { m_rotation = rotation; }

        /// 返回位置。
        const Vector3&    getPosition() const { return m_position; }
        /// 返回旋转。
        const Quaternion& getRotation() const { return m_rotation; }

        /// 更新当前对象。
        void tick(float delta_time);

    private:
        /// 执行 toggleFreeCamera 对应的处理流程。
        void toggleFreeCamera();

        /// 保存当前对象使用的位置。
        Vector3    m_position;
        /// 保存当前对象使用的旋转。
        Quaternion m_rotation;

        /// 引用当前流程使用的对象。
        std::shared_ptr<GObject> m_character_object;

        // hack for setting rotation frame buffer
        /// 保存当前对象使用的旋转缓冲区。
        Quaternion m_rotation_buffer;
        /// 记录旋转是否成立或启用。
        bool       m_rotation_dirty {false};

        /// 保存当前对象使用的相机。
        CameraMode m_original_camera_mode;
        /// 记录相机是否成立或启用。
        bool       m_is_free_camera{false};
    };
} // namespace Piccolo