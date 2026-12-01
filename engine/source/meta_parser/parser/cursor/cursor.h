#pragma once

#include "cursor_type.h"

/// 封装 Cursor 类型相关的数据和操作。
class Cursor
{
public:
    typedef std::vector<Cursor> List;
    
    typedef CXCursorVisitor Visitor;

    /// 构造 Cursor 实例所需的状态。
    Cursor(const CXCursor& handle);

    /// 返回kind 数据。
    CXCursorKind getKind(void) const;

    /// 返回spelling 数据。
    std::string getSpelling(void) const;
    /// 返回display_name 数据。
    std::string getDisplayName(void) const;

    /// 返回文件。
    std::string getSourceFile(void) const;

    /// 检查definition 数据。
    bool isDefinition(void) const;

    /// 返回类型。
    CursorType getType(void) const;

    /// 返回children 数据。
    List getChildren(void) const;
    /// 遍历children 数据。
    void visitChildren(Visitor visitor, void* data = nullptr);

private:
    /// 保存原生句柄。
    CXCursor m_handle;
};