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
        /// 持有光源网格的引用或句柄。
        std::vector<RenderMeshNode>*              p_directional_light_visible_mesh_nodes {nullptr};
        /// 持有网格的引用或句柄。
        std::vector<RenderMeshNode>*              p_point_lights_visible_mesh_nodes {nullptr};
        /// 持有相机网格的引用或句柄。
        std::vector<RenderMeshNode>*              p_main_camera_visible_mesh_nodes {nullptr};
        /// 持有节点的引用或句柄。
        RenderAxisNode*                           p_axis_node {nullptr};
    };

    /// 实现RenderPass所需的资源绑定、管线配置与绘制命令。
    class RenderPass : public RenderPassBase
    {
    public:
        /// 封装 FrameBufferAttachment 类型相关的数据和操作。
        struct FrameBufferAttachment
        {
            /// 持有图像的引用或句柄。
            RHIImage*        image;
            /// 持有设备内存的引用或句柄。
            RHIDeviceMemory* mem;
            /// 持有图像视图的引用或句柄。
            RHIImageView*    view;
            /// 保存格式。
            RHIFormat       format;
        };

        /// 封装 Framebuffer 类型相关的数据和操作。
        struct Framebuffer
        {
            /// 保存宽度。
            int           width;
            /// 保存高度。
            int           height;
            /// 持有帧缓冲的引用或句柄。
            RHIFramebuffer* framebuffer;
            /// 持有RenderPass的引用或句柄。
            RHIRenderPass*  render_pass;

            /// 保存附件集合。
            std::vector<FrameBufferAttachment> attachments;
        };

        /// 封装 Descriptor 类型相关的数据和操作。
        struct Descriptor
        {
            /// 持有布局的引用或句柄。
            RHIDescriptorSetLayout* layout;
            /// 持有描述符的引用或句柄。
            RHIDescriptorSet*       descriptor_set;
        };

        /// 封装 RenderPipelineBase 类型相关的数据和操作。
        struct RenderPipelineBase
        {
            /// 持有布局的引用或句柄。
            RHIPipelineLayout* layout;
            /// 持有管线的引用或句柄。
            RHIPipeline*       pipeline;
        };

        /// 持有全局渲染资源的引用或句柄。
        GlobalRenderResource*      m_global_render_resource {nullptr};

        /// 保存描述符集合。
        std::vector<Descriptor>         m_descriptor_infos;
        /// 保存渲染集合。
        std::vector<RenderPipelineBase> m_render_pipelines;
        /// 保存帧缓冲。
        Framebuffer                     m_framebuffer;

        /// 初始化当前对象。
        void initialize(const RenderPassInitInfo* init_info) override;
        /// 依赖 Pass 初始化完成后，补充需要延后绑定的资源。
        void postInitialize() override;

        /// 绘制当前对象。
        virtual void draw();

        /// 返回RenderPass。
        virtual RHIRenderPass*                       getRenderPass() const;
        /// 返回帧缓冲图像。
        virtual std::vector<RHIImageView*>           getFramebufferImageViews() const;
        /// 返回描述符。
        virtual std::vector<RHIDescriptorSetLayout*> getDescriptorSetLayouts() const;

        /// 保存节点。
        static VisiableNodes m_visiable_nodes;

    private:
    };
} // namespace Piccolo
