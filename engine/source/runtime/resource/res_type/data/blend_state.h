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
        /// 保存混合权重集合。
        std::vector<float> blend_weight;
    };

    REFLECTION_TYPE(BlendStateWithClipData)
    /// 保存状态片段所需的配置与运行数据。
    CLASS(BlendStateWithClipData, Fields)
    {
        REFLECTION_BODY(BlendStateWithClipData);

    public:
        /// 保存片段。
        int                          clip_count {0};
        /// 保存片段集合。
        std::vector<AnimationClip>   blend_clip;
        /// 保存映射表集合。
        std::vector<AnimSkelMap>     blend_anim_skel_map;
        /// 保存混合权重集合。
        std::vector<BoneBlendWeight> blend_weight;
        /// 保存混合比例集合。
        std::vector<float>           blend_ratio;
    };

    REFLECTION_TYPE(BlendState)
    /// 封装 BlendState 类型相关的数据和操作。
    CLASS(BlendState, Fields)
    {
        REFLECTION_BODY(BlendState);

    public:
        /// 保存片段。
        int                      clip_count {0};
        /// 保存片段文件集合。
        std::vector<std::string> blend_clip_file_path;
        /// 保存片段文件集合。
        std::vector<float>       blend_clip_file_length;
        /// 保存映射表集合。
        std::vector<std::string> blend_anim_skel_map_path;
        /// 保存混合权重集合。
        std::vector<float>       blend_weight;
        /// 保存文件集合。
        std::vector<std::string> blend_mask_file_path;
        /// 保存混合比例集合。
        std::vector<float>       blend_ratio;
    };

} // namespace Piccolo
