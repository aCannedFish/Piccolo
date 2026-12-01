#include "test_checks.h"

#include "runtime/function/animation/animation_system.h"
#include "runtime/function/animation/skeleton.h"
#include "runtime/function/framework/component/animation/animation_component.h"
#include "runtime/function/global/global_context.h"
#include "runtime/resource/asset_manager/asset_manager.h"
#include "runtime/resource/config_manager/config_manager.h"

#include <iostream>
#include <limits>

using namespace Piccolo;

namespace
{
    // Two bones expose both local blending and parent-to-child propagation.
    /// 生成骨架。
    SkeletonData makeSkeleton()
    {
        SkeletonData data;
        data.is_flat              = true;
        data.in_topological_order = true;
        RawBone root;
        root.index                   = 0;
        root.binding_pose.m_position = Vector3(1.f, 0.f, 0.f);
        RawBone child;
        child.index                   = 1;
        child.parent_index            = 0;
        child.binding_pose.m_position = Vector3(0.f, 1.f, 0.f);
        data.bones_map                = {root, child};
        return data;
    }

    /// 生成片段。
    AnimationClip makeClip(float offset)
    {
        AnimationChannel channel;
        channel.position_keys = {Vector3(offset, 0.f, 0.f)};
        channel.scaling_keys  = {Vector3::UNIT_SCALE};
        channel.rotation_keys = {Quaternion::IDENTITY};
        AnimationClip clip;
        clip.node_count    = 1;
        clip.total_frame   = 1;
        clip.node_channels = {channel};
        return clip;
    }

    /// 生成blend 数据。
    BlendStateWithClipData makeBlend()
    {
        BlendStateWithClipData blend;
        blend.clip_count  = 2;
        blend.blend_clip  = {makeClip(0.f), makeClip(4.f)};
        blend.blend_ratio = {0.f, 0.f};
        AnimSkelMap mapping;
        mapping.convert           = {0};
        blend.blend_anim_skel_map = {mapping, mapping};
        BoneBlendWeight first;
        first.blend_weight = {1.f, 0.f};
        BoneBlendWeight second;
        second.blend_weight = {3.f, 0.f};
        blend.blend_weight  = {first, second};
        return blend;
    }

    /// 验证 WeightedPose 对应的回归场景和边界行为。
    void testWeightedPose()
    {
        Skeleton skeleton;
        skeleton.buildSkeleton(makeSkeleton());
        skeleton.applyAnimation(makeBlend());
        requireNear(skeleton.getBones()[0].getPosition().x, 4.f, "Weighted root position includes bind offset");
        requireNear(skeleton.getBones()[1]._getDerivedPosition().x, 4.f, "Child inherits blended root");
        requireNear(skeleton.getBones()[1]._getDerivedPosition().y, 1.f, "Masked child keeps bind pose");
    }

    /// 验证 RotationAndScale 对应的回归场景和边界行为。
    void testRotationAndScale()
    {
        Skeleton skeleton;
        skeleton.buildSkeleton(makeSkeleton());
        auto blend                            = makeBlend();
        blend.blend_weight[0].blend_weight[0] = 1.f;
        blend.blend_weight[1].blend_weight[0] = 1.f;
        auto& second                          = blend.blend_clip[1].node_channels[0];
        second.scaling_keys[0]                = Vector3(3.f, 3.f, 3.f);
        second.rotation_keys[0]               = Quaternion(Radian(Degree(90.f)), Vector3::UNIT_Z);
        skeleton.applyAnimation(blend);
        const Vector3 direction = skeleton.getBones()[0].getOrientation() * Vector3::UNIT_X;
        requireNear(direction.x, std::sqrt(0.5f), "Rotation blends to 45 degrees");
        requireNear(direction.y, std::sqrt(0.5f), "Rotation takes shortest path");
        requireNear(skeleton.getBones()[0].getScale().x, 2.f, "Scale blends linearly");

        second.rotation_keys[0] = -Quaternion::IDENTITY;
        skeleton.applyAnimation(blend);
        requireNear(std::abs(skeleton.getBones()[0].getOrientation().w), 1.f, "Opposite signs preserve rotation");
    }

