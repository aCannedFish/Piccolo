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
    /// 执行 visitChildren 对应的处理流程。
    void visitChildren(Visitor visitor, void* data = nullptr);

private:
    /// 保存当前对象使用的m_handle 数据。
    CXCursor m_handle;
};