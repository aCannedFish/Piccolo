#pragma once

/// 封装 Cursor 类型相关的数据和操作。
class Cursor;

/// 封装 CursorType 类型相关的数据和操作。
class CursorType
{
public:
    /// 构造 CursorType 实例所需的状态。
    CursorType(const CXType& handle);

    /// 返回display_name 数据。
    std::string GetDisplayName(void) const;

    /// 返回argument_count 数据。
    int GetArgumentCount(void) const;

    /// 返回argument 数据。
    CursorType GetArgument(unsigned index) const;

    /// 返回类型。
    CursorType GetCanonicalType(void) const;

    /// 返回declaration 数据。
    Cursor GetDeclaration(void) const;

    /// 返回kind 数据。
    CXTypeKind GetKind(void) const;

    /// 检查const 数据。
    bool IsConst(void) const;

private:
    /// 保存当前对象使用的m_handle 数据。
    CXType m_handle;
};