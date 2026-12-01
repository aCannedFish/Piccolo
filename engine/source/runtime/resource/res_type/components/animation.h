#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/resource/res_type/data/blend_state.h"

#include <string>
#include <vector>

namespace Piccolo
{

    REFLECTION_TYPE(AnimationResultElement)
    /// 封装 AnimationResultElement 类型相关的数据和操作。
    CLASS(AnimationResultElement, WhiteListFields)
    {
        REFLECTION_BODY(AnimationResultElement);

    public:
        /// 保存当前对象使用的索引。
        int        index;
        /// 保存当前对象使用的变换。
        Matrix4x4_ transform;
    };

    REFLECTION_TYPE(AnimationResult)
    /// 封装 AnimationResult 类型相关的数据和操作。
    CLASS(AnimationResult, Fields)
    {
        REFLECTION_BODY(AnimationResult);

    public:
        /// 保存当前流程维护的节点集合。
        std::vector<AnimationResultElement> node;
    };

    // Associates a named state with clips and optional ordered speed-ratio samples.
    REFLECTION_TYPE(AnimationStateRes)
    /// 保存动画状态所需的配置与运行数据。
    CLASS(AnimationStateRes, Fields)
    {
        REFLECTION_BODY(AnimationStateRes);

    public:
        /// 保存当前对象使用的name 数据。
        std::string name;
        /// 保存当前对象使用的状态。
        BlendState blend_state;
        /// 保存当前流程维护的speed_ratios 数据集合。
        std::vector<float> speed_ratios;
    };

    REFLECTION_TYPE(AnimationComponentRes)
    /// 保存动画组件所需的配置与运行数据。
    CLASS(AnimationComponentRes, Fields)
    {
        REFLECTION_BODY(AnimationComponentRes);

    public:
        /// 保存当前对象使用的骨架文件。
        std::string skeleton_file_path;
        /// 保存当前对象使用的状态。
        BlendState  blend_state;
        /// 记录use_locomotion 数据是否成立或启用。
        bool use_locomotion {false};
        /// 保存当前流程维护的locomotion_states 数据集合。
        std::vector<AnimationStateRes> locomotion_states;
        // animation to skeleton map
        float       frame_position; // 0-1

        META(Disable)
        /// 保存当前对象使用的动画结果。
        AnimationResult animation_result;
    };

} // namespace Piccolo
