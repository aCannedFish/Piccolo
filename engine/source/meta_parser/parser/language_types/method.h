#pragma once

#include "type_info.h"

/// 封装 Class 类型相关的数据和操作。
class Class;

/// 封装 Method 类型相关的数据和操作。
class Method : public TypeInfo
{

public:
    /// 构造 Method 实例所需的状态。
    Method(const Cursor& cursor, const Namespace& current_namespace, Class* parent = nullptr);

    /// 释放 Method 实例所需的状态。
    virtual ~Method(void) {}

    /// 检查是否需要compile 数据。
    bool shouldCompile(void) const;

public:

    /// 持有父节点的引用或句柄。
    Class* m_parent;

    /// 保存名称。
    std::string m_name;

    /// 检查accessible 数据。
    bool isAccessible(void) const;
};