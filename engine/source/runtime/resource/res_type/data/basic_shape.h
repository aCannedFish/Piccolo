#pragma once
#include "runtime/core/math/vector3.h"
#include "runtime/core/meta/reflection/reflection.h"

namespace Piccolo
{
    REFLECTION_TYPE(Geometry)
    /// 封装 Geometry 类型相关的数据和操作。
    CLASS(Geometry, Fields)
    {
        REFLECTION_BODY(Geometry);

    public:
        /// 释放 Geometry 实例所需的状态。
        virtual ~Geometry() {}
    };

    REFLECTION_TYPE(Box)
    /// 封装 Box 类型相关的数据和操作。
    CLASS(Box : public Geometry, Fields)
    {
        REFLECTION_BODY(Box);

    public:
        /// 释放 Box 实例所需的状态。
        ~Box() override {}

        /// 保存当前对象使用的半尺寸。
        Vector3 m_half_extents {0.5f, 0.5f, 0.5f};
    };

    REFLECTION_TYPE(Sphere)
    /// 封装 Sphere 类型相关的数据和操作。
    CLASS(Sphere : public Geometry, Fields)
    {
        REFLECTION_BODY(Sphere);

    public:
        /// 释放 Sphere 实例所需的状态。
        ~Sphere() override {}
        /// 保存当前对象使用的m_radius 数据。
        float m_radius {0.5f};
    };

    REFLECTION_TYPE(Capsule)
    /// 封装 Capsule 类型相关的数据和操作。
    CLASS(Capsule : public Geometry, Fields)
    {
        REFLECTION_BODY(Capsule);

    public:
        /// 释放 Capsule 实例所需的状态。
        ~Capsule() override {}
        /// 保存当前对象使用的m_radius 数据。
        float m_radius {0.3f};
        /// 保存当前对象使用的半尺寸。
        float m_half_height {0.7f};
    };
} // namespace Piccolo