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
        /// 保存ID。
        ParticleEmitterID m_id;
        /// 保存位置。
        Vector4           m_position;
        /// 保存旋转。
        Matrix4x4         m_rotation;
    };

    /// 保存粒子所需的配置与运行数据。
    struct ParticleEmitterDesc
    {
        /// 保存位置。
        Vector4   m_position;
        /// 保存旋转。
        Matrix4x4 m_rotation;
        /// 保存速度。
        Vector4   m_velocity;
        /// 保存加速度。
        Vector4   m_acceleration;
        /// 保存尺寸。
        Vector3   m_size;
        /// 保存类型。
        int       m_emitter_type;
        /// 保存生命周期。
        Vector2   m_life;
        /// 保存对齐填充。
        Vector2   m_padding;
        /// 保存颜色。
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
