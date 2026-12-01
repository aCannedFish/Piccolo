#pragma once
#include "runtime/core/math/transform.h"
#include "runtime/core/meta/reflection/reflection.h"
#include <string>
#include <vector>
namespace Piccolo
{

    REFLECTION_TYPE(AnimNodeMap)
    /// 封装 AnimNodeMap 类型相关的数据和操作。
    CLASS(AnimNodeMap, Fields)
    {
        REFLECTION_BODY(AnimNodeMap);

    public:
        /// 保存当前流程维护的convert 数据集合。
        std::vector<std::string> convert;
    };

    REFLECTION_TYPE(AnimationChannel)
    /// 封装 AnimationChannel 类型相关的数据和操作。
    CLASS(AnimationChannel, Fields)
    {
        REFLECTION_BODY(AnimationChannel);

    public:
        /// 保存当前对象使用的name 数据。
        std::string             name;
        /// 保存当前流程维护的位置集合。
        std::vector<Vector3>    position_keys;
        /// 保存当前流程维护的旋转集合。
        std::vector<Quaternion> rotation_keys;
        /// 保存当前流程维护的scaling_keys 数据集合。
        std::vector<Vector3>    scaling_keys;
    };

    REFLECTION_TYPE(AnimationClip)
    /// 封装 AnimationClip 类型相关的数据和操作。
    CLASS(AnimationClip, Fields)
    {
        REFLECTION_BODY(AnimationClip);

    public:
        /// 保存当前对象使用的帧。
        int                           total_frame {0};
        /// 保存当前对象使用的节点。
        int                           node_count {0};
        /// 保存当前流程维护的节点集合。
        std::vector<AnimationChannel> node_channels;
    };

    REFLECTION_TYPE(AnimationAsset)
    /// 封装 AnimationAsset 类型相关的数据和操作。
    CLASS(AnimationAsset, Fields)
    {
        REFLECTION_BODY(AnimationAsset);

    public:
        /// 保存当前对象使用的节点映射表。
        AnimNodeMap   node_map;
        /// 保存当前对象使用的片段。
        AnimationClip clip_data;
        /// 保存当前对象使用的骨架文件。
        std::string   skeleton_file_path;
    };

} // namespace Piccolo