#pragma once

#include "runtime/resource/res_type/data/animation_clip.h"
#include "runtime/resource/res_type/data/animation_skeleton_node_map.h"
#include "runtime/resource/res_type/data/blend_state.h"
#include "runtime/resource/res_type/data/skeleton_data.h"
#include "runtime/resource/res_type/data/skeleton_mask.h"

#include <map>
#include <memory>
#include <string>

namespace Piccolo
{
    // Caches animation resources and resolves masked weights for each skeleton bone.
    /// 管理动画的生命周期、缓存与访问入口。
    class AnimationManager
    {
    private:
        /// 引用当前流程使用的骨架。
        static std::map<std::string, std::shared_ptr<SkeletonData>>  m_skeleton_definition_cache;
        /// 引用当前流程使用的动画。
        static std::map<std::string, std::shared_ptr<AnimationClip>> m_animation_data_cache;
        /// 引用当前流程使用的动画骨架映射表。
        static std::map<std::string, std::shared_ptr<AnimSkelMap>>   m_animation_skeleton_map_cache;
        /// 引用当前流程使用的骨架。
        static std::map<std::string, std::shared_ptr<BoneBlendMask>> m_skeleton_mask_cache;

    public:
        /// 尝试处理骨架。
        static std::shared_ptr<SkeletonData>  tryLoadSkeleton(std::string file_path);
        /// 尝试处理动画。
        static std::shared_ptr<AnimationClip> tryLoadAnimation(std::string file_path);
        /// 尝试处理动画骨架映射表。
        static std::shared_ptr<AnimSkelMap>   tryLoadAnimationSkeletonMap(std::string file_path);
        /// 尝试处理骨架。
        static std::shared_ptr<BoneBlendMask> tryLoadSkeletonMask(std::string file_path);
        /// 返回状态片段。
        static BlendStateWithClipData         getBlendStateWithClipData(const BlendState& blend_state);

        /// 构造 AnimationManager 实例所需的状态。
        AnimationManager() = default;
    };

} // namespace Piccolo
