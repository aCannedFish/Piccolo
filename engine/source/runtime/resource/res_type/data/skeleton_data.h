#pragma once
#include "runtime/core/math/transform.h"
#include "runtime/core/meta/reflection/reflection.h"

#include <string>
#include <vector>
namespace Piccolo
{

    REFLECTION_TYPE(RawBone)
    /// 封装 RawBone 类型相关的数据和操作。
    CLASS(RawBone, Fields)
    {
        REFLECTION_BODY(RawBone);

    public:
        /// 保存当前对象使用的name 数据。
        std::string name;
        /// 保存当前对象使用的索引。
        int         index {0};
        /// 保存当前对象使用的binding_pose 数据。
        Transform   binding_pose;
        /// 保存当前对象使用的tpose_matrix 数据。
        Matrix4x4_  tpose_matrix;
        /// 保存当前对象使用的索引。
        int         parent_index {-1};
    };

    REFLECTION_TYPE(SkeletonData)
    /// 保存骨架所需的配置与运行数据。
    CLASS(SkeletonData, Fields)
    {
        REFLECTION_BODY(SkeletonData);

    public:
        /// 保存当前流程维护的映射表集合。
        std::vector<RawBone> bones_map;
        bool                 is_flat = false; //"bone.index" equals index in bones_map
        /// 保存当前对象使用的索引。
        int                  root_index;
        bool in_topological_order = false; // TODO: if not in topological order, we need to topology sort in skeleton
                                           // build process
    };

} // namespace Piccolo