    // At a quarter of a 120-degree arc, SLERP turns by 30 degrees.
    // The midpoint alone cannot distinguish spherical and normalized linear interpolation.
    /// 验证 SphericalRotation 对应的回归场景和边界行为。
    void testSphericalRotation()
    {
        Skeleton skeleton;
        skeleton.buildSkeleton(makeSkeleton());
        auto blend = makeBlend();
        const Quaternion end(Radian(Degree(120.f)), Vector3::UNIT_Z);
        blend.clip_count = 1;
        blend.blend_clip[0].total_frame = 2;
        blend.blend_clip[0].node_channels[0].rotation_keys = {Quaternion::IDENTITY, -end};
        blend.blend_ratio[0] = 0.25f;
        skeleton.applyAnimation(blend);
        Vector3 direction = skeleton.getBones()[0].getOrientation() * Vector3::UNIT_X;
        requireNear(direction.y, 0.5f, "Quarter-frame rotation follows the short arc");

        blend.clip_count = 2;
        blend.blend_ratio[0] = 0.f;
        blend.blend_clip[1].node_channels[0].rotation_keys = {-end};
        blend.blend_weight[0].blend_weight[0] = 3.f;
        blend.blend_weight[1].blend_weight[0] = 1.f;
        skeleton.applyAnimation(blend);
        direction = skeleton.getBones()[0].getOrientation() * Vector3::UNIT_X;
        requireNear(direction.y, 0.5f, "A 3:1 blend follows a quarter of the short arc");
    }

    /// 验证 IndependentTracks 对应的回归场景和边界行为。
    void testIndependentTracks()
    {
        Skeleton skeleton;
        skeleton.buildSkeleton(makeSkeleton());
        auto blend           = makeBlend();
        blend.clip_count     = 1;
        blend.blend_ratio[0] = 0.5f;
        auto& clip           = blend.blend_clip[0];
        clip.total_frame     = 3;
        clip.node_count      = 2;
        clip.node_channels[0].position_keys.clear();
        clip.node_channels[0].rotation_keys.clear();
        AnimationChannel child;
        child.position_keys = {Vector3::ZERO, Vector3(0.f, 2.f, 0.f), Vector3(0.f, 4.f, 0.f)};
        clip.node_channels.push_back(child);
        blend.blend_anim_skel_map[0].convert = {0, 1};
        blend.blend_weight[0].blend_weight   = {1.f, 1.f};
        skeleton.applyAnimation(blend);
        requireNear(skeleton.getBones()[0].getPosition().x, 1.f, "Empty position track uses zero offset");
        requireNear(skeleton.getBones()[1].getPosition().y, 3.f, "Short root track does not clamp child time");
        requireNear(skeleton.getBones()[1].getScale().x, 1.f, "Empty scale track uses unit scale");
        blend.blend_ratio[0] = 1.f;
        skeleton.applyAnimation(blend);
        requireNear(skeleton.getBones()[1].getPosition().y, 5.f, "Final frame is sampled exactly");
    }

    /// 验证 ZeroWeightAndInvalidMapping 对应的回归场景和边界行为。
    void testZeroWeightAndInvalidMapping()
    {
        Skeleton skeleton;
        skeleton.buildSkeleton(makeSkeleton());
        auto blend                            = makeBlend();
        blend.blend_weight[0].blend_weight[0] = 0.f;
        blend.blend_weight[1].blend_weight[0] = 0.f;
        skeleton.applyAnimation(blend);
        requireNear(skeleton.getBones()[0].getPosition().x, 1.f, "Zero weights preserve bind pose");
        blend.blend_weight[1].blend_weight[0]   = 1.f;
        blend.blend_anim_skel_map[1].convert[0] = std::numeric_limits<int>::max();
        skeleton.applyAnimation(blend);
        requireNear(skeleton.getBones()[0].getPosition().x, 1.f, "Unmapped nodes are skipped");
        skeleton.applyAnimation(BlendStateWithClipData());
        requireNear(skeleton.getBones()[0].getPosition().x, 1.f, "Empty blend preserves bind pose");
    }

    /// 验证 SkeletonRebuild 对应的回归场景和边界行为。
    void testSkeletonRebuild()
    {
        Skeleton skeleton;
        skeleton.buildSkeleton(makeSkeleton());
        SkeletonData unsupported;
        skeleton.buildSkeleton(unsupported);
        require(skeleton.getBonesCount() == 0 && skeleton.getBones() == nullptr,
                "Rejected skeleton releases old bones");
        skeleton.applyAnimation(makeBlend());
        skeleton.buildSkeleton(makeSkeleton());
        require(skeleton.getBonesCount() == 2, "Skeleton can rebuild after rejection");
    }

