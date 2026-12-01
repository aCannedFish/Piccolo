#pragma once

#include "runtime/function/render/interface/rhi.h"
#include "debug_draw_primitive.h"

namespace Piccolo
{

    /// 封装 DebugDrawFrameBufferAttachment 类型相关的数据和操作。
    struct DebugDrawFrameBufferAttachment
    {
        /// 持有图像的引用或句柄。
        RHIImage* image = nullptr;
        /// 持有设备内存的引用或句柄。
        RHIDeviceMemory* mem = nullptr;
        /// 持有图像视图的引用或句柄。
        RHIImageView* view = nullptr;
        /// 保存格式。
        RHIFormat       format;
    };

    /// 封装 DebugDrawFramebuffer 类型相关的数据和操作。
    struct DebugDrawFramebuffer
    {
        /// 保存宽度。
        int           width;
        /// 保存高度。
        int           height;
        /// 持有RenderPass的引用或句柄。
        RHIRenderPass* render_pass = nullptr;

        /// 持有帧缓冲的引用或句柄。
        std::vector<RHIFramebuffer*> framebuffers;
        /// 保存附件集合。
        std::vector<DebugDrawFrameBufferAttachment> attachments;
    };

    /// 封装 DebugDrawPipelineBase 类型相关的数据和操作。
    struct DebugDrawPipelineBase
    {
        /// 持有布局的引用或句柄。
        RHIPipelineLayout* layout = nullptr;
        /// 持有管线的引用或句柄。
        RHIPipeline* pipeline = nullptr;
    };

    /// 列出管线类型可使用的离散取值。
    enum DebugDrawPipelineType : uint8_t
    {
        _debug_draw_pipeline_type_point = 0,
        _debug_draw_pipeline_type_line,
        _debug_draw_pipeline_type_triangle,
        _debug_draw_pipeline_type_point_no_depth_test,
        _debug_draw_pipeline_type_line_no_depth_test,
        _debug_draw_pipeline_type_triangle_no_depth_test,
        _debug_draw_pipeline_type_count,
    };

    /// 封装 DebugDrawPipeline 类型相关的数据和操作。
    class DebugDrawPipeline
    {
    public:
        /// 保存管线类型。
        DebugDrawPipelineType m_pipeline_type;
        /// 构造 DebugDrawPipeline 实例所需的状态。
        DebugDrawPipeline(DebugDrawPipelineType pipelineType) {m_pipeline_type = pipelineType; }
        /// 初始化当前对象。
        void initialize();
        /// 销毁该对象持有的运行时资源。
        void destory();
        /// 返回管线。
        const DebugDrawPipelineBase &getPipeline() const;
        /// 返回帧缓冲。
        const DebugDrawFramebuffer &getFramebuffer() const;

        /// 重新创建交换链。
        void recreateAfterSwapchain();

    private:
        /// 配置attachments 数据。
        void setupAttachments();
        /// 配置帧缓冲。
        void setupFramebuffer();
        /// 配置RenderPass。
        void setupRenderPass();
        /// 配置描述符布局。
        void setupDescriptorLayout();
        /// 配置pipelines 数据。
        void setupPipelines();

        /// 持有描述符布局的引用或句柄。
        RHIDescriptorSetLayout* m_descriptor_layout;
        /// 保存渲染集合。
        std::vector<DebugDrawPipelineBase> m_render_pipelines;
        /// 保存帧缓冲。
        DebugDrawFramebuffer m_framebuffer;
        /// 持有RHI 后端的引用或句柄。
        std::shared_ptr<RHI> m_rhi;

    };
}
