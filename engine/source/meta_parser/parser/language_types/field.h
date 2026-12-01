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

    /// 检查是否需要compile 数据。
    bool shouldCompile(void) const;

public:
    /// 标记状态常量标记是否启用。
    bool m_is_const;

    /// 持有父节点的引用或句柄。
    Class* m_parent;

    /// 保存名称。
    std::string m_name;
    /// 保存显示名称名称。
    std::string m_display_name;
    /// 保存类型。
    std::string m_type;

    /// 保存默认值。
    std::string m_default;

    /// 检查accessible 数据。
    bool isAccessible(void) const;
};