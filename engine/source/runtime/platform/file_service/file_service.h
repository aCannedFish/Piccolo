#pragma once

#include <filesystem>
#include <vector>

namespace Piccolo
{
    /// 组织文件系统的初始化、逐帧更新与清理流程。
    class FileSystem 
    {
    public:
        /// 递归枚举指定目录中的普通文件，并返回路径列表。
        std::vector<std::filesystem::path> getFiles(const std::filesystem::path& directory);
    };
} // namespace Piccolo