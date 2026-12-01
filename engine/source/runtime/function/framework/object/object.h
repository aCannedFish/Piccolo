#pragma once

#include "runtime/function/framework/component/component.h"
#include "runtime/function/framework/object/object_id_allocator.h"

#include "runtime/resource/res_type/common/object.h"

#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

namespace Piccolo
{
    /// GObject : Game Object base class
    /// 封装 GObject 类型相关的数据和操作。
    class GObject : public std::enable_shared_from_this<GObject>
    {
        typedef std::unordered_set<std::string> TypeNameSet;

    public:
        /// 构造 GObject 实例所需的状态。
        GObject(GObjectID id) : m_id {id} {}
        /// 释放 GObject 实例所需的状态。
        virtual ~GObject();

        /// 更新当前对象。
        virtual void tick(float delta_time);

        /// 加载当前对象。
        bool load(const ObjectInstanceRes& object_instance_res);
        /// 保存当前对象。
        void save(ObjectInstanceRes& out_object_instance_res);

        /// 返回id 数据。
        GObjectID getID() const { return m_id; }

        /// 设置name 数据。
        void               setName(std::string name) { m_name = name; }
        /// 返回name 数据。
        const std::string& getName() const { return m_name; }

        /// 检查是否存在组件。
        bool hasComponent(const std::string& compenent_type_name) const;

        /// 返回components 数据。
        std::vector<Reflection::ReflectionPtr<Component>> getComponents() { return m_components; }

        template<typename TComponent>
        /// 尝试处理组件。
        TComponent* tryGetComponent(const std::string& compenent_type_name)
        {
            for (auto& component : m_components)
            {
                if (component.getTypeName() == compenent_type_name)
                {
                    return static_cast<TComponent*>(component.operator->());
                }
            }

            return nullptr;
        }

        template<typename TComponent>
        /// 尝试处理组件。
        const TComponent* tryGetComponentConst(const std::string& compenent_type_name) const
        {
            for (const auto& component : m_components)
            {
                if (component.getTypeName() == compenent_type_name)
                {
                    return static_cast<const TComponent*>(component.operator->());
                }
            }
            return nullptr;
        }

#define tryGetComponent(COMPONENT_TYPE) tryGetComponent<COMPONENT_TYPE>(#COMPONENT_TYPE)
#define tryGetComponentConst(COMPONENT_TYPE) tryGetComponentConst<const COMPONENT_TYPE>(#COMPONENT_TYPE)

    protected:
        /// 保存当前对象使用的m_id 数据。
        GObjectID   m_id {k_invalid_gobject_id};
        /// 保存当前对象使用的m_name 数据。
        std::string m_name;
        /// 保存当前对象使用的m_definition_url 数据。
        std::string m_definition_url;

        // we have to use the ReflectionPtr due to that the components need to be reflected 
        // in editor, and it's polymorphism
        /// 保存当前流程维护的m_components 数据集合。
        std::vector<Reflection::ReflectionPtr<Component>> m_components;
    };
} // namespace Piccolo
