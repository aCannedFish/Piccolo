#pragma once

#include "runtime/function/render/render_pass.h"

namespace Piccolo
{
    /// 封装 RenderResourceBase 类型相关的数据和操作。
    class RenderResourceBase;

    /// 实现光源阴影渲染 Pass所需的资源绑定、管线配置与绘制命令。
    class DirectionalLightShadowPass : public RenderPass
    {
    public:
        /// 初始化当前对象。
        void initialize(const RenderPassInitInfo* init_info) override final;
        /// 执行 postInitialize 对应的处理流程。
        void postInitialize() override final;
        /// 准备渲染 Pass。
        void preparePassData(std::shared_ptr<RenderResourceBase> render_resource) override final;
        /// 绘制当前对象。
        void draw() override final;

        /// 设置网格布局。
        void setPerMeshLayout(RHIDescriptorSetLayout* layout) { m_per_mesh_layout = layout; }

    private:
        /// 配置attachments 数据。
        void setupAttachments();
        /// 配置渲染渲染 Pass。
        void setupRenderPass();
        /// 配置帧缓冲。
        void setupFramebuffer();
        /// 配置描述符布局。
        void setupDescriptorSetLayout();
        /// 配置pipelines 数据。
        void setupPipelines();
        /// 配置描述符。
        void setupDescriptorSet();
        /// 绘制model 数据。
        void drawModel();

    private:
        /// 引用当前流程使用的网格布局。
        RHIDescriptorSetLayout* m_per_mesh_layout;
        MeshDirectionalLightShadowPerframeStorageBufferObject
            /// 保存当前对象使用的网格光源阴影缓冲区对象。
            m_mesh_directional_light_shadow_perframe_storage_buffer_object;
    };
} // namespace Piccolo
