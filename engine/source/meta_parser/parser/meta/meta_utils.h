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

    /// 格式化qualified_name 数据。
    std::string formatQualifiedName(std::string& source_string);

    /// 生成relative_path 数据。
    fs::path makeRelativePath(const fs::path& from, const fs::path& to);

    /// 记录不可恢复错误并终止当前解析流程。
    void fatalError(const std::string& error);

    template<typename A, typename B>
    /// 比较两个迭代器区间的元素是否逐项相等。
    bool rangeEqual(A startA, A endA, B startB, B endB);

    /// 拆分当前对象。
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

    /// 替换当前对象。
    std::string replace(std::string& source_string, std::string sub_string, const std::string new_string);

    /// 替换当前对象。
    std::string replace(std::string& source_string, char taget_char, const char new_char);

    /// 转换upper 数据。
    std::string toUpper(std::string& source_string);

    /// 连接当前对象。
    std::string join(std::vector<std::string> context_list, std::string separator);

    /// 移除当前对象。
    std::string trim(std::string& source_string, const std::string trim_chars);

    /// 加载文件。
    std::string loadFile(std::string path);

    /// 保存文件。
    void saveFile(const std::string& outpu_string, const std::string& output_file);

    /// 替换all 数据。
    void replaceAll(std::string& resource_str, std::string sub_str, std::string new_str);

    /// 格式化字符串。
    unsigned long formatPathString(const std::string& path_string, std::string& out_string);

    /// 转换name_to_upper_camel_case 数据。
    std::string convertNameToUpperCamelCase(const std::string& name, std::string pat);

} // namespace Utils

#include "meta_utils.hpp"
