#pragma once

#include "runtime/function/render/render_pass.h"
#include "runtime/resource/res_type/data/vignette_settings.h"

namespace Piccolo
{
    // Borrows the main camera render pass and its scene-color input attachment.
    /// 保存 VignettePass 初始化所需的主 RenderPass、输入附件和效果参数。
    struct VignettePassInitInfo : RenderPassInitInfo
    {
        /// 借用 MainCameraPass 创建的 RenderPass。
        RHIRenderPass*   render_pass;
        /// 指向 FXAA 或 Color Grading 输出的场景颜色附件。
        RHIImageView*    input_attachment;
        /// 初始暗角开关、强度和半径。
        VignetteSettings settings;
    };

    // Copies the scene through a radial attenuation pass before the UI is composited.
    /// 在 UI 合成前对场景颜色执行径向暗化，并保留原始 alpha。
    class VignettePass : public RenderPass
    {
    public:
        /// 创建 input attachment 描述符、push constant 管线布局和全屏三角形管线。
        void initialize(const RenderPassInitInfo* init_info) override final;
        /// 推送视口与暗角参数，绘制覆盖当前视口的全屏三角形。
        void draw() override final;
        /// 更新效果参数并限制强度、内半径和外半径的合法范围。
        void setSettings(const VignetteSettings& settings);
        /// 交换链重建后把描述符改写为新的输入附件视图。
        void updateAfterFramebufferRecreate(RHIImageView* input_attachment);

    private:
        // Two vec4 blocks match the GLSL push-constant layout without a per-frame buffer.
        /// 按两个 vec4 的布局保存视口和暗角参数，必须与 GLSL push constant 一致。
        struct VignettePushConstants
        {
            /// 保存视口原点与尺寸，布局对应 GLSL 的第一个 vec4。
            float viewport[4];
            /// 保存强度、内半径和外半径，布局对应 GLSL 的第二个 vec4。
            float settings[4];
        };

        /// 配置描述符布局。
        void setupDescriptorSetLayout();
        /// 创建使用 post_process.vert 和 vignette.frag 的图形管线。
        void setupPipelines();
        /// 配置描述符。
        void setupDescriptorSet();

        /// 保存下一次 draw 使用的已校验参数。
        VignetteSettings m_settings;
    };
} // namespace Piccolo
