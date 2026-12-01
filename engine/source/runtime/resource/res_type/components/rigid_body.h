#pragma once

#include "runtime/resource/res_type/data/basic_shape.h"

#include "runtime/core/math/axis_aligned.h"
#include "runtime/core/math/transform.h"
#include "runtime/core/meta/reflection/reflection.h"

namespace Piccolo
{
    /// 列出类型可使用的离散取值。
    enum class RigidBodyShapeType : unsigned char
    {
        box,
        sphere,
        capsule,
        invalid
    };

    REFLECTION_TYPE(RigidBodyShape)
    /// 封装 RigidBodyShape 类型相关的数据和操作。
    CLASS(RigidBodyShape, WhiteListFields)
    {
        REFLECTION_BODY(RigidBodyShape);

    public:
        /// 保存全局变换。
        Transform          m_global_transform;
        /// 保存包围盒包围盒。
        AxisAlignedBox     m_bounding_box;
        /// 保存类型。
        RigidBodyShapeType m_type {RigidBodyShapeType::invalid};

        META(Enable)
        /// 保存变换。
        Transform m_local_transform;
        META(Enable)
        /// 保存几何形状。
        Reflection::ReflectionPtr<Geometry> m_geometry;

        /// 构造 RigidBodyShape 实例所需的状态。
        RigidBodyShape() = default;
        /// 构造 RigidBodyShape 实例所需的状态。
        RigidBodyShape(const RigidBodyShape& res);

        /// 释放 RigidBodyShape 实例所需的状态。
        ~RigidBodyShape();
    };

    REFLECTION_TYPE(RigidBodyComponentRes)
    /// 保存组件所需的配置与运行数据。
    CLASS(RigidBodyComponentRes, Fields)
    {
        REFLECTION_BODY(RigidBodyComponentRes);

    public:
        /// 保存碰撞形状集合。
        std::vector<RigidBodyShape> m_shapes;
        /// 保存逆变换。
        float                       m_inverse_mass;
        /// 保存类型。
        int                         m_actor_type;
    };
} // namespace Piccolo