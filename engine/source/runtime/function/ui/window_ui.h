#pragma once

#include <memory>

namespace Piccolo
{
    /// 组织窗口系统的初始化、逐帧更新与清理流程。
    class WindowSystem;
    /// 组织渲染系统的初始化、逐帧更新与清理流程。
    class RenderSystem;

    /// 保存窗口所需的配置与运行数据。
    struct WindowUIInitInfo
    {
        /// 引用当前流程使用的窗口系统。
        std::shared_ptr<WindowSystem> window_system;
        /// 引用当前流程使用的渲染系统。
        std::shared_ptr<RenderSystem> render_system;
    };

    /// 封装 WindowUI 类型相关的数据和操作。
    class WindowUI
    {
    public:
        /// 初始化当前对象。
        virtual void initialize(WindowUIInitInfo init_info) = 0;
        /// 执行 preRender 对应的处理流程。
        virtual void preRender() = 0;
    };
} // namespace Piccolo
