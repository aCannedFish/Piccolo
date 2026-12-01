#pragma once

#include "runtime/function/render/render_pass.h"

namespace Piccolo
{
    /// 保存渲染 Pass所需的配置与运行数据。
    struct ColorGradingPassInitInfo : RenderPassInitInfo
    {
        /// 持有RenderPass的引用或句柄。
        RHIRenderPass* render_pass;
        /// 持有输入附件的引用或句柄。
        RHIImageView* input_attachment;
    };

    /// 实现渲染 Pass所需的资源绑定、管线配置与绘制命令。
    class ColorGradingPass : public RenderPass
    {
    public:
        /// 初始化当前对象。
        void initialize(const RenderPassInitInfo* init_info) override final;
        /// 绘制当前对象。
        void draw() override final;

        /// 更新帧缓冲。
        void updateAfterFramebufferRecreate(RHIImageView* input_attachment);

    private:
        /// 配置描述符布局。
        void setupDescriptorSetLayout();
        /// 配置pipelines 数据。
        void setupPipelines();
        /// 配置描述符。
        void setupDescriptorSet();
    };
} // namespace Piccolo
