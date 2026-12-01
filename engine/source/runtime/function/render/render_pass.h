#pragma once

#include "runtime/function/render/render_common.h"
#include "runtime/function/render/render_pass_base.h"
#include "runtime/function/render/render_resource.h"

#include <vulkan/vulkan.h>

#include <memory>
#include <vector>

namespace Piccolo
{
    /// 封装 VulkanRHI 类型相关的数据和操作。
    class VulkanRHI;

    enum
    {
        _main_camera_pass_gbuffer_a                     = 0,
        _main_camera_pass_gbuffer_b                     = 1,
        _main_camera_pass_gbuffer_c                     = 2,
        _main_camera_pass_backup_buffer_odd             = 3,
        _main_camera_pass_backup_buffer_even            = 4,
        _main_camera_pass_post_process_buffer_odd       = 5,
        _main_camera_pass_post_process_buffer_even      = 6,
        _main_camera_pass_depth                         = 7,
        _main_camera_pass_swap_chain_image              = 8,
        _main_camera_pass_custom_attachment_count       = 5,
        _main_camera_pass_post_process_attachment_count = 2,
        _main_camera_pass_attachment_count              = 9,
    };

    enum
    {
        _main_camera_subpass_basepass = 0,
        _main_camera_subpass_deferred_lighting,
        _main_camera_subpass_forward_lighting,
        _main_camera_subpass_tone_mapping,
        _main_camera_subpass_color_grading,
        _main_camera_subpass_fxaa,
        _main_camera_subpass_vignette,
        _main_camera_subpass_ui,
        _main_camera_subpass_combine_ui,
        _main_camera_subpass_count
    };

    /// 封装 VisiableNodes 类型相关的数据和操作。
    struct VisiableNodes
    {
        /// 引用当前流程使用的光源网格。
        std::vector<RenderMeshNode>*              p_directional_light_visible_mesh_nodes {nullptr};
        /// 引用当前流程使用的网格。
        std::vector<RenderMeshNode>*              p_point_lights_visible_mesh_nodes {nullptr};
        /// 引用当前流程使用的相机网格。
        std::vector<RenderMeshNode>*              p_main_camera_visible_mesh_nodes {nullptr};
        /// 引用当前流程使用的节点。
        RenderAxisNode*                           p_axis_node {nullptr};
    };

    /// 实现渲染渲染 Pass所需的资源绑定、管线配置与绘制命令。
    class RenderPass : public RenderPassBase
    {
    public:
        /// 封装 FrameBufferAttachment 类型相关的数据和操作。
        struct FrameBufferAttachment
        {
            /// 引用当前流程使用的图像。
            RHIImage*        image;
            /// 引用当前流程使用的mem 数据。
            RHIDeviceMemory* mem;
            /// 引用当前流程使用的view 数据。
            RHIImageView*    view;
            /// 保存当前对象使用的format 数据。
            RHIFormat       format;
        };

        /// 封装 Framebuffer 类型相关的数据和操作。
        struct Framebuffer
        {
            /// 保存当前对象使用的width 数据。
            int           width;
            /// 保存当前对象使用的height 数据。
            int           height;
            /// 引用当前流程使用的帧缓冲。
            RHIFramebuffer* framebuffer;
            /// 引用当前流程使用的渲染渲染 Pass。
            RHIRenderPass*  render_pass;

            /// 保存当前流程维护的attachments 数据集合。
            std::vector<FrameBufferAttachment> attachments;
        };

        /// 封装 Descriptor 类型相关的数据和操作。
        struct Descriptor
        {
            /// 引用当前流程使用的布局。
            RHIDescriptorSetLayout* layout;
            /// 引用当前流程使用的描述符。
            RHIDescriptorSet*       descriptor_set;
        };

        /// 封装 RenderPipelineBase 类型相关的数据和操作。
        struct RenderPipelineBase
        {
            /// 引用当前流程使用的布局。
            RHIPipelineLayout* layout;
            /// 引用当前流程使用的管线。
            RHIPipeline*       pipeline;
        };

        /// 引用当前流程使用的全局渲染资源。
        GlobalRenderResource*      m_global_render_resource {nullptr};

        /// 保存当前流程维护的描述符集合。
        std::vector<Descriptor>         m_descriptor_infos;
        /// 保存当前流程维护的渲染集合。
        std::vector<RenderPipelineBase> m_render_pipelines;
        /// 保存当前对象使用的帧缓冲。
        Framebuffer                     m_framebuffer;

        /// 初始化当前对象。
        void initialize(const RenderPassInitInfo* init_info) override;
        /// 执行 postInitialize 对应的处理流程。
        void postInitialize() override;

        /// 绘制当前对象。
        virtual void draw();

        /// 返回渲染渲染 Pass。
        virtual RHIRenderPass*                       getRenderPass() const;
        /// 返回帧缓冲图像。
        virtual std::vector<RHIImageView*>           getFramebufferImageViews() const;
        /// 返回描述符。
        virtual std::vector<RHIDescriptorSetLayout*> getDescriptorSetLayouts() const;

        /// 保存当前对象使用的m_visiable_nodes 数据。
        static VisiableNodes m_visiable_nodes;

    private:
    };
} // namespace Piccolo
