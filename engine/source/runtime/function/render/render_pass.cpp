#include "runtime/function/render/render_pass.h"

#include "runtime/core/base/macro.h"

#include "runtime/function/render/render_resource.h"
#include "runtime/function/render/interface/vulkan/vulkan_rhi.h"

Piccolo::VisiableNodes Piccolo::RenderPass::m_visiable_nodes;

namespace Piccolo
{
    /// 初始化当前对象。
    void RenderPass::initialize(const RenderPassInitInfo* init_info)
    {
        m_global_render_resource =
            &(std::static_pointer_cast<RenderResource>(m_render_resource)->m_global_render_resource);
    }
    /// 绘制当前对象。
    void RenderPass::draw() {}

    /// 执行 postInitialize 对应的处理流程。
    void RenderPass::postInitialize() {}

    /// 返回渲染渲染 Pass。
    RHIRenderPass* RenderPass::getRenderPass() const { return m_framebuffer.render_pass; }

    /// 返回帧缓冲图像。
    std::vector<RHIImageView*> RenderPass::getFramebufferImageViews() const
    {
        std::vector<RHIImageView*> image_views;
        for (auto& attach : m_framebuffer.attachments)
        {
            image_views.push_back(attach.view);
        }
        return image_views;
    }

    /// 返回描述符。
    std::vector<RHIDescriptorSetLayout*> RenderPass::getDescriptorSetLayouts() const
    {
        std::vector<RHIDescriptorSetLayout*> layouts;
        for (auto& desc : m_descriptor_infos)
        {
            layouts.push_back(desc.layout);
        }
        return layouts;
    }
} // namespace Piccolo
