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

    /// 执行 shouldCompile 对应的处理流程。
    bool shouldCompile(void) const;

public:

    /// 引用当前流程使用的m_parent 数据。
    Class* m_parent;

    /// 保存当前对象使用的m_name 数据。
    std::string m_name;

    /// 检查accessible 数据。
    bool isAccessible(void) const;
};