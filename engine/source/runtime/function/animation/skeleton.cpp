#include "runtime/function/animation/skeleton.h"

#include "runtime/core/math/math.h"
#include "runtime/function/animation/gait_profile.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace Piccolo
{
    /// 释放 Skeleton 实例所需的状态。
    Skeleton::~Skeleton() { delete[] m_bones; }

    /// 重置骨架。
    void Skeleton::resetSkeleton()
    {
        for (size_t i = 0; i < m_bone_count; i++)
            m_bones[i].resetToInitialPose();
    }

    /// 构建骨架。
    void Skeleton::buildSkeleton(const SkeletonData& skeleton_definition)
    {
        m_is_flat = skeleton_definition.is_flat;
        delete[] m_bones;
        m_bones = nullptr;
        m_bone_count = 0;
        if (!m_is_flat || !skeleton_definition.in_topological_order)
        {
            return;
        }
        m_bone_count = skeleton_definition.bones_map.size();
        m_bones      = new Bone[m_bone_count];
        for (size_t i = 0; i < m_bone_count; i++)
        {
            const RawBone bone_definition = skeleton_definition.bones_map[i];
            Bone* parent_bone = nullptr;
            if (bone_definition.parent_index >= 0 && bone_definition.parent_index < static_cast<int>(i))
            {
                parent_bone = &m_bones[bone_definition.parent_index];
            }
            m_bones[i].initialize(std::make_shared<RawBone>(bone_definition), parent_bone);
        }
    }

    namespace
    {
        // 每条轨道独立限制采样帧；缺失轨道使用单位偏移。
        template<typename Value, typename Interpolator>
        /// 执行 sampleTrack 对应的处理流程。
        Value sampleTrack(const std::vector<Value>& keys,
                          float frame,
                          const Value& fallback,
                          Interpolator interpolate)
        {
            if (keys.empty())
            {
                return fallback;
            }
            const float track_frame = std::min(frame, static_cast<float>(keys.size() - 1));
            const size_t lower = static_cast<size_t>(std::floor(track_frame));
            const size_t upper = std::min(lower + 1, keys.size() - 1);
            return interpolate(keys[lower], keys[upper], track_frame - static_cast<float>(lower));
        }
    } // namespace

    /// 应用动画。
    void Skeleton::applyAnimation(const BlendStateWithClipData& blend_state)
    {
        applyLocalPose(sampleLocalPose(blend_state));
    }

    /// 执行 sampleLocalPose 对应的处理流程。
    LocalPose Skeleton::sampleLocalPose(const BlendStateWithClipData& blend_state) const
    {
        std::vector<Vector3> positions(m_bone_count, Vector3::ZERO);
        std::vector<Vector3> scales(m_bone_count, Vector3::ZERO);
        std::vector<Quaternion> rotations(m_bone_count, Quaternion::IDENTITY);
        std::vector<float> total_weights(m_bone_count, 0.f);

        const size_t clip_count = std::min({static_cast<size_t>(std::max(blend_state.clip_count, 0)),
                                           blend_state.blend_clip.size(),
                                           blend_state.blend_ratio.size(),
                                           blend_state.blend_anim_skel_map.size(),
                                           blend_state.blend_weight.size()});
        for (size_t clip_index = 0; clip_index < clip_count; ++clip_index)
        {
            const AnimationClip& clip = blend_state.blend_clip[clip_index];
            if (clip.total_frame <= 0)
            {
                continue;
            }
            const float phase = std::clamp(blend_state.blend_ratio[clip_index], 0.f, 1.f);
            const float frame = phase * static_cast<float>(clip.total_frame - 1);
            const auto& mapping = blend_state.blend_anim_skel_map[clip_index].convert;
            const auto& weights = blend_state.blend_weight[clip_index].blend_weight;
            const size_t channel_count = std::min({static_cast<size_t>(std::max(clip.node_count, 0)),
                                                  clip.node_channels.size(), mapping.size()});
            for (size_t channel_index = 0; channel_index < channel_count; ++channel_index)
            {
                const size_t bone_index = mapping[channel_index];
                if (bone_index >= static_cast<size_t>(m_bone_count) || bone_index >= weights.size())
                {
                    continue;
                }
                const float weight = weights[bone_index];
                if (weight <= 0.f)
                {
                    continue;
                }

                const AnimationChannel& channel = clip.node_channels[channel_index];
                const Vector3 position = sampleTrack(channel.position_keys, frame, Vector3::ZERO, Vector3::lerp);
                const Vector3 scale = sampleTrack(channel.scaling_keys, frame, Vector3::UNIT_SCALE, Vector3::lerp);
                const Quaternion rotation = sampleTrack(
                    channel.rotation_keys, frame, Quaternion::IDENTITY,
                    [](Quaternion from, Quaternion to, float ratio)
                    {
                        // 序列化会产生舍入误差，SLERP 前先归一化以正确计算旋转弧。
                        from.normalise();
                        to.normalise();
                        return Quaternion::sLerp(ratio, from, to, true);
                    });

                // 按资源顺序合并片段，新姿态按其权重占累计权重的比例执行 SLERP。
                const float combined_weight = total_weights[bone_index] + weight;
                if (total_weights[bone_index] == 0.f)
                {
                    rotations[bone_index] = rotation;
                }
                else
                {
                    const float fraction = weight / combined_weight;
                    rotations[bone_index] = Quaternion::sLerp(fraction, rotations[bone_index], rotation, true);
                }
                positions[bone_index] += position * weight;
                scales[bone_index] += scale * weight;
                total_weights[bone_index] = combined_weight;
            }
        }

        LocalPose pose(m_bone_count);
        for (size_t i = 0; i < pose.size(); ++i)
        {
            pose[i] = Transform(m_bones[i].getInitialPosition(), m_bones[i].getInitialOrientation(),
                                m_bones[i].getInitialScale());
            if (total_weights[i] > 0.f)
            {
                pose[i].m_position += positions[i] / total_weights[i];
                pose[i].m_rotation = pose[i].m_rotation * rotations[i];
                pose[i].m_rotation.normalise();
                pose[i].m_scale = pose[i].m_scale * (scales[i] / total_weights[i]);
            }
        }
        return pose;
    }

    /// 执行 currentLocalPose 对应的处理流程。
    LocalPose Skeleton::currentLocalPose() const
    {
        LocalPose pose(m_bone_count);
        for (size_t i = 0; i < pose.size(); ++i)
        {
            pose[i] = Transform(m_bones[i].getPosition(), m_bones[i].getOrientation(), m_bones[i].getScale());
        }
        return pose;
    }

    /// 应用local_pose 数据。
    void Skeleton::applyLocalPose(const LocalPose& pose)
    {
        if (pose.size() != static_cast<size_t>(m_bone_count))
        {
            throw std::invalid_argument("Pose size must match the skeleton.");
        }
        for (size_t i = 0; i < pose.size(); ++i)
        {
            m_bones[i].setPosition(pose[i].m_position);
            m_bones[i].setOrientation(pose[i].m_rotation);
            m_bones[i].setScale(pose[i].m_scale);
            m_bones[i].update();
        }
    }

    namespace
    {
        /// 设置model_orientation 数据。
        void setModelOrientation(Bone& bone, const Quaternion& orientation)
        {
            const Node* parent = bone.getParent();
            bone.setOrientation(parent ? parent->_getDerivedOrientation().inverse() * orientation : orientation);
            bone.update();
        }
    }

    /// 执行 solveLeg 对应的处理流程。
    void Skeleton::solveLeg(const LegBones& leg, const Vector3& target)
    {
        Bone& thigh = m_bones[leg.thigh];
        Bone& calf = m_bones[leg.calf];
        Bone& ankle = m_bones[leg.ankle];
        const Vector3 hip = thigh._getDerivedPosition();
        const Vector3 upper = calf._getDerivedPosition() - hip;
        const Vector3 lower = ankle._getDerivedPosition() - calf._getDerivedPosition();
        const Quaternion foot_rotation = ankle._getDerivedOrientation();
        const float a = upper.length();
        const float b = lower.length();
        const Vector3 reach = target - hip;
        constexpr float epsilon = 0.0001f;
        if (a < epsilon || b < epsilon || reach.length() < epsilon)
        {
            return;
        }

        // 保留原动画的膝盖弯曲平面，并把目标限制在腿完全伸直之前。
        const Vector3 axis = reach.normalisedCopy();
        const Vector3 old_axis = (upper + lower).normalisedCopy();
        Vector3 bend = upper - old_axis * upper.dotProduct(old_axis);
        if (bend.squaredLength() < epsilon * epsilon)
        {
            Vector3 pole = Vector3::NEGATIVE_UNIT_Y;
            if (std::abs(old_axis.dotProduct(pole)) > 0.9f)
            {
                pole = Vector3::UNIT_X;
            }
            bend = pole - old_axis * pole.dotProduct(old_axis);
        }
        bend = old_axis.getRotationTo(axis) * bend.normalisedCopy();
        const float distance = std::clamp(reach.length(), std::abs(a - b) + epsilon, a + b - epsilon);
        const float along = (a * a + distance * distance - b * b) / (2.f * distance);
        const float across = std::sqrt(std::max(0.f, a * a - along * along));
        const Vector3 knee = hip + axis * along + bend * across;
        setModelOrientation(thigh, upper.getRotationTo(knee - hip) * thigh._getDerivedOrientation());
        calf.update();
        ankle.update();
        const Vector3 shin = ankle._getDerivedPosition() - calf._getDerivedPosition();
        const Vector3 goal = hip + axis * distance - calf._getDerivedPosition();
        setModelOrientation(calf, shin.getRotationTo(goal) * calf._getDerivedOrientation());
        setModelOrientation(ankle, foot_rotation);

        // 输出蒙皮矩阵前更新脚趾及腿部之后的全部骨骼派生变换。
        for (int i = leg.thigh + 1; i < m_bone_count; ++i)
        {
            m_bones[i].update();
        }
    }

    /// 执行 outputAnimationResult 对应的处理流程。
    AnimationResult Skeleton::outputAnimationResult()
    {
        AnimationResult animation_result;
        for (size_t i = 0; i < m_bone_count; i++)
        {
            std::shared_ptr<AnimationResultElement> animation_result_element =
                std::make_shared<AnimationResultElement>();
            Bone* bone                      = &m_bones[i];
            animation_result_element->index = bone->getID() + 1;
            Vector3 temp_translation        = bone->_getDerivedPosition();

            // TODO: the unit of the joint matrices is wrong
            Vector3 temp_scale = bone->_getDerivedScale();

            Quaternion temp_rotation = bone->_getDerivedOrientation();

            // auto scale = bone->_getDerivedTScale();
            // scale.x = 1.f / scale.x;
            // scale.y = 1.f / scale.y;
            // scale.z = 1.f / scale.z;

            // auto revTmat = getMatrix(
            //	-bone->_getDerivedTPosition(),
            //	scale,
            //	conjugate( bone->_getDerivedTOrientation())
            //);
            auto objMat =
                Transform(bone->_getDerivedPosition(), bone->_getDerivedOrientation(), bone->_getDerivedScale())
                    .getMatrix();

            auto resMat = objMat * bone->_getInverseTpose();

            animation_result_element->transform = resMat.toMatrix4x4_();

            animation_result.node.push_back(*animation_result_element);
        }
        return animation_result;
    }

    /// 返回bones 数据。
    const Bone* Skeleton::getBones() const
    {
        return m_bones;
    }

    /// 返回bones_count 数据。
    int32_t Skeleton::getBonesCount() const
    {
        return m_bone_count;
    }
} // namespace Piccolo
