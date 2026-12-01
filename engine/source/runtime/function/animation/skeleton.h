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
        /// 标记状态扁平骨架标记是否启用。
        bool  m_is_flat {false};
        /// 保存数量。
        int   m_bone_count {0};
        /// 持有骨骼的引用或句柄。
        Bone* m_bones {nullptr};

    public:
        /// 释放 Skeleton 实例所需的状态。
        ~Skeleton();

        /// 构建骨架。
        void            buildSkeleton(const SkeletonData& skeleton_definition);
        /// 应用动画。
        void            applyAnimation(const BlendStateWithClipData& blend_state);
        /// 采样local_pose 数据。
        LocalPose sampleLocalPose(const BlendStateWithClipData& blend_state) const;
        /// 返回骨架当前所有骨骼的父空间局部姿态。
        LocalPose currentLocalPose() const;
        /// 应用local_pose 数据。
        void applyLocalPose(const LocalPose& pose);
        // Aim the thigh and calf at a model-space ankle target, retaining foot orientation.
        /// 求解leg 数据。
        void solveLeg(const LegBones& leg, const Vector3& target);
        /// 输出动画结果。
        AnimationResult outputAnimationResult();
        /// 重置骨架。
        void            resetSkeleton();
        /// 返回bones 数据。
        const Bone*     getBones() const;
        /// 返回bones_count 数据。
        int32_t         getBonesCount() const;
    };
} // namespace Piccolo
