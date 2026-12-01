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

        /// 执行 forwardRender 对应的处理流程。
        virtual void forwardRender(std::shared_ptr<RHI>                rhi,
                                   std::shared_ptr<RenderResourceBase> render_resource) override final;

        /// 执行 deferredRender 对应的处理流程。
        virtual void deferredRender(std::shared_ptr<RHI>                rhi,
                                    std::shared_ptr<RenderResourceBase> render_resource) override final;

        /// 执行 passUpdateAfterRecreateSwapchain 对应的处理流程。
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
