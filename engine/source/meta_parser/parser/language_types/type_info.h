#pragma once
#include "common/namespace.h"

#include "cursor/cursor.h"

#include "meta/meta_info.h"
#include "parser/parser.h"

/// 保存类型所需的配置与运行数据。
class TypeInfo
{
public:
    /// 构造 TypeInfo 实例所需的状态。
    TypeInfo(const Cursor& cursor, const Namespace& current_namespace);
    /// 释放 TypeInfo 实例所需的状态。
    virtual ~TypeInfo(void) {}

    /// 返回元数据。
    const MetaInfo& getMetaData(void) const;

    /// 返回文件。
    std::string getSourceFile(void) const;

    /// 返回current_namespace 数据。
    Namespace getCurrentNamespace() const;

    /// 返回curosr 数据。
    Cursor& getCurosr();

protected:
    /// 保存元数据。
    MetaInfo m_meta_data;

    /// 标记启用状态是否启用。
    bool m_enabled;

    /// 保存别名中文名。
    std::string m_alias_cn;

    /// 保存命名空间。
    Namespace m_namespace;

private:
    // cursor that represents the root of this language type
    /// 保存根目录Cursor。
    Cursor m_root_cursor;
};