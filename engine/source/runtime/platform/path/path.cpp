#include "runtime/platform/path/path.h"

using namespace std;

namespace Piccolo
{
    /// 计算并返回文件相对指定目录的路径。
    const filesystem::path Path::getRelativePath(const filesystem::path& directory,
                                                 const filesystem::path& file_path)
    {
        /// 按词法规则计算目标路径相对基础路径的结果。
        return file_path.lexically_relative(directory);
    }

    /// 把输入路径按目录层级拆分为字符串列表。
    const vector<string> Path::getPathSegments(const filesystem::path& file_path)
    {
        vector<string> segments;
        for (auto iter = file_path.begin(); iter != file_path.end(); ++iter)
        {
            segments.emplace_back(iter->generic_string());
        }
        return segments;
    }

    /// 返回文件。
    const tuple<string, string, string> Path::getFileExtensions(const filesystem::path& file_path)
    {
        return make_tuple(file_path.extension().generic_string(),
                          file_path.stem().extension().generic_string(),
                          file_path.stem().stem().extension().generic_string());
    }

    /// 返回文件。
    const string Path::getFilePureName(const string file_full_name)
    {
        string file_pure_name = file_full_name;
        auto   pos            = file_full_name.find_first_of('.');
        if (pos != string::npos)
        {
            file_pure_name = file_full_name.substr(0, pos);
        }

        return file_pure_name;
    }
} // namespace Piccolo
