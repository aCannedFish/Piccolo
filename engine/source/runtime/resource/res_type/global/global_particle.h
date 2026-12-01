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
        /// 保存发射。
        int         m_emit_gap;
        /// 保存发射数量。
        int         m_emit_count;
        /// 保存时间步长。
        float       m_time_step;
        /// 保存最大值生命周期。
        float       m_max_life;
        /// 保存重力。
        Vector3     m_gravity;
        /// 保存粒子纹理。
        std::string m_particle_billboard_texture_path;
        /// 保存纹理。
        std::string m_piccolo_logo_texture_path;
    };
} // namespace Piccolo