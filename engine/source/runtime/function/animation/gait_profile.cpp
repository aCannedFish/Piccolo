#include "runtime/function/animation/gait_profile.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace Piccolo
{
    namespace
    {
        /// 执行 wrapPhase 对应的处理流程。
        float wrapPhase(float phase) { return phase - std::floor(phase); }

        /// 查找bone 数据。
        int findBone(const Skeleton& skeleton, const std::string& name)
        {
            for (int i = 0; i < skeleton.getBonesCount(); ++i)
            {
                if (skeleton.getBones()[i].getName() == name)
                {
                    return i;
                }
            }
            return -1;
        }
    } // namespace

    /// 执行 resolve 对应的处理流程。
    bool BipedRig::resolve(const Skeleton& skeleton)
    {
        pelvis = findBone(skeleton, "biped Pelvis");
        for (int side = 0; side < 2; ++side)
        {
            const std::string prefix = side == 0 ? "biped L " : "biped R ";
            auto&             leg    = legs[side];
            leg.thigh                = findBone(skeleton, prefix + "Thigh");
            leg.calf                 = findBone(skeleton, prefix + "Calf");
            leg.ankle                = findBone(skeleton, prefix + "Foot");
            leg.toe                  = findBone(skeleton, prefix + "Toe0");
            if (leg.thigh < 0 || leg.calf < 0 || leg.ankle < 0 || leg.toe < 0)
            {
                return false;
            }
            const Bone* bones = skeleton.getBones();
            if (bones[leg.calf].getParent() != &bones[leg.thigh] || bones[leg.ankle].getParent() != &bones[leg.calf])
            {
                return false;
            }
        }
        return pelvis >= 0;
    }

    /// 执行 measureFeet 对应的处理流程。
    FootFrame measureFeet(const Skeleton& skeleton, const BipedRig& rig)
    {
        FootFrame   frame;
        const Bone* bones = skeleton.getBones();
        frame.pelvis      = bones[rig.pelvis]._getDerivedPosition();
        for (int side = 0; side < 2; ++side)
        {
            frame.ankles[side] = bones[rig.legs[side].ankle]._getDerivedPosition();
            frame.toes[side]   = bones[rig.legs[side].toe]._getDerivedPosition();
        }
        return frame;
    }

    /// 构建当前对象。
    void GaitProfile::build(Skeleton& scratch, const BipedRig& rig, BlendStateWithClipData& clip, bool gait_cycle)
    {
        const int count = clip.blend_clip.front().total_frame;
        if (count < 2)
        {
            return;
        }
        frames.resize(count);
        for (int i = 0; i < count; ++i)
        {
            clip.blend_ratio.front() = static_cast<float>(i) / (count - 1);
            scratch.applyAnimation(clip);
            frames[i] = measureFeet(scratch, rig);
        }

        float travel      = 0.f;
        int   intervals   = 0;
        int   marked_feet = 0;
        for (int side = 0; side < 2; ++side)
        {
            float ankle_floor = frames.front().ankles[side].z;
            float toe_floor   = frames.front().toes[side].z;
            for (const auto& frame : frames)
            {
                ankle_floor = std::min(ankle_floor, frame.ankles[side].z);
                toe_floor   = std::min(toe_floor, frame.toes[side].z);
            }
            for (auto& frame : frames)
            {
                frame.planted[side] =
                    frame.toes[side].z <= toe_floor + 0.035f && frame.ankles[side].z <= ankle_floor + 0.055f;
            }
            if (gait_cycle)
            {
                // 摆动脚也可能贴近地面。真正的前进支撑阶段中，脚踝会在模型空间沿 +Y 后移。
                const int period = count - 1;
                for (int i = 0; i < period; ++i)
                {
                    const float before      = frames[(i + period - 1) % period].ankles[side].y;
                    const float after       = frames[(i + 1) % period].ankles[side].y;
                    frames[i].planted[side] = frames[i].planted[side] && after > before;
                }
                frames.back().planted[side] = frames.front().planted[side];
            }
            // 片段末帧与首帧重复，查找循环接触边界时不重复统计末帧。
            for (int i = 0; i < count - 1; ++i)
            {
                const int previous = (i + count - 2) % (count - 1);
                if (frames[i].planted[side] && !frames[previous].planted[side])
                {
                    touchdown[side] = static_cast<float>(i) / (count - 1);
                    ++marked_feet;
                    break;
                }
            }
            for (int i = 1; i < count; ++i)
            {
                if (frames[i - 1].planted[side] && frames[i].planted[side])
                {
                    // 角色前轴为 -Y，因此支撑脚在片段内沿 +Y 运动。
                    travel += frames[i].ankles[side].y - frames[i - 1].ankles[side].y;
                    ++intervals;
                }
            }
        }
        const float separation = wrapPhase(touchdown[1] - touchdown[0]);
        if (intervals > 0)
        {
            cycle_distance = travel * (count - 1) / intervals;
        }
        has_cycle = marked_feet == 2 && separation > 0.1f && separation < 0.9f && cycle_distance > 0.05f;
    }

    /// 执行 clipPhase 对应的处理流程。
    float GaitProfile::clipPhase(float gait_phase) const
    {
        const float split = wrapPhase(touchdown[1] - touchdown[0]);
        const float t     = wrapPhase(gait_phase);
        if (t < 0.5f)
        {
            return wrapPhase(touchdown[0] + 2.f * t * split);
        }
        return wrapPhase(touchdown[1] + (2.f * t - 1.f) * (1.f - split));
    }

    /// 执行 gaitPhase 对应的处理流程。
    float GaitProfile::gaitPhase(float clip_phase) const
    {
        const float split = wrapPhase(touchdown[1] - touchdown[0]);
        const float t     = wrapPhase(clip_phase - touchdown[0]);
        if (t < split)
        {
            return 0.5f * t / split;
        }
        return 0.5f + 0.5f * (t - split) / (1.f - split);
    }

    /// 执行 frameAt 对应的处理流程。
    const FootFrame& GaitProfile::frameAt(float phase) const
    {
        const size_t index = static_cast<size_t>(std::round(std::clamp(phase, 0.f, 1.f) * (frames.size() - 1)));
        return frames[index];
    }

    /// 执行 closestEntry 对应的处理流程。
    float GaitProfile::closestEntry(const FootFrame& current, float last_phase) const
    {
        float  best_cost = std::numeric_limits<float>::max();
        size_t best      = 0;
        for (size_t i = 0; i <= static_cast<size_t>(last_phase * (frames.size() - 1)); ++i)
        {
            const auto& candidate = frames[i];
            float       cost      = (candidate.pelvis - current.pelvis).squaredLength();
            for (int side = 0; side < 2; ++side)
            {
                cost += (candidate.ankles[side] - current.ankles[side]).squaredLength();
                cost += (candidate.toes[side] - current.toes[side]).squaredLength();
                if (candidate.planted[side] != current.planted[side])
                {
                    cost += 0.08f;
                }
            }
            if (cost < best_cost)
            {
                best_cost = cost;
                best      = i;
            }
        }
        return static_cast<float>(best) / (frames.size() - 1);
    }
} // namespace Piccolo
