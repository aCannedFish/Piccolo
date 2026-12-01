#pragma once

#include "runtime/resource/res_type/common/world.h"

#include <filesystem>
#include <string>

namespace Piccolo
{
    /// 封装 Level 类型相关的数据和操作。
    class Level;
    /// 封装 LevelDebugger 类型相关的数据和操作。
    class LevelDebugger;
    /// 封装 PhysicsScene 类型相关的数据和操作。
    class PhysicsScene;

    /// Manage all game worlds, it should be support multiple worlds, including game world and editor world.
    /// Currently, the implement just supports one active world and one active level
    /// 管理世界的生命周期、缓存与访问入口。
    class WorldManager
    {
    public:
        /// 释放 WorldManager 实例所需的状态。
        virtual ~WorldManager();

        /// 初始化当前对象。
        void initialize();
        /// 清理当前对象。
        void clear();

        /// 执行 reloadCurrentLevel 对应的处理流程。
        void reloadCurrentLevel();
        /// 保存关卡。
        void saveCurrentLevel();

        /// 更新当前对象。
        void                 tick(float delta_time);
        /// 返回关卡。
        std::weak_ptr<Level> getCurrentActiveLevel() const { return m_current_active_level; }

        /// 返回物理场景。
        std::weak_ptr<PhysicsScene> getCurrentActivePhysicsScene() const;

    private:
        /// 加载世界。
        bool loadWorld(const std::string& world_url);
        /// 加载关卡。
        bool loadLevel(const std::string& level_url);

        /// 记录世界是否成立或启用。
        bool                      m_is_world_loaded {false};
        /// 保存当前对象使用的世界。
        std::string               m_current_world_url;
        /// 引用当前流程使用的世界资源。
        std::shared_ptr<WorldRes> m_current_world_resource;

        // all loaded levels, key: level url, vaule: level instance
        /// 引用当前流程使用的m_loaded_levels 数据。
        std::unordered_map<std::string, std::shared_ptr<Level>> m_loaded_levels;
        // active level, currently we just support one active level
        /// 引用当前流程使用的关卡。
        std::weak_ptr<Level> m_current_active_level;

        //debug level
        /// 引用当前流程使用的关卡。
        std::shared_ptr<LevelDebugger> m_level_debugger;
    };
} // namespace Piccolo