    /// 验证 ResourceWeights 对应的回归场景和边界行为。
    void testResourceWeights()
    {
        // Load real shipped data without starting the renderer or the world.
        g_runtime_global_context.m_config_manager = std::make_shared<ConfigManager>();
        g_runtime_global_context.m_asset_manager  = std::make_shared<AssetManager>();
        const std::string prefix                  = "asset/objects/character/player/components/animation/data/";
        BlendState        blend;
        blend.clip_count               = 2;
        const std::string clip         = prefix + "W2_CrouchWalk_Aim_F_Loop_IP.animation_clip.json";
        blend.blend_clip_file_path     = {clip, clip};
        blend.blend_anim_skel_map_path = {prefix + "anim.skeleton_map.json", prefix + "anim.skeleton_map.json"};
        blend.blend_mask_file_path     = {prefix + "anim.skeleton_mask.json", prefix + "anim.skeleton_mask.json"};
        blend.blend_weight             = {1.f, 3.f};
        blend.blend_ratio              = {0.f, 0.f};
        auto result                    = AnimationManager::getBlendStateWithClipData(blend);
        requireNear(result.blend_weight[0].blend_weight[1], 0.25f, "First weight is normalized");
        requireNear(result.blend_weight[1].blend_weight[1], 0.75f, "Second weight is normalized");
        blend.blend_weight = {0.f, 0.f};
        result             = AnimationManager::getBlendStateWithClipData(blend);
        requireNear(result.blend_weight[0].blend_weight[1], 0.f, "Zero total weight does not divide by zero");
    }

    /// 验证 StateTransitions 对应的回归场景和边界行为。
    void testStateTransitions()
    {
        AnimationFSM state;
        auto update = [&](bool moving, bool airborne, bool finished)
        {
            LocomotionMotion motion;
            motion.wants_move = moving;
            motion.horizontal_speed = moving ? 2.f : 0.f;
            motion.airborne = airborne;
            return state.update(motion, finished, finished ? 1.f : 0.f);
        };
        require(!update(false, false, true), "Idle remains idle after its loop");
        update(true, false, false);
        require(std::string(state.getStateName()) == "walk_start", "Movement begins with walk start");
        update(true, true, true);
        require(std::string(state.getStateName()) == "jump_start", "Jump has priority over walk completion");
        update(true, false, false);
        require(std::string(state.getStateName()) == "jump_end", "Early landing interrupts jump start");
        update(false, true, false);
        require(std::string(state.getStateName()) == "jump_start", "A new jump interrupts landing");
        update(false, true, true);
        require(std::string(state.getStateName()) == "jump_loop", "Completed takeoff enters flight loop");
        update(false, false, false);
        update(true, false, true);
        require(std::string(state.getStateName()) == "walk_run", "Moving landing resumes locomotion");
        update(false, false, false);
        require(std::string(state.getStateName()) == "walk_stop", "Stopping plays walk stop");
        update(true, false, false);
        require(std::string(state.getStateName()) == "walk_start", "Movement interrupts walk stop");
        update(false, false, false);
        update(false, false, true);
        require(std::string(state.getStateName()) == "idle", "Completed stop returns to idle");
        LocomotionMotion motion;
        motion.just_landed = true;
        state.update(motion, false, 0.f);
        motion.just_landed = false;
        motion.horizontal_speed = 1.f;
        state.update(motion, false, 0.13f);
        require(state.getState() == AnimationFSM::State::walk_stop, "Landing while braking enters stop before the clip ends");
    }

    // Exposes protected resource data for assertions without changing runtime visibility.
    /// 封装 PlaybackFixture 类型相关的数据和操作。
    class PlaybackFixture : public AnimationComponent
    {
    public:
        /// 加载当前对象。
        void load(const AnimationComponentRes& resource)
        {
            m_animation_res = resource;
            postLoadResource({});
        }

        /// 返回测试夹具持有的动画资源。
        const AnimationComponentRes& resource() const { return m_animation_res; }
        /// 返回测试夹具中应用足部 IK 前的局部姿态。
        const LocalPose& beforeIK() const { return m_last_base_pose; }
        /// 返回测试夹具缓存的走路和跑步步态数据。
        const std::vector<GaitProfile>& gaitCycles() const { return m_profiles.at("walk_run"); }
        /// 返回测试夹具中指定脚是否处于支撑状态。
        bool planted(int side) const { return m_foot_locks[side].planted; }
        /// 返回测试夹具中指定脚的 IK 锁定权重。
        float lockWeight(int side) const { return m_foot_locks[side].weight; }
    };

