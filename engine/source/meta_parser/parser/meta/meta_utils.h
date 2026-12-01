#pragma once

#include "common/namespace.h"
#include "cursor/cursor.h"

namespace Utils
{

    /// 转换字符串。
    void toString(const CXString& str, std::string& output);

    /// 返回qualified_name 数据。
    std::string getQualifiedName(const CursorType& type);

    /// 返回qualified_name 数据。
    std::string getQualifiedName(const std::string& display_name, const Namespace& current_namespace);

    /// 返回qualified_name 数据。
    std::string getQualifiedName(const Cursor& cursor, const Namespace& current_namespace);

    /// 执行 formatQualifiedName 对应的处理流程。
    std::string formatQualifiedName(std::string& source_string);

    /// 生成relative_path 数据。
    fs::path makeRelativePath(const fs::path& from, const fs::path& to);

    /// 执行 fatalError 对应的处理流程。
    void fatalError(const std::string& error);

    template<typename A, typename B>
    /// 执行 rangeEqual 对应的处理流程。
    bool rangeEqual(A startA, A endA, B startB, B endB);

    /// 执行 split 对应的处理流程。
    std::vector<std::string> split(std::string input, std::string pat);

    /// 返回文件。
    std::string getFileName(std::string path);

    /// 返回name_without_first_m 数据。
    std::string getNameWithoutFirstM(std::string& name);

    /// 返回类型。
    std::string getTypeNameWithoutNamespace(const CursorType& type);

    /// 返回name_without_container 数据。
    std::string getNameWithoutContainer(std::string name);

    /// 返回字符串。
    std::string getStringWithoutQuot(std::string input);

    /// 执行 replace 对应的处理流程。
    std::string replace(std::string& source_string, std::string sub_string, const std::string new_string);

    /// 执行 replace 对应的处理流程。
    std::string replace(std::string& source_string, char taget_char, const char new_char);

    /// 转换upper 数据。
    std::string toUpper(std::string& source_string);

    /// 执行 join 对应的处理流程。
    std::string join(std::vector<std::string> context_list, std::string separator);

    /// 执行 trim 对应的处理流程。
    std::string trim(std::string& source_string, const std::string trim_chars);

    /// 加载文件。
    std::string loadFile(std::string path);

    /// 保存文件。
    void saveFile(const std::string& outpu_string, const std::string& output_file);

    /// 执行 replaceAll 对应的处理流程。
    void replaceAll(std::string& resource_str, std::string sub_str, std::string new_str);

    /// 执行 formatPathString 对应的处理流程。
    unsigned long formatPathString(const std::string& path_string, std::string& out_string);

    /// 执行 convertNameToUpperCamelCase 对应的处理流程。
    std::string convertNameToUpperCamelCase(const std::string& name, std::string pat);

} // namespace Utils

#include "meta_utils.hpp"
