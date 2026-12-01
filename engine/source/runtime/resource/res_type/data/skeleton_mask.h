#pragma once
#include "runtime/core/meta/reflection/reflection.h"
#include <string>
#include <vector>
namespace Piccolo
{

    REFLECTION_TYPE(BoneBlendMask)
    /// 封装 BoneBlendMask 类型相关的数据和操作。
    CLASS(BoneBlendMask, Fields)
    {
        REFLECTION_BODY(BoneBlendMask);

    public:
        /// 保存骨架文件。
        std::string      skeleton_file_path;
        /// 保存启用状态集合。
        std::vector<int> enabled;
    };

} // namespace Piccolo