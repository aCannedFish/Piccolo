#pragma once

namespace Piccolo
{
    /// 保存编辑器全局上下文所需的配置与运行数据。
    struct EditorGlobalContextInitInfo
    {
        /// 组织窗口系统的初始化、逐帧更新与清理流程。
        class WindowSystem* window_system;
        /// 组织渲染系统的初始化、逐帧更新与清理流程。
        class RenderSystem* render_system;
        /// 封装 PiccoloEngine 类型相关的数据和操作。
        class PiccoloEngine*  engine_runtime;
    };

    /// 封装 EditorGlobalContext 类型相关的数据和操作。
    class EditorGlobalContext
    {
    public:
        /// 管理编辑器场景的生命周期、缓存与访问入口。
        class EditorSceneManager* m_scene_manager {nullptr};
        /// 管理编辑器输入的生命周期、缓存与访问入口。
        class EditorInputManager* m_input_manager {nullptr};
        /// 组织渲染系统的初始化、逐帧更新与清理流程。
        class RenderSystem*       m_render_system {nullptr};
        /// 组织窗口系统的初始化、逐帧更新与清理流程。
        class WindowSystem*       m_window_system {nullptr};
        /// 封装 PiccoloEngine 类型相关的数据和操作。
        class PiccoloEngine*        m_engine_runtime {nullptr};

    public:
        /// 初始化当前对象。
        void initialize(const EditorGlobalContextInitInfo& init_info);
        /// 清理当前对象。
        void clear();
    };

    extern EditorGlobalContext g_editor_global_context;
} // namespace Piccolo