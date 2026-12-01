#pragma once

#include "runtime/resource/res_type/components/rigid_body.h"

#include "runtime/function/framework/component/component.h"

namespace Piccolo
{
    REFLECTION_TYPE(RigidBodyComponent)
    /// 封装 RigidBodyComponent 类型相关的数据和操作。
    CLASS(RigidBodyComponent : public Component, WhiteListFields)
    {
        REFLECTION_BODY(RigidBodyComponent)
    public:
        /// 构造 RigidBodyComponent 实例所需的状态。
        RigidBodyComponent() = default;
        /// 释放 RigidBodyComponent 实例所需的状态。
        ~RigidBodyComponent() override;

        /// 执行 postLoadResource 对应的处理流程。
        void postLoadResource(std::weak_ptr<GObject> parent_object) override;

        /// 更新当前对象。
        void tick(float delta_time) override {}
        /// 更新全局变换。
        void updateGlobalTransform(const Transform& transform, bool is_scale_dirty);
        /// 返回shape_bounding_boxes 数据。
        void getShapeBoundingBoxes(std::vector<AxisAlignedBox> & out_boudning_boxes) const;

    protected:
        /// 创建rigid_body 数据。
        void createRigidBody(const Transform& global_transform);
        /// 移除rigid_body 数据。
        void removeRigidBody();

        META(Enable)
        /// 保存当前对象使用的m_rigidbody_res 数据。
        RigidBodyComponentRes m_rigidbody_res;

        /// 保存当前对象使用的m_rigidbody_id 数据。
        uint32_t m_rigidbody_id {0xffffffff};
    };
} // namespace Piccolo
