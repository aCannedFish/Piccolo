#pragma once

#include "type_info.h"

/// 封装 Class 类型相关的数据和操作。
class Class;

/// 封装 Field 类型相关的数据和操作。
class Field : public TypeInfo
{

public:
    /// 构造 Field 实例所需的状态。
    Field(const Cursor& cursor, const Namespace& current_namespace, Class* parent = nullptr);

    /// 释放 Field 实例所需的状态。
    virtual ~Field(void) {}

    /// 执行 shouldCompile 对应的处理流程。
    bool shouldCompile(void) const;

public:
    /// 记录m_is_const 数据是否成立或启用。
    bool m_is_const;

    /// 引用当前流程使用的m_parent 数据。
    Class* m_parent;

    /// 保存当前对象使用的m_name 数据。
    std::string m_name;
    /// 保存当前对象使用的m_display_name 数据。
    std::string m_display_name;
    /// 保存当前对象使用的类型。
    std::string m_type;

    /// 保存当前对象使用的m_default 数据。
    std::string m_default;

    /// 检查accessible 数据。
    bool isAccessible(void) const;
};