    /// 加载动画。
    AnimationComponentRes loadPlayerAnimation()
    {
        std::ifstream     input("asset/objects/character/player/player.object.json");
        std::stringstream buffer;
        buffer << input.rdbuf();
        std::string error;
        const Json  player = Json::parse(buffer.str(), error);
        require(error.empty(), "Player JSON parses");
        for (const Json& component : player["components"].array_items())
        {
            if (component["$typeName"].string_value() == "AnimationComponent")
            {
                AnimationComponentRes resource;
                Serializer::read(component["$context"]["animation_res"], resource);
                return resource;
            }
        }
        throw std::runtime_error("Player has no animation component.");
    }

    /// 验证 LocomotionPlayback 对应的回归场景和边界行为。
    void testLocomotionPlayback()
    {
        PlaybackFixture animation;
        animation.load(loadPlayerAnimation());
        animation.updateAnimation(0.1f, 0.f, false, false);
        require(animation.getResult().node.size() == 58, "Idle produces all shipped skeleton matrices");
        animation.updateAnimation(2.f, 1.f, true, false);
        require(std::string(animation.getAnimationStateName()) == "walk_start", "One-shot holds its last frame");
        animation.updateAnimation(0.f, 1.5f, true, false);
        require(std::string(animation.getAnimationStateName()) == "walk_run", "Walk start completes");
        animation.updateAnimation(0.1f, 1.5f, true, false);
        for (const auto& state : animation.resource().locomotion_states)
        {
            if (state.name == "walk_run")
            {
                requireNear(state.blend_state.blend_weight[0], 0.5f, "Midpoint walk weight");
                requireNear(state.blend_state.blend_weight[1], 0.5f, "Midpoint run weight");
                require(state.blend_state.blend_ratio[0] >= 0.f && state.blend_state.blend_ratio[1] < 1.f,
                        "Walk and run sample valid phases");
            }
        }
        animation.updateAnimation(0.7f, 1.5f, true, true);
        animation.updateAnimation(0.f, 1.5f, true, true);
        require(std::string(animation.getAnimationStateName()) == "jump_loop", "Takeoff finishes in the air");
        animation.updateAnimation(4.f, 1.5f, true, true);
        require(std::string(animation.getAnimationStateName()) == "jump_loop", "Flight animation loops");
        animation.updateAnimation(1.f, 0.f, false, false);
        require(std::string(animation.getAnimationStateName()) == "jump_end", "Landing plays the end clip");
        animation.updateAnimation(0.f, 0.f, false, false);
        require(std::string(animation.getAnimationStateName()) == "idle", "Landing completes into idle");
    }

    /// 验证 DistanceClock 对应的回归场景和边界行为。
    void testDistanceClock()
    {
        PlaybackFixture animation;
        animation.load(loadPlayerAnimation());
        LocomotionMotion motion;
        motion.wants_move = true;
        motion.horizontal_speed = 2.f;
        motion.speed_ratio = 1.f;
        animation.updateAnimation(2.f, motion);
        animation.updateAnimation(0.f, motion);
        require(std::string(animation.getAnimationStateName()) == "walk_run", "Fixture reached the gait cycle");
        auto phase = [&]() {
            for (const auto& state : animation.resource().locomotion_states)
            {
                if (state.name == "walk_run")
                {
                    return state.blend_state.blend_ratio[0];
                }
            }
            throw std::runtime_error("Missing walk/run state");
        };
        // The same canonical phase maps to the corresponding footfall in each clip.
        for (const auto& profile : animation.gaitCycles())
        {
            require(profile.has_cycle && profile.cycle_distance > 0.f, "Both source clips have a measured stride");
            requireNear(profile.clipPhase(0.f), profile.touchdown[0], "Left touchdown is the cycle origin");
            requireNear(profile.clipPhase(0.5f), profile.touchdown[1], "Right touchdown is the half-cycle marker");
            requireNear(profile.gaitPhase(profile.clipPhase(0.72f)), 0.72f, "Phase mapping is invertible");
        }
        const float stationary = phase();
        animation.updateAnimation(0.2f, motion);
        requireNear(phase(), stationary, "Blocked movement freezes the stride clock");
        motion.horizontal_distance = 0.08f;
        animation.updateAnimation(0.04f, motion);
        require(std::abs(phase() - stationary) > 0.005f, "Actual travel advances the stride");
    }

