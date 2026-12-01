#pragma once

#include "runtime/function/render/render_pipeline_base.h"

namespace Piccolo
{
    /// 封装 RenderPipeline 类型相关的数据和操作。
    class RenderPipeline : public RenderPipelineBase
    {
    public:
        /// 初始化当前对象。
        virtual void initialize(RenderPipelineInitInfo init_info) override final;

        /// 使用前向路径记录并提交当前帧渲染命令。
        virtual void forwardRender(std::shared_ptr<RHI>                rhi,
                                   std::shared_ptr<RenderResourceBase> render_resource) override final;

        /// 使用延迟路径记录并提交当前帧渲染命令。
        virtual void deferredRender(std::shared_ptr<RHI>                rhi,
                                    std::shared_ptr<RenderResourceBase> render_resource) override final;

        /// 交换链重建后更新所有 Pass 的 framebuffer 和附件描述符。
        void passUpdateAfterRecreateSwapchain();

        /// 返回网格。
        virtual uint32_t getGuidOfPickedMesh(const Vector2& picked_uv) override final;

        /// 设置状态。
        void setAxisVisibleState(bool state);

        /// 设置selected_axis 数据。
        void setSelectedAxis(size_t selected_axis);

        /// 设置vignette_settings 数据。
        void setVignetteSettings(const VignetteSettings& settings);
    };
} // namespace Piccolo
