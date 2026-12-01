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
        /// 标记FXAA 开关是否启用。
        bool                                enable_fxaa {false};
        /// 保存暗角参数。
        VignetteSettings vignette;
        /// 持有渲染资源的引用或句柄。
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
        /// 使用前向路径记录并提交当前帧渲染命令。
        virtual void forwardRender(std::shared_ptr<RHI> rhi, std::shared_ptr<RenderResourceBase> render_resource);
        /// 使用延迟路径记录并提交当前帧渲染命令。
        virtual void deferredRender(std::shared_ptr<RHI> rhi, std::shared_ptr<RenderResourceBase> render_resource);

        /// 初始化uirender_backend 数据。
        void             initializeUIRenderBackend(WindowUI* window_ui);
        /// 返回网格。
        virtual uint32_t getGuidOfPickedMesh(const Vector2& picked_uv) = 0;

    protected:
        /// 持有RHI 后端的引用或句柄。
        std::shared_ptr<RHI> m_rhi;

        /// 持有光源渲染 Pass的引用或句柄。
        std::shared_ptr<RenderPassBase> m_directional_light_pass;
        /// 持有光源阴影渲染 Pass的引用或句柄。
        std::shared_ptr<RenderPassBase> m_point_light_shadow_pass;
        /// 持有相机渲染 Pass的引用或句柄。
        std::shared_ptr<RenderPassBase> m_main_camera_pass;
        /// 持有渲染 Pass的引用或句柄。
        std::shared_ptr<RenderPassBase> m_color_grading_pass;
        /// 持有渲染 Pass的引用或句柄。
        std::shared_ptr<RenderPassBase> m_fxaa_pass;
        /// 持有渲染 Pass的引用或句柄。
        std::shared_ptr<RenderPassBase> m_vignette_pass;
        /// 持有渲染 Pass的引用或句柄。
        std::shared_ptr<RenderPassBase> m_tone_mapping_pass;
        /// 持有界面渲染 Pass的引用或句柄。
        std::shared_ptr<RenderPassBase> m_ui_pass;
        /// 持有界面渲染 Pass的引用或句柄。
        std::shared_ptr<RenderPassBase> m_combine_ui_pass;
        /// 持有渲染 Pass的引用或句柄。
        std::shared_ptr<RenderPassBase> m_pick_pass;
        /// 持有粒子渲染 Pass的引用或句柄。
        std::shared_ptr<RenderPassBase> m_particle_pass;

    };
} // namespace Piccolo
