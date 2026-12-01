#pragma once

#include "runtime/core/math/vector2.h"
#include "runtime/function/render/render_pass_base.h"
#include "runtime/resource/res_type/data/vignette_settings.h"

#include <memory>
#include <vector>

namespace Piccolo
{
    /// 封装 RHI 类型相关的数据和操作。
    class RHI;
    /// 封装 RenderResourceBase 类型相关的数据和操作。
    class RenderResourceBase;
    /// 封装 WindowUI 类型相关的数据和操作。
    class WindowUI;

    /// 保存渲染管线所需的配置与运行数据。
    struct RenderPipelineInitInfo
    {
        /// 记录enable_fxaa 数据是否成立或启用。
        bool                                enable_fxaa {false};
        /// 保存当前对象使用的vignette 数据。
        VignetteSettings vignette;
        /// 引用当前流程使用的渲染资源。
        std::shared_ptr<RenderResourceBase> render_resource;
    };

    /// 封装 RenderPipelineBase 类型相关的数据和操作。
    class RenderPipelineBase
    {
        friend class RenderSystem;

    public:
        /// 释放 RenderPipelineBase 实例所需的状态。
        virtual ~RenderPipelineBase() {}

        /// 清理当前对象。
        virtual void clear() {};

        /// 初始化当前对象。
        virtual void initialize(RenderPipelineInitInfo init_info) = 0;

        /// 准备渲染 Pass。
        virtual void preparePassData(std::shared_ptr<RenderResourceBase> render_resource);
        /// 执行 forwardRender 对应的处理流程。
        virtual void forwardRender(std::shared_ptr<RHI> rhi, std::shared_ptr<RenderResourceBase> render_resource);
        /// 执行 deferredRender 对应的处理流程。
        virtual void deferredRender(std::shared_ptr<RHI> rhi, std::shared_ptr<RenderResourceBase> render_resource);

        /// 初始化uirender_backend 数据。
        void             initializeUIRenderBackend(WindowUI* window_ui);
        /// 返回网格。
        virtual uint32_t getGuidOfPickedMesh(const Vector2& picked_uv) = 0;

    protected:
        /// 引用当前流程使用的m_rhi 数据。
        std::shared_ptr<RHI> m_rhi;

        /// 引用当前流程使用的光源渲染 Pass。
        std::shared_ptr<RenderPassBase> m_directional_light_pass;
        /// 引用当前流程使用的光源阴影渲染 Pass。
        std::shared_ptr<RenderPassBase> m_point_light_shadow_pass;
        /// 引用当前流程使用的相机渲染 Pass。
        std::shared_ptr<RenderPassBase> m_main_camera_pass;
        /// 引用当前流程使用的渲染 Pass。
        std::shared_ptr<RenderPassBase> m_color_grading_pass;
        /// 引用当前流程使用的渲染 Pass。
        std::shared_ptr<RenderPassBase> m_fxaa_pass;
        /// 引用当前流程使用的渲染 Pass。
        std::shared_ptr<RenderPassBase> m_vignette_pass;
        /// 引用当前流程使用的渲染 Pass。
        std::shared_ptr<RenderPassBase> m_tone_mapping_pass;
        /// 引用当前流程使用的界面渲染 Pass。
        std::shared_ptr<RenderPassBase> m_ui_pass;
        /// 引用当前流程使用的界面渲染 Pass。
        std::shared_ptr<RenderPassBase> m_combine_ui_pass;
        /// 引用当前流程使用的渲染 Pass。
        std::shared_ptr<RenderPassBase> m_pick_pass;
        /// 引用当前流程使用的粒子渲染 Pass。
        std::shared_ptr<RenderPassBase> m_particle_pass;

    };
} // namespace Piccolo
