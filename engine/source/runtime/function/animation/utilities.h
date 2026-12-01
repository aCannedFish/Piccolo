#pragma once

#include <algorithm>
#include <memory>
#include <string>
#include <vector>

namespace Piccolo
{
    /// 封装 Bone 类型相关的数据和操作。
    class Bone;
    /// 封装 RawBone 类型相关的数据和操作。
    class RawBone;
    /// 保存骨架所需的配置与运行数据。
    class SkeletonData;

    template<typename T>
    /// 执行 index 对应的处理流程。
    size_t index(const std::vector<T>& vec, const T& value)
    {
        return std::distance(vec.begin(), std::find(vec.begin(), vec.end(), value));
    }

    template<typename T>
    /// 执行 append_vector 对应的处理流程。
    void append_vector(std::vector<T>& base, const std::vector<T>& addition)
    {
        base.insert(base.end(), addition.begin(), addition.end());
    }

    /// 查找索引。
    Bone*                    find_by_index(Bone* bones, int key, int size, bool is_flat = false);
    /// 查找索引。
    std::shared_ptr<RawBone> find_by_index(std::vector<std::shared_ptr<RawBone>>& bones, int key, bool is_flat = false);
    /// 查找索引。
    int                      find_index_by_name(const SkeletonData& skeleton, const std::string& name);
} // namespace Piccolo