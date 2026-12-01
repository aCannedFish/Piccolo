#pragma once

#include "runtime/function/particle/particle_desc.h"

#include "runtime/resource/res_type/components/emitter.h"
#include "runtime/resource/res_type/global/global_particle.h"

#include "runtime/core/math/matrix4.h"
#include "runtime/core/math/vector4.h"

#include <memory>

namespace Piccolo
{
    /// 实现粒子渲染 Pass所需的资源绑定、管线配置与绘制命令。
    class ParticlePass;
    /// 管理粒子的生命周期、缓存与访问入口。
    class ParticleManager
    {
    public:
        /// 构造 ParticleManager 实例所需的状态。
        ParticleManager() = default;

        /// 释放 ParticleManager 实例所需的状态。
        ~ParticleManager() {};

        /// 初始化当前对象。
        void initialize();
        /// 清理当前对象。
        void clear();

        /// 设置粒子渲染 Pass。
        void setParticlePass(ParticlePass* particle_pass);

        /// 返回全局粒子。
        const GlobalParticleRes& getGlobalParticleRes();

        /// 创建粒子。
        void createParticleEmitter(const ParticleComponentRes&   particle_res,
                                   ParticleEmitterTransformDesc& transform_desc);

    private:
        /// 保存当前对象使用的全局粒子。
        GlobalParticleRes m_global_particle_res;
    };
} // namespace Piccolo