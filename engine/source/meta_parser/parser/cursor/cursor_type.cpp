#include "common/precompiled.h"

#include "cursor.h"
#include "cursor_type.h"

/// 构造 CursorType 实例所需的状态。
CursorType::CursorType(const CXType& handle) : m_handle(handle) {}

/// 返回display_name 数据。
std::string CursorType::GetDisplayName(void) const
{
    std::string display_name;

    Utils::toString(clang_getTypeSpelling(m_handle), display_name);

    return display_name;
}

/// 返回argument_count 数据。
int CursorType::GetArgumentCount(void) const { return clang_getNumArgTypes(m_handle); }

/// 返回argument 数据。
CursorType CursorType::GetArgument(unsigned index) const { return clang_getArgType(m_handle, index); }

/// 返回类型。
CursorType CursorType::GetCanonicalType(void) const { return clang_getCanonicalType(m_handle); }

/// 返回declaration 数据。
Cursor CursorType::GetDeclaration(void) const { return clang_getTypeDeclaration(m_handle); }

/// 返回kind 数据。
CXTypeKind CursorType::GetKind(void) const { return m_handle.kind; }

/// 检查const 数据。
bool CursorType::IsConst(void) const { return clang_isConstQualifiedType(m_handle) ? true : false; }