    /// 验证 InterruptedTransition 对应的回归场景和边界行为。
    void testInterruptedTransition()
    {
        PlaybackFixture animation;
        animation.load(loadPlayerAnimation());
        animation.updateAnimation(0.2f, 0.f, false, false);
        animation.updateAnimation(0.05f, 1.f, true, false);
        const LocalPose before = animation.getSkeleton().currentLocalPose();
        animation.updateAnimation(0.f, 0.4f, false, false);
        require(std::string(animation.getAnimationStateName()) == "walk_stop", "Releasing during startup begins a stop");
        const LocalPose after = animation.getSkeleton().currentLocalPose();
        for (size_t i = 0; i < before.size(); ++i)
        {
            requireNear((after[i].m_position - before[i].m_position).length(), 0.f, "Interrupted position is continuous");
            requireNear(std::abs(before[i].m_rotation.dot(after[i].m_rotation)), 1.f, "Interrupted rotation is continuous");
        }
    }

    // Measure toe displacement from each contact's first world position on identical source poses.
    // Include the lock fade-in and reach limit in the measurement.
    /// 验证 FootDrift 对应的回归场景和边界行为。
    void testFootDrift(bool landing)
    {
        PlaybackFixture animation;
        const auto resource = loadPlayerAnimation();
        animation.load(resource);
        Skeleton raw;
        raw.buildSkeleton(*AnimationManager::tryLoadSkeleton(resource.skeleton_file_path));
        BipedRig rig;
        require(rig.resolve(raw), "Default robot has both IK chains");
        std::array<bool, 2> tracking {};
        std::array<Vector3, 2> first_raw, first_ik;
        float raw_max = 0.f;
        float ik_max = 0.f;
        int measured = 0;
        Transform model;
        model.m_position = Vector3(2.f, 3.f, 0.f);
        model.m_rotation = Quaternion(Radian(Degree(35.f)), Vector3::UNIT_Z);
        constexpr float dt = 1.f / 60.f;
        for (int frame = 0; frame < 210; ++frame)
        {
            LocomotionMotion motion;
            motion.wants_move = landing || frame < 145;
            motion.airborne = landing && frame >= 110 && frame < 145;
            motion.just_landed = landing && frame == 145;
            motion.horizontal_speed = motion.wants_move ? 4.f : std::max(0.f, 4.f - (frame - 144) * dt * 4.f);
            motion.speed_ratio = motion.horizontal_speed / 2.f;
            motion.horizontal_distance = motion.horizontal_speed * dt;
            model.m_position += model.m_rotation * Vector3::NEGATIVE_UNIT_Y * motion.horizontal_distance;
            animation.updateAnimation(dt, motion, &model);
            if (frame == 140 && landing)
            {
                requireNear(animation.lockWeight(0) + animation.lockWeight(1), 0.f, "Airborne feet release their anchors");
            }
            const bool measure = frame >= 145 && frame < (landing ? 162 : 205);
            if (!measure)
            {
                continue;
            }
            raw.applyLocalPose(animation.beforeIK());
            for (int side = 0; side < 2; ++side)
            {
                if (!animation.planted(side))
                {
                    tracking[side] = false;
                    continue;
                }
                const auto& leg = rig.legs[side];
                const auto* solved = animation.getSkeleton().getBones();
                const auto* original = raw.getBones();
                const auto matrix = model.getMatrix();
                const Vector3 authored = matrix.transformAffine(original[leg.toe]._getDerivedPosition());
                const Vector3 corrected = matrix.transformAffine(solved[leg.toe]._getDerivedPosition());
                requireNear((solved[leg.calf]._getDerivedPosition() - solved[leg.ankle]._getDerivedPosition()).length(),
                            (original[leg.calf]._getDerivedPosition() - original[leg.ankle]._getDerivedPosition()).length(),
                            "IK preserves shin length");
                if (!tracking[side])
                {
                    first_raw[side] = authored;
                    first_ik[side] = corrected;
                    tracking[side] = true;
                    continue;
                }
                Vector3 raw_delta = authored - first_raw[side];
                Vector3 ik_delta = corrected - first_ik[side];
                raw_delta.z = 0.f;
                ik_delta.z = 0.f;
                raw_max = std::max(raw_max, raw_delta.length());
                ik_max = std::max(ik_max, ik_delta.length());
                ++measured;
            }
        }
        std::cout << (landing ? "Running landing" : "Running stop") << ": " << measured
                  << " stance samples, max horizontal toe drift " << raw_max << " -> " << ik_max << " m.\n";
        require(measured >= 3 && raw_max > 0.01f, "Motion contains a measurable stance interval");
        require(ik_max < 0.5f * raw_max, "Foot locking halves peak drift for the shipped forward gait");
        const float drift_tolerance = landing ? 0.03f : 0.06f;
        require(ik_max < drift_tolerance, "Support-foot drift remains within the reference scenario tolerance");
    }

