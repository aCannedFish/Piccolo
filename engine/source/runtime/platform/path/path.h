#pragma once

#include <filesystem>
#include <string>
#include <tuple>
#include <vector>

namespace Piccolo
{
    /// 提供资源路径的相对化和路径分段工具。
    class Path
    {
    public:
        /// 计算并返回文件相对指定目录的路径。
        static const std::filesystem::path getRelativePath(const std::filesystem::path& directory,
                                                    const std::filesystem::path& file_path) ;

        /// 把输入路径按目录层级拆分为字符串列表。
        static const std::vector<std::string> getPathSegments(const std::filesystem::path& file_path) ;

        static const std::tuple<std::string, std::string, std::string>
        /// 返回文件。
        getFileExtensions(const std::filesystem::path& file_path);

        /// 返回文件。
        static const std::string getFilePureName(const std::string);
    };
} // namespace Piccolo