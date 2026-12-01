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
        /// 保存动画骨骼映射集合。
        std::vector<std::string> convert;
    };

    REFLECTION_TYPE(AnimationChannel)
    /// 封装 AnimationChannel 类型相关的数据和操作。
    CLASS(AnimationChannel, Fields)
    {
        REFLECTION_BODY(AnimationChannel);

    public:
        /// 保存名称。
        std::string             name;
        /// 保存位置集合。
        std::vector<Vector3>    position_keys;
        /// 保存旋转集合。
        std::vector<Quaternion> rotation_keys;
        /// 保存关键帧集合。
        std::vector<Vector3>    scaling_keys;
    };

    REFLECTION_TYPE(AnimationClip)
    /// 封装 AnimationClip 类型相关的数据和操作。
    CLASS(AnimationClip, Fields)
    {
        REFLECTION_BODY(AnimationClip);

    public:
        /// 保存帧。
        int                           total_frame {0};
        /// 保存节点。
        int                           node_count {0};
        /// 保存节点集合。
        std::vector<AnimationChannel> node_channels;
    };

    REFLECTION_TYPE(AnimationAsset)
    /// 封装 AnimationAsset 类型相关的数据和操作。
    CLASS(AnimationAsset, Fields)
    {
        REFLECTION_BODY(AnimationAsset);

    public:
        /// 保存节点映射表。
        AnimNodeMap   node_map;
        /// 保存片段。
        AnimationClip clip_data;
        /// 保存骨架文件。
        std::string   skeleton_file_path;
    };

} // namespace Piccolo