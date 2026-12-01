#pragma once

#include <memory>
#include <string>

namespace Piccolo
{
    /// 统一创建日志器，并按日志级别输出运行信息。
    class LogSystem;
    /// 组织输入系统的初始化、逐帧更新与清理流程。
    class InputSystem;
    /// 管理物理的生命周期、缓存与访问入口。
    class PhysicsManager;
    /// 组织文件系统的初始化、逐帧更新与清理流程。
    class FileSystem;
    /// 管理资产的生命周期、缓存与访问入口。
    class AssetManager;
    /// 管理配置的生命周期、缓存与访问入口。
    class ConfigManager;
    /// 管理世界的生命周期、缓存与访问入口。
    class WorldManager;
    /// 组织渲染系统的初始化、逐帧更新与清理流程。
    class RenderSystem;
    /// 组织窗口系统的初始化、逐帧更新与清理流程。
    class WindowSystem;
    /// 管理粒子的生命周期、缓存与访问入口。
    class ParticleManager;
    /// 管理的生命周期、缓存与访问入口。
    class DebugDrawManager;
    /// 保存渲染配置所需的配置与运行数据。
    class RenderDebugConfig;

    /// 封装 EngineInitParams 类型相关的数据和操作。
    struct EngineInitParams;

    /// Manage the lifetime and creation/destruction order of all global system
    /// 封装 RuntimeGlobalContext 类型相关的数据和操作。
    class RuntimeGlobalContext
    {
    public:
        // create all global systems and initialize these systems
        /// 启动systems 数据。
        void startSystems(const std::string& config_file_path);
        // destroy all global systems
        /// 关闭systems 数据。
        void shutdownSystems();

    public:
        /// 引用当前流程使用的系统。
        std::shared_ptr<LogSystem>         m_logger_system;
        /// 引用当前流程使用的输入系统。
        std::shared_ptr<InputSystem>       m_input_system;
        /// 引用当前流程使用的文件系统。
        std::shared_ptr<FileSystem>        m_file_system;
        /// 引用当前流程使用的资产管理器。
        std::shared_ptr<AssetManager>      m_asset_manager;
        /// 引用当前流程使用的配置管理器。
        std::shared_ptr<ConfigManager>     m_config_manager;
        /// 引用当前流程使用的世界管理器。
        std::shared_ptr<WorldManager>      m_world_manager;
        /// 引用当前流程使用的物理管理器。
        std::shared_ptr<PhysicsManager>    m_physics_manager;
        /// 引用当前流程使用的窗口系统。
        std::shared_ptr<WindowSystem>      m_window_system;
        /// 引用当前流程使用的渲染系统。
        std::shared_ptr<RenderSystem>      m_render_system;
        /// 引用当前流程使用的粒子管理器。
        std::shared_ptr<ParticleManager>   m_particle_manager;
        /// 引用当前流程使用的管理器。
        std::shared_ptr<DebugDrawManager>  m_debugdraw_manager;
        /// 引用当前流程使用的渲染配置。
        std::shared_ptr<RenderDebugConfig> m_render_debug_config;
    };

    extern RuntimeGlobalContext g_runtime_global_context;
} // namespace Piccolo