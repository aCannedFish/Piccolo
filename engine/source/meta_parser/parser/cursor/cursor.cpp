#include "common/precompiled.h"
#include "meta/meta_utils.h"

#include "cursor.h"

/// 构造 Cursor 实例所需的状态。
Cursor::Cursor(const CXCursor& handle) : m_handle(handle) {}

/// 返回kind 数据。
CXCursorKind Cursor::getKind(void) const { return m_handle.kind; }

/// 返回spelling 数据。
std::string Cursor::getSpelling(void) const
{
    std::string spelling;

    Utils::toString(clang_getCursorSpelling(m_handle), spelling);

    return spelling;
}

/// 返回display_name 数据。
std::string Cursor::getDisplayName(void) const
{
    std::string display_name;

    Utils::toString(clang_getCursorDisplayName(m_handle), display_name);

    return display_name;
}

/// 返回文件。
std::string Cursor::getSourceFile(void) const
{
    auto range = clang_Cursor_getSpellingNameRange(m_handle, 0, 0);

    auto start = clang_getRangeStart(range);

    CXFile   file;
    unsigned line, column, offset;

    clang_getFileLocation(start, &file, &line, &column, &offset);

    std::string filename;

    Utils::toString(clang_getFileName(file), filename);

    return filename;
}

/// 检查definition 数据。
bool Cursor::isDefinition(void) const { return clang_isCursorDefinition(m_handle); }

/// 返回类型。
CursorType Cursor::getType(void) const { return clang_getCursorType(m_handle); }

/// 返回children 数据。
Cursor::List Cursor::getChildren(void) const
{
    List children;

    auto visitor = [](CXCursor cursor, CXCursor parent, CXClientData data) {
        auto container = static_cast<List*>(data);

        container->emplace_back(cursor);

        if (cursor.kind == CXCursor_LastPreprocessing)
            return CXChildVisit_Break;

        return CXChildVisit_Continue;
    };

    clang_visitChildren(m_handle, visitor, &children);

    return children;
}

/// 执行 visitChildren 对应的处理流程。
void Cursor::visitChildren(Visitor visitor, void* data) { clang_visitChildren(m_handle, visitor, data); }
