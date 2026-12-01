#pragma once

#include "runtime/function/render/render_pass.h"

namespace Piccolo
{
    /// 封装 WindowUI 类型相关的数据和操作。
    class WindowUI;

    /// 保存UIPassInitInfo 数据所需的配置与运行数据。
    struct UIPassInitInfo : RenderPassInitInfo
    {
        /// 引用当前流程使用的渲染渲染 Pass。
        RHIRenderPass* render_pass;
    };

    /// 实现UIPass 数据所需的资源绑定、管线配置与绘制命令。
    class UIPass : public RenderPass
    {
    public:
        /// 初始化当前对象。
        void initialize(const RenderPassInitInfo* init_info) override final;
        /// 初始化uirender_backend 数据。
        void initializeUIRenderBackend(WindowUI* window_ui) override final;
        /// 绘制当前对象。
        void draw() override final;

    private:
        /// 上传fonts 数据。
        void uploadFonts();

    private:
        /// 引用当前流程使用的窗口界面。
        WindowUI* m_window_ui;
    };
} // namespace Piccolo
