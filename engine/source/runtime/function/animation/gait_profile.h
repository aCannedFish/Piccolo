#pragma once

#include "runtime/function/animation/skeleton.h"

#include <array>

namespace Piccolo
{
    // Model-space joints used for contact detection, phase matching and leg IK.
    struct LegBones
    {
        int thigh {-1};
        int calf {-1};
        int ankle {-1};
        int toe {-1};
    };

    struct BipedRig
    {
        int                     pelvis {-1};
        std::array<LegBones, 2> legs;
        bool                    resolve(const Skeleton& skeleton);
    };

    struct FootFrame
    {
        Vector3                pelvis;
        std::array<Vector3, 2> ankles;
        std::array<Vector3, 2> toes;
        std::array<bool, 2>    planted {};
    };

    // A clip's evenly spaced foot samples are derived once from the original animation.
    struct GaitProfile
    {
        std::vector<FootFrame> frames;
        std::array<float, 2>   touchdown {};
        float                  cycle_distance {0.f};
        bool                   has_cycle {false};

        void             build(Skeleton& scratch, const BipedRig& rig, BlendStateWithClipData& clip, bool gait_cycle);
        float            clipPhase(float gait_phase) const;
        float            gaitPhase(float clip_phase) const;
        float            closestEntry(const FootFrame& current, float last_phase) const;
        const FootFrame& frameAt(float phase) const;
    };

    FootFrame measureFeet(const Skeleton& skeleton, const BipedRig& rig);
} // namespace Piccolo
