#pragma once

#include "runtime/function/render/interface/rhi.h"
#include "debug_draw_primitive.h"

namespace Piccolo
{

    /// 封装 DebugDrawFrameBufferAttachment 类型相关的数据和操作。
    struct DebugDrawFrameBufferAttachment
    {
        /// 引用当前流程使用的nullptr 数据。
        RHIImage* image = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIDeviceMemory* mem = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIImageView* view = nullptr;
        /// 保存当前对象使用的format 数据。
        RHIFormat       format;
    };

    /// 封装 DebugDrawFramebuffer 类型相关的数据和操作。
    struct DebugDrawFramebuffer
    {
        /// 保存当前对象使用的width 数据。
        int           width;
        /// 保存当前对象使用的height 数据。
        int           height;
        /// 引用当前流程使用的nullptr 数据。
        RHIRenderPass* render_pass = nullptr;

        /// 引用当前流程使用的framebuffers 数据。
        std::vector<RHIFramebuffer*> framebuffers;
        /// 保存当前流程维护的attachments 数据集合。
        std::vector<DebugDrawFrameBufferAttachment> attachments;
    };

    /// 封装 DebugDrawPipelineBase 类型相关的数据和操作。
    struct DebugDrawPipelineBase
    {
        /// 引用当前流程使用的nullptr 数据。
        RHIPipelineLayout* layout = nullptr;
        /// 引用当前流程使用的nullptr 数据。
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
        /// 保存当前对象使用的管线类型。
        DebugDrawPipelineType m_pipeline_type;
        /// 构造 DebugDrawPipeline 实例所需的状态。
        DebugDrawPipeline(DebugDrawPipelineType pipelineType) {m_pipeline_type = pipelineType; }
        /// 初始化当前对象。
        void initialize();
        /// 执行 destory 对应的处理流程。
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
        /// 配置渲染渲染 Pass。
        void setupRenderPass();
        /// 配置描述符布局。
        void setupDescriptorLayout();
        /// 配置pipelines 数据。
        void setupPipelines();

        /// 引用当前流程使用的描述符布局。
        RHIDescriptorSetLayout* m_descriptor_layout;
        /// 保存当前流程维护的渲染集合。
        std::vector<DebugDrawPipelineBase> m_render_pipelines;
        /// 保存当前对象使用的帧缓冲。
        DebugDrawFramebuffer m_framebuffer;
        /// 引用当前流程使用的m_rhi 数据。
        std::shared_ptr<RHI> m_rhi;

    };
}
