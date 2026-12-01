#pragma once

#include "runtime/function/render/render_pass.h"

#include "runtime/function/render/passes/color_grading_pass.h"
#include "runtime/function/render/passes/combine_ui_pass.h"
#include "runtime/function/render/passes/fxaa_pass.h"
#include "runtime/function/render/passes/vignette_pass.h"
#include "runtime/function/render/passes/tone_mapping_pass.h"
#include "runtime/function/render/passes/ui_pass.h"
#include "runtime/function/render/passes/particle_pass.h"

namespace Piccolo
{
    /// 封装 RenderResourceBase 类型相关的数据和操作。
    class RenderResourceBase;

    /// 保存主相机 Pass 初始化时使用的后处理开关。
    struct MainCameraPassInitInfo : RenderPassInitInfo
    {
        /// 控制是否实际执行 FXAA 绘制。
        bool enble_fxaa;
    };

    /// 组织场景 G-buffer、光照、后处理、编辑器 UI 和交换链输出。
    class MainCameraPass : public RenderPass
    {
    public:
        // 1: per mesh layout
        // 2: global layout
        // 3: mesh per material layout
        // 4: sky box layout
        // 5: axis layout
        // 6: billboard type particle layout
        // 7: gbuffer lighting
        /// 列出布局类型可使用的离散取值。
        enum LayoutType : uint8_t
        {
            _per_mesh = 0,
            _mesh_global,
            _mesh_per_material,
            _skybox,
            _axis,
            _particle,
            _deferred_lighting,
            _layout_type_count
        };

        // 1. model
        // 2. sky box
        // 3. axis
        // 4. billboard type particle
        /// 列出渲染类型可使用的离散取值。
        enum RenderPipeLineType : uint8_t
        {
            _render_pipeline_type_mesh_gbuffer = 0,
            _render_pipeline_type_deferred_lighting,
            _render_pipeline_type_mesh_lighting,
            _render_pipeline_type_skybox,
            _render_pipeline_type_axis,
            _render_pipeline_type_particle,
            _render_pipeline_type_count
        };

        /// 创建附件、RenderPass、管线、描述符和交换链 framebuffer。
        void initialize(const RenderPassInitInfo* init_info) override final;

        /// 从 RenderResource 复制当前帧网格和坐标轴常量。
        void preparePassData(std::shared_ptr<RenderResourceBase> render_resource) override final;

        /// 使用延迟渲染路径按 subpass 顺序记录主相机命令。
        void draw(ColorGradingPass& color_grading_pass,
            FXAAPass& fxaa_pass,
            VignettePass& vignette_pass,
            ToneMappingPass& tone_mapping_pass,
            UIPass& ui_pass,
            CombineUIPass& combine_ui_pass,
            ParticlePass& particle_pass,
            uint32_t          current_swapchain_image_index);

        /// 绘制forward 数据。
        void drawForward(ColorGradingPass& color_grading_pass,
            FXAAPass& fxaa_pass,
            VignettePass& vignette_pass,
            ToneMappingPass& tone_mapping_pass,
            UIPass& ui_pass,
            CombineUIPass& combine_ui_pass,
            ParticlePass& particle_pass,
            uint32_t          current_swapchain_image_index);

        /// 复制法线图像。
        void copyNormalAndDepthImage();

        /// 引用当前流程使用的光源阴影图像。
        RHIImageView* m_point_light_shadow_color_image_view;
        /// 引用当前流程使用的光源阴影图像。
        RHIImageView* m_directional_light_shadow_color_image_view;

        /// 记录m_is_show_axis 数据是否成立或启用。
        bool                                         m_is_show_axis{ false };
        /// 记录m_enable_fxaa 数据是否成立或启用。
        bool                                         m_enable_fxaa{ false };
        /// 保存当前对象使用的m_selected_axis 数据。
        size_t                                       m_selected_axis{ 3 };
        /// 保存当前对象使用的网格缓冲区对象。
        MeshPerframeStorageBufferObject              m_mesh_perframe_storage_buffer_object;
        /// 保存当前对象使用的缓冲区对象。
        AxisStorageBufferObject                      m_axis_storage_buffer_object;

        /// 更新帧缓冲。
        void updateAfterFramebufferRecreate();

        /// 返回渲染命令缓冲区。
        RHICommandBuffer* getRenderCommandBuffer();

        /// 设置粒子渲染 Pass。
        void setParticlePass(std::shared_ptr<ParticlePass> pass);

    private:
        /// 配置粒子渲染 Pass。
        void setupParticlePass();
        /// 配置attachments 数据。
        void setupAttachments();
        /// 配置渲染渲染 Pass。
        void setupRenderPass();
        /// 配置描述符布局。
        void setupDescriptorSetLayout();
        /// 配置pipelines 数据。
        void setupPipelines();
        /// 配置描述符。
        void setupDescriptorSet();
        /// 配置帧缓冲描述符。
        void setupFramebufferDescriptorSet();
        /// 配置交换链。
        void setupSwapchainFramebuffers();

        /// 配置全局描述符。
        void setupModelGlobalDescriptorSet();
        /// 配置描述符。
        void setupSkyboxDescriptorSet();
        /// 配置描述符。
        void setupAxisDescriptorSet();
        /// 配置粒子描述符。
        void setupParticleDescriptorSet();
        /// 配置描述符。
        void setupGbufferLightingDescriptorSet();

        /// 绘制网格。
        void drawMeshGbuffer();
        /// 绘制deferred_lighting 数据。
        void drawDeferredLighting();
        /// 绘制网格。
        void drawMeshLighting();
        /// 绘制skybox 数据。
        void drawSkybox();
        /// 绘制axis 数据。
        void drawAxis();



    private:
        /// 引用当前流程使用的交换链。
        std::vector<RHIFramebuffer*> m_swapchain_framebuffers;
        /// 引用当前流程使用的粒子渲染 Pass。
        std::shared_ptr<ParticlePass> m_particle_pass;
    };
} // namespace Piccolo