    /// 验证 DiagonalGait 对应的回归场景和边界行为。
    void testDiagonalGait()
    {
        PlaybackFixture robot;
        robot.load(loadPlayerAnimation());
        Transform actor;
        actor.m_rotation = Quaternion(Radian(Degree(30.f)), Vector3::UNIT_Z);
        constexpr float dt = 1.f / 60.f;
        BipedRig rig;
        require(rig.resolve(robot.getSkeleton()), "Player has both legs");
        for (const float lateral : {1.f, -1.f})
        {
            const Vector3 heading = actor.m_rotation * Vector3(lateral, -1.f, 0.f).normalisedCopy();
            LocomotionMotion motion;
            motion.wants_move = true;
            motion.horizontal_speed = 2.f;
            motion.speed_ratio = 1.f;
            motion.horizontal_distance = motion.horizontal_speed * dt;
            motion.horizontal_displacement = heading * motion.horizontal_distance;
            Vector3 previous = robot.getMeshTransform(actor).m_rotation * Vector3::NEGATIVE_UNIT_Y;
            std::array<Vector3, 2> contact_start;
            std::array<bool, 2> in_contact {};
            float drift = 0.f;
            int samples = 0;
            for (int frame = 0; frame < 120; ++frame)
            {
                actor.m_position += motion.horizontal_displacement;
                robot.updateAnimation(dt, motion, &actor);
                const Transform mesh = robot.getMeshTransform(actor);
                const Vector3 forward = mesh.m_rotation * Vector3::NEGATIVE_UNIT_Y;
                require(forward.dotProduct(previous) >= std::cos(Math_TWO_PI * dt) - 0.0001f,
                        "Changing diagonal input turns the mesh at a bounded angular speed");
                previous = forward;
                if (frame < 40)
                {
                    continue;
                }
                require(forward.dotProduct(heading) > 0.999f, "Diagonal gait faces its resolved velocity");
                for (int side = 0; side < 2; ++side)
                {
                    const auto& toe = robot.getSkeleton().getBones()[rig.legs[side].toe];
                    const Vector3 point = mesh.getMatrix().transformAffine(toe._getDerivedPosition());
                    if (robot.planted(side) && in_contact[side])
                    {
                        Vector3 delta = point - contact_start[side];
                        delta.z = 0.f;
                        drift = std::max(drift, delta.length());
                        ++samples;
                    }
                    else
                    {
                        contact_start[side] = point;
                    }
                    in_contact[side] = robot.planted(side);
                }
            }
            require(samples > 20 && drift < 0.06f, "Diagonal stance keeps the toes near their world anchors");
            std::cout << "Diagonal " << lateral << " max stance drift " << drift << " m.\n";
        }
    }

    /// 验证 LegacyPlayback 对应的回归场景和边界行为。
    void testLegacyPlayback()
    {
        auto resource           = loadPlayerAnimation();
        resource.use_locomotion = false;
        PlaybackFixture animation;
        animation.load(resource);
        animation.updateAnimation(resource.blend_state.blend_clip_file_length[0] * 1.25f, 0.f, false, false);
        requireNear(animation.resource().blend_state.blend_ratio[0], 0.25f, "Legacy clip loops independently");
    }
} // namespace

/// 解析启动参数并执行该可执行程序的主流程。
int main()
{
    try
    {
        testWeightedPose();
        testRotationAndScale();
        testSphericalRotation();
        testIndependentTracks();
        testZeroWeightAndInvalidMapping();
        testSkeletonRebuild();
        testResourceWeights();
        testStateTransitions();
        testLocomotionPlayback();
        testDistanceClock();
        testInterruptedTransition();
        testFootDrift(false);
        testFootDrift(true);
        testDiagonalGait();
        testLegacyPlayback();
        std::cout << "Passed 15 animation regression cases.\n";
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
