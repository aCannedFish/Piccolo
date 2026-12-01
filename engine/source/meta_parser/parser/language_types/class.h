#pragma once

#include "type_info.h"

#include "field.h"
#include "method.h"

/// 保存一个直接基类的完整类型名称。
struct BaseClass
{
    /// 构造 BaseClass 实例所需的状态。
    BaseClass(const Cursor& cursor);

    /// 保存当前对象使用的name 数据。
    std::string name;
};

/// 保存 libclang 解析出的反射类、基类、字段、方法和显示名称。
class Class : public TypeInfo
{
    // to access m_qualifiedName
    friend class Field;
    friend class Method;
    friend class MetaParser;

public:
    /// 构造 Class 实例所需的状态。
    Class(const Cursor& cursor, const Namespace& current_namespace);

    /// 检查类型元数据是否允许为该类生成代码。
    virtual bool shouldCompile(void) const;

    /// 检查类标签是否要求生成字段反射。
    bool shouldCompileFields(void) const;
    /// 检查类标签是否要求生成方法反射。
    bool shouldCompileMethods(void) const;

    template<typename T>
    using SharedPtrVector = std::vector<std::shared_ptr<T>>;

    /// 返回去除命名空间后的类名。
    std::string getClassName(void);

    /// 保存直接基类列表。
    SharedPtrVector<BaseClass> m_base_classes;

public:
    /// 保存 libclang 返回的简单类名。
    std::string m_name;

    /// 保存包含命名空间的完整类名。
    std::string m_qualified_name;

    /// 保存类中声明的字段信息。
    SharedPtrVector<Field> m_fields;
    /// 保存类中声明的方法信息。
    SharedPtrVector<Method> m_methods;

    /// 保存编辑器和模板使用的显示名称。
    std::string m_display_name;

    /// 检查当前 Cursor 是否具有可访问的声明位置和可见性。
    bool isAccessible(void) const;
};
