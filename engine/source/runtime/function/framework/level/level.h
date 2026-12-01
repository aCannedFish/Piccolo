#pragma once

#include "runtime/function/framework/object/object_id_allocator.h"

#include <memory>
#include <string>
#include <unordered_map>

namespace Piccolo
{
    /// 封装 Character 类型相关的数据和操作。
    class Character;
    /// 封装 GObject 类型相关的数据和操作。
    class GObject;
    /// 保存对象实例所需的配置与运行数据。
    class ObjectInstanceRes;
    /// 封装 PhysicsScene 类型相关的数据和操作。
    class PhysicsScene;

    using LevelObjectsMap = std::unordered_map<GObjectID, std::shared_ptr<GObject>>;

    /// The main class to manage all game objects
    /// 封装 Level 类型相关的数据和操作。
    class Level
    {
    public:
        /// 释放 Level 实例所需的状态。
        virtual ~Level(){};

        /// 加载当前对象。
        bool load(const std::string& level_res_url);
        /// 卸载当前对象。
        void unload();

        /// 保存当前对象。
        bool save();

        /// 更新当前对象。
        void tick(float delta_time);

        /// 返回关卡。
        const std::string& getLevelResUrl() const { return m_level_res_url; }

        /// 返回all_gobjects 数据。
        const LevelObjectsMap& getAllGObjects() const { return m_gobjects; }

        /// 返回gobject_by_id 数据。
        std::weak_ptr<GObject>   getGObjectByID(GObjectID go_id) const;
        /// 返回current_active_character 数据。
        std::weak_ptr<Character> getCurrentActiveCharacter() const { return m_current_active_character; }

        /// 创建对象。
        GObjectID createObject(const ObjectInstanceRes& object_instance_res);
        /// 删除gobject_by_id 数据。
        void      deleteGObjectByID(GObjectID go_id);

        /// 返回物理场景。
        std::weak_ptr<PhysicsScene> getPhysicsScene() const { return m_physics_scene; }

    protected:
        /// 清理当前对象。
        void clear();

        /// 记录m_is_loaded 数据是否成立或启用。
        bool        m_is_loaded {false};
        /// 保存当前对象使用的关卡。
        std::string m_level_res_url;

        // all game objects in this level, key: object id, value: object instance
        /// 保存当前对象使用的m_gobjects 数据。
        LevelObjectsMap m_gobjects;

        /// 引用当前流程使用的m_current_active_character 数据。
        std::shared_ptr<Character> m_current_active_character;

        /// 引用当前流程使用的物理场景。
        std::weak_ptr<PhysicsScene> m_physics_scene;
    };
} // namespace Piccolo
