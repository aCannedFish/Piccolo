#pragma once
#include "runtime/core/math/vector3.h"
#include "runtime/core/meta/reflection/reflection.h"

namespace Piccolo
{
    REFLECTION_TYPE(GlobalParticleRes)

    /// 保存全局粒子所需的配置与运行数据。
    CLASS(GlobalParticleRes, Fields)
    {
        REFLECTION_BODY(GlobalParticleRes)

    public:
        /// 构造 GlobalParticleRes 实例所需的状态。
        GlobalParticleRes() {}

        META(Enable)
        /// 保存当前对象使用的m_emit_gap 数据。
        int         m_emit_gap;
        /// 保存当前对象使用的m_emit_count 数据。
        int         m_emit_count;
        /// 保存当前对象使用的m_time_step 数据。
        float       m_time_step;
        /// 保存当前对象使用的m_max_life 数据。
        float       m_max_life;
        /// 保存当前对象使用的m_gravity 数据。
        Vector3     m_gravity;
        /// 保存当前对象使用的粒子纹理。
        std::string m_particle_billboard_texture_path;
        /// 保存当前对象使用的纹理。
        std::string m_piccolo_logo_texture_path;
    };
} // namespace Piccolo