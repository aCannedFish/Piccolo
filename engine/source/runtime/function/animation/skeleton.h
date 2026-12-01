#pragma once

#include "runtime/resource/res_type/components/animation.h"

#include "runtime/function/animation/node.h"

namespace Piccolo
{
    /// 封装 LegBones 类型相关的数据和操作。
    struct LegBones;
    /// 保存骨架所需的配置与运行数据。
    class SkeletonData;
    /// 保存状态片段所需的配置与运行数据。
    class BlendStateWithClipData;

    // Parent-relative transforms in skeleton order, including the binding pose.
    using LocalPose = std::vector<Transform>;

    // Owns the bind-pose hierarchy and applies weighted local animation offsets.
    /// 封装 Skeleton 类型相关的数据和操作。
    class Skeleton
    {
    private:
        /// 记录m_is_flat 数据是否成立或启用。
        bool  m_is_flat {false};
        /// 保存当前对象使用的m_bone_count 数据。
        int   m_bone_count {0};
        /// 引用当前流程使用的m_bones 数据。
        Bone* m_bones {nullptr};

    public:
        /// 释放 Skeleton 实例所需的状态。
        ~Skeleton();

        /// 构建骨架。
        void            buildSkeleton(const SkeletonData& skeleton_definition);
        /// 应用动画。
        void            applyAnimation(const BlendStateWithClipData& blend_state);
        /// 执行 sampleLocalPose 对应的处理流程。
        LocalPose sampleLocalPose(const BlendStateWithClipData& blend_state) const;
        /// 执行 currentLocalPose 对应的处理流程。
        LocalPose currentLocalPose() const;
        /// 应用local_pose 数据。
        void applyLocalPose(const LocalPose& pose);
        // Aim the thigh and calf at a model-space ankle target, retaining foot orientation.
        /// 执行 solveLeg 对应的处理流程。
        void solveLeg(const LegBones& leg, const Vector3& target);
        /// 执行 outputAnimationResult 对应的处理流程。
        AnimationResult outputAnimationResult();
        /// 重置骨架。
        void            resetSkeleton();
        /// 返回bones 数据。
        const Bone*     getBones() const;
        /// 返回bones_count 数据。
        int32_t         getBonesCount() const;
    };
} // namespace Piccolo
