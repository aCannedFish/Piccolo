#pragma once

#include "runtime/function/render/render_pass.h"

namespace Piccolo
{
    /// 保存CombineUIPassInitInfo 数据所需的配置与运行数据。
    struct CombineUIPassInitInfo : RenderPassInitInfo
    {
        /// 引用当前流程使用的渲染渲染 Pass。
        RHIRenderPass* render_pass;
        /// 引用当前流程使用的场景输入附件。
        RHIImageView*  scene_input_attachment;
        /// 引用当前流程使用的界面输入附件。
        RHIImageView*  ui_input_attachment;
    };

    /// 实现CombineUIPass 数据所需的资源绑定、管线配置与绘制命令。
    class CombineUIPass : public RenderPass
    {
    public:
        /// 初始化当前对象。
        void initialize(const RenderPassInitInfo* init_info) override final;
        /// 绘制当前对象。
        void draw() override final;

        /// 更新帧缓冲。
        void updateAfterFramebufferRecreate(RHIImageView* scene_input_attachment, RHIImageView* ui_input_attachment);

    private:
        /// 配置描述符布局。
        void setupDescriptorSetLayout();
        /// 配置pipelines 数据。
        void setupPipelines();
        /// 配置描述符。
        void setupDescriptorSet();
    };
} // namespace Piccolo
