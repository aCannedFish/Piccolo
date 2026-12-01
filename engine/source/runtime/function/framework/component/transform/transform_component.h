#pragma once

#include "runtime/core/math/matrix4.h"
#include "runtime/core/math/transform.h"

#include "runtime/function/framework/component/component.h"
#include "runtime/function/framework/object/object.h"

namespace Piccolo
{
    REFLECTION_TYPE(TransformComponent)
    /// 封装 TransformComponent 类型相关的数据和操作。
    CLASS(TransformComponent : public Component, WhiteListFields)
    {
        REFLECTION_BODY(TransformComponent)

    public:
        /// 构造 TransformComponent 实例所需的状态。
        TransformComponent() = default;

        /// 资源反序列化后连接父对象，并创建组件运行时依赖。
        void postLoadResource(std::weak_ptr<GObject> parent_object) override;

        /// 返回位置。
        Vector3    getPosition() const { return m_transform_buffer[m_current_index].m_position; }
        /// 返回scale 数据。
        Vector3    getScale() const { return m_transform_buffer[m_current_index].m_scale; }
        /// 返回旋转。
        Quaternion getRotation() const { return m_transform_buffer[m_current_index].m_rotation; }

        /// 设置位置。
        void setPosition(const Vector3& new_translation);

        /// 设置scale 数据。
        void setScale(const Vector3& new_scale);

        /// 设置旋转。
        void setRotation(const Quaternion& new_rotation);

        /// 返回变换。
        const Transform& getTransformConst() const { return m_transform_buffer[m_current_index]; }
        /// 返回变换。
        Transform&       getTransform() { return m_transform_buffer[m_next_index]; }

        /// 根据当前平移、旋转和缩放生成变换矩阵。
        Matrix4x4 getMatrix() const { return m_transform_buffer[m_current_index].getMatrix(); }

        /// 更新当前对象。
        void tick(float delta_time) override;

        /// 尝试处理组件。
        void tryUpdateRigidBodyComponent();

    protected:
        META(Enable)
        /// 保存变换。
        Transform m_transform;

        /// 双缓冲保存逻辑写入和当前帧读取的世界变换。
        Transform m_transform_buffer[2];
        /// 保存索引。
        size_t    m_current_index {0};
        /// 保存索引。
        size_t    m_next_index {1};
    };
} // namespace Piccolo
