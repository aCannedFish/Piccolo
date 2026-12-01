#pragma once

#include "runtime/function/particle/emitter_id_allocator.h"

#include "runtime/resource/res_type/components/emitter.h"

#include "runtime/core/math/matrix4.h"
#include "runtime/core/math/vector2.h"
#include "runtime/core/math/vector3.h"
#include "runtime/core/math/vector4.h"

namespace Piccolo
{
    /// 保存粒子变换所需的配置与运行数据。
    struct ParticleEmitterTransformDesc
    {
        /// 保存当前对象使用的m_id 数据。
        ParticleEmitterID m_id;
        /// 保存当前对象使用的位置。
        Vector4           m_position;
        /// 保存当前对象使用的旋转。
        Matrix4x4         m_rotation;
    };

    /// 保存粒子所需的配置与运行数据。
    struct ParticleEmitterDesc
    {
        /// 保存当前对象使用的位置。
        Vector4   m_position;
        /// 保存当前对象使用的旋转。
        Matrix4x4 m_rotation;
        /// 保存当前对象使用的m_velocity 数据。
        Vector4   m_velocity;
        /// 保存当前对象使用的m_acceleration 数据。
        Vector4   m_acceleration;
        /// 保存当前对象使用的m_size 数据。
        Vector3   m_size;
        /// 保存当前对象使用的类型。
        int       m_emitter_type;
        /// 保存当前对象使用的m_life 数据。
        Vector2   m_life;
        /// 保存当前对象使用的m_padding 数据。
        Vector2   m_padding;
        /// 保存当前对象使用的m_color 数据。
        Vector4   m_color;

        /// 构造 ParticleEmitterDesc 实例所需的状态。
        ParticleEmitterDesc() = default;

        /// 构造 ParticleEmitterDesc 实例所需的状态。
        ParticleEmitterDesc(const ParticleComponentRes& component_res, ParticleEmitterTransformDesc& transform_desc) :
            m_position(transform_desc.m_position), m_rotation(transform_desc.m_rotation),
            m_velocity(component_res.m_velocity), m_acceleration(component_res.m_acceleration),
            m_size(component_res.m_size), m_emitter_type(component_res.m_emitter_type), m_life(component_res.m_life),
            m_color(component_res.m_color)
        {}
    };
} // namespace Piccolo
