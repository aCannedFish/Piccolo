#pragma once

#include "runtime/resource/res_type/components/animation.h"

#include "runtime/function/animation/node.h"

namespace Piccolo
{
    struct LegBones;
    class SkeletonData;
    class BlendStateWithClipData;

    // Parent-relative transforms in skeleton order, including the binding pose.
    using LocalPose = std::vector<Transform>;

    // Owns the bind-pose hierarchy and applies weighted local animation offsets.
    class Skeleton
    {
    private:
        bool  m_is_flat {false};
        int   m_bone_count {0};
        Bone* m_bones {nullptr};

    public:
        ~Skeleton();

        void            buildSkeleton(const SkeletonData& skeleton_definition);
        void            applyAnimation(const BlendStateWithClipData& blend_state);
        LocalPose sampleLocalPose(const BlendStateWithClipData& blend_state) const;
        LocalPose currentLocalPose() const;
        void applyLocalPose(const LocalPose& pose);
        // Aim the thigh and calf at a model-space ankle target, retaining foot orientation.
        void solveLeg(const LegBones& leg, const Vector3& target);
        AnimationResult outputAnimationResult();
        void            resetSkeleton();
        const Bone*     getBones() const;
        int32_t         getBonesCount() const;
    };
} // namespace Piccolo
