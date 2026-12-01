#pragma once
#include "runtime/core/meta/reflection/reflection.h"


#include <string>
#include <vector>

namespace Piccolo
{
    /// 封装 Component 类型相关的数据和操作。
    class Component;

    REFLECTION_TYPE(ComponentDefinitionRes)
    /// 保存组件所需的配置与运行数据。
    CLASS(ComponentDefinitionRes, Fields)
    {
        REFLECTION_BODY(ComponentDefinitionRes);

    public:
        /// 保存当前对象使用的类型。
        std::string m_type_name;
        /// 保存当前对象使用的组件。
        std::string m_component;
    };

    REFLECTION_TYPE(ObjectDefinitionRes)
    /// 保存对象所需的配置与运行数据。
    CLASS(ObjectDefinitionRes, Fields)
    {
        REFLECTION_BODY(ObjectDefinitionRes);

    public:
        /// 保存当前流程维护的m_components 数据集合。
        std::vector<Reflection::ReflectionPtr<Component>> m_components;
    };

    REFLECTION_TYPE(ObjectInstanceRes)
    /// 保存对象实例所需的配置与运行数据。
    CLASS(ObjectInstanceRes, Fields)
    {
        REFLECTION_BODY(ObjectInstanceRes);

    public:
        /// 保存当前对象使用的m_name 数据。
        std::string              m_name;
        /// 保存当前对象使用的m_definition 数据。
        std::string              m_definition;

        /// 保存当前流程维护的m_instanced_components 数据集合。
        std::vector<Reflection::ReflectionPtr<Component>> m_instanced_components;
    };
} // namespace Piccolo
