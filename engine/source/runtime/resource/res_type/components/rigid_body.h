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
        /// 保存当前对象使用的全局变换。
        Transform          m_global_transform;
        /// 保存当前对象使用的m_bounding_box 数据。
        AxisAlignedBox     m_bounding_box;
        /// 保存当前对象使用的类型。
        RigidBodyShapeType m_type {RigidBodyShapeType::invalid};

        META(Enable)
        /// 保存当前对象使用的变换。
        Transform m_local_transform;
        META(Enable)
        /// 保存当前对象使用的m_geometry 数据。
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
        /// 保存当前流程维护的m_shapes 数据集合。
        std::vector<RigidBodyShape> m_shapes;
        /// 保存当前对象使用的m_inverse_mass 数据。
        float                       m_inverse_mass;
        /// 保存当前对象使用的类型。
        int                         m_actor_type;
    };
} // namespace Piccolo