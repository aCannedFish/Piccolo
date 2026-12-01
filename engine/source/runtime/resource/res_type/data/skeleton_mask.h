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
        /// 保存当前对象使用的骨架文件。
        std::string      skeleton_file_path;
        /// 保存当前流程维护的enabled 数据集合。
        std::vector<int> enabled;
    };

} // namespace Piccolo