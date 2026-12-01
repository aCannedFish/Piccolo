#pragma once
#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/resource/res_type/data/animation_clip.h"
#include "runtime/resource/res_type/data/animation_skeleton_node_map.h"
#include <string>
#include <vector>
namespace Piccolo
{

    REFLECTION_TYPE(BoneBlendWeight)
    /// 封装 BoneBlendWeight 类型相关的数据和操作。
    CLASS(BoneBlendWeight, Fields)
    {
        REFLECTION_BODY(BoneBlendWeight);

    public:
        /// 保存当前流程维护的blend_weight 数据集合。
        std::vector<float> blend_weight;
    };

    REFLECTION_TYPE(BlendStateWithClipData)
    /// 保存状态片段所需的配置与运行数据。
    CLASS(BlendStateWithClipData, Fields)
    {
        REFLECTION_BODY(BlendStateWithClipData);

    public:
        /// 保存当前对象使用的片段。
        int                          clip_count {0};
        /// 保存当前流程维护的片段集合。
        std::vector<AnimationClip>   blend_clip;
        /// 保存当前流程维护的映射表集合。
        std::vector<AnimSkelMap>     blend_anim_skel_map;
        /// 保存当前流程维护的blend_weight 数据集合。
        std::vector<BoneBlendWeight> blend_weight;
        /// 保存当前流程维护的blend_ratio 数据集合。
        std::vector<float>           blend_ratio;
    };

    REFLECTION_TYPE(BlendState)
    /// 封装 BlendState 类型相关的数据和操作。
    CLASS(BlendState, Fields)
    {
        REFLECTION_BODY(BlendState);

    public:
        /// 保存当前对象使用的片段。
        int                      clip_count {0};
        /// 保存当前流程维护的片段文件集合。
        std::vector<std::string> blend_clip_file_path;
        /// 保存当前流程维护的片段文件集合。
        std::vector<float>       blend_clip_file_length;
        /// 保存当前流程维护的映射表集合。
        std::vector<std::string> blend_anim_skel_map_path;
        /// 保存当前流程维护的blend_weight 数据集合。
        std::vector<float>       blend_weight;
        /// 保存当前流程维护的文件集合。
        std::vector<std::string> blend_mask_file_path;
        /// 保存当前流程维护的blend_ratio 数据集合。
        std::vector<float>       blend_ratio;
    };

} // namespace Piccolo
