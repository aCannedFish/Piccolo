#pragma once

#include "runtime/function/framework/component/component.h"
#include "runtime/function/particle/particle_desc.h"

#include "runtime/resource/res_type/components/emitter.h"

#include "runtime/core/math/matrix4.h"
#include "runtime/core/math/transform.h"

namespace Piccolo
{
    REFLECTION_TYPE(ParticleComponent)
    /// 封装 ParticleComponent 类型相关的数据和操作。
    CLASS(ParticleComponent : public Component, WhiteListFields)
    {
        REFLECTION_BODY(ParticleComponent)

    public:
        /// 构造 ParticleComponent 实例所需的状态。
        ParticleComponent() {}

        /// 执行 postLoadResource 对应的处理流程。
        void postLoadResource(std::weak_ptr<GObject> parent_object) override;

        /// 更新当前对象。
        void tick(float delta_time) override;

    private:
        /// 执行 computeGlobalTransform 对应的处理流程。
        void computeGlobalTransform();

        META(Enable)
        /// 保存当前对象使用的粒子。
        ParticleComponentRes m_particle_res;

        /// 保存当前对象使用的变换。
        Matrix4x4 m_local_transform;

        /// 保存当前对象使用的变换。
        ParticleEmitterTransformDesc m_transform_desc;
    };
} // namespace Piccolo