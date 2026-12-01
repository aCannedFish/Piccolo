#pragma once

#include <filesystem>

namespace Piccolo
{
    /// 封装 EngineInitParams 类型相关的数据和操作。
    struct EngineInitParams;

    /// 管理配置的生命周期、缓存与访问入口。
    class ConfigManager
    {
    public:
        /// 初始化当前对象。
        void initialize(const std::filesystem::path& config_file_path);

        /// 返回root_folder 数据。
        const std::filesystem::path& getRootFolder() const;
        /// 返回资产。
        const std::filesystem::path& getAssetFolder() const;
        /// 返回schema_folder 数据。
        const std::filesystem::path& getSchemaFolder() const;
        /// 返回编辑器。
        const std::filesystem::path& getEditorBigIconPath() const;
        /// 返回编辑器。
        const std::filesystem::path& getEditorSmallIconPath() const;
        /// 返回编辑器。
        const std::filesystem::path& getEditorFontPath() const;

#ifdef ENABLE_PHYSICS_DEBUG_RENDERER
        /// 返回物理资产。
        const std::filesystem::path& getJoltPhysicsAssetFolder() const;
#endif

        /// 返回世界。
        const std::string& getDefaultWorldUrl() const;
        /// 返回全局。
        const std::string& getGlobalRenderingResUrl() const;
        /// 返回全局粒子。
        const std::string& getGlobalParticleResUrl() const;

    private:
        /// 保存当前对象使用的m_root_folder 数据。
        std::filesystem::path m_root_folder;
        /// 保存当前对象使用的资产。
        std::filesystem::path m_asset_folder;
        /// 保存当前对象使用的m_schema_folder 数据。
        std::filesystem::path m_schema_folder;
        /// 保存当前对象使用的编辑器。
        std::filesystem::path m_editor_big_icon_path;
        /// 保存当前对象使用的编辑器。
        std::filesystem::path m_editor_small_icon_path;
        /// 保存当前对象使用的编辑器。
        std::filesystem::path m_editor_font_path;

#ifdef ENABLE_PHYSICS_DEBUG_RENDERER
        /// 保存当前对象使用的物理资产。
        std::filesystem::path m_jolt_physics_asset_folder;
#endif

        /// 保存当前对象使用的世界。
        std::string m_default_world_url;
        /// 保存当前对象使用的全局。
        std::string m_global_rendering_res_url;
        /// 保存当前对象使用的全局粒子。
        std::string m_global_particle_res_url;
    };
} // namespace Piccolo
