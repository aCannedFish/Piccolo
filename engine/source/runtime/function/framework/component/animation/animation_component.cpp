#include "runtime/function/framework/component/animation/animation_component.h"

#include "runtime/function/animation/animation_system.h"
#include "runtime/function/framework/component/motor/motor_component.h"
#include "runtime/function/framework/component/transform/transform_component.h"
#include "runtime/function/framework/object/object.h"
#include "runtime/function/framework/world/world_manager.h"
#include "runtime/function/global/global_context.h"
#include "runtime/function/physics/physics_scene.h"

#include <algorithm>
#include <stdexcept>

namespace Piccolo
{
    void AnimationComponent::postLoadResource(std::weak_ptr<GObject> parent_object)
    {
        m_parent_object = parent_object;

        auto skeleton_res = AnimationManager::tryLoadSkeleton(m_animation_res.skeleton_file_path);

        m_skeleton.buildSkeleton(*skeleton_res);
        buildGaitProfiles(*skeleton_res);
        m_has_pose = false;
        m_facing_yaw = 0.f;
        m_last_actor_height.reset();
        m_mesh_height_offset = 0.f;
        m_last_base_pose.clear();
        m_foot_locks = {};
        m_contact = {};
        m_transition = {};
        m_previous_blend = {};
        m_animation_fsm = AnimationFSM();
        m_state_phase   = 0.f;
        m_state_time = 0.f;
    }

    void AnimationComponent::tick(float delta_time)
    {
        const auto            parent      = m_parent_object.lock();
        const MotorComponent* motor       = parent ? parent->tryGetComponentConst(MotorComponent) : nullptr;
        const auto* transform = parent ? parent->tryGetComponentConst(TransformComponent) : nullptr;
        // Use the same transform buffer as MeshComponent when converting foot anchors.
        const Transform* model = transform ? &transform->getTransformConst() : nullptr;
        const auto& world = g_runtime_global_context.m_world_manager;
        const auto scene = (motor && world) ? world->getCurrentActivePhysicsScene().lock() : nullptr;
        updateAnimation(delta_time, motor ? motor->getLocomotionMotion() : LocomotionMotion {}, model, scene.get());
    }

    namespace
    {
        // A one-dimensional blend space activates the two samples around the current speed.
        void updateSpeedWeights(AnimationStateRes& state, float speed_ratio)
        {
            const auto& samples = state.speed_ratios;
            if (samples.empty())
            {
                return;
            }
            if (samples.size() != static_cast<size_t>(state.blend_state.clip_count))
            {
                throw std::invalid_argument("Animation speed samples must match clip_count.");
            }
            for (size_t index = 1; index < samples.size(); ++index)
            {
                if (samples[index] <= samples[index - 1])
                {
                    throw std::invalid_argument("Animation speed samples must increase strictly.");
                }
            }
            auto& weights = state.blend_state.blend_weight;
            weights.assign(samples.size(), 0.f);
            const auto upper = std::upper_bound(samples.begin(), samples.end(), speed_ratio);
            if (upper == samples.begin())
            {
                weights.front() = 1.f;
            }
            else if (upper == samples.end())
            {
                weights.back() = 1.f;
            }
            else
            {
                const size_t upper_index = static_cast<size_t>(upper - samples.begin());
                const size_t lower_index = upper_index - 1;
                const float  ratio =
                    (speed_ratio - samples[lower_index]) / (samples[upper_index] - samples[lower_index]);
                weights[lower_index] = 1.f - ratio;
                weights[upper_index] = ratio;
            }
        }
    } // namespace

    void AnimationComponent::buildGaitProfiles(const SkeletonData& definition)
    {
        m_profiles.clear();
        if (!m_animation_res.use_locomotion || !m_rig.resolve(m_skeleton))
        {
            return;
        }
        Skeleton scratch;
        scratch.buildSkeleton(definition);
        for (const auto& state : m_animation_res.locomotion_states)
        {
            const BlendState& blend = state.blend_state;
            auto& profiles = m_profiles[state.name];
            if (blend.clip_count <= 0)
            {
                continue;
            }
            profiles.resize(blend.clip_count);
            // Isolate each clip before sampling so its markers do not depend on gameplay weights.
            for (int i = 0; i < blend.clip_count; ++i)
            {
                BlendState single;
                single.clip_count = 1;
                single.blend_clip_file_path = {blend.blend_clip_file_path.at(i)};
                single.blend_anim_skel_map_path = {blend.blend_anim_skel_map_path.at(i)};
                single.blend_mask_file_path = {blend.blend_mask_file_path.at(i)};
                single.blend_weight = {1.f};
                single.blend_ratio = {0.f};
                auto clip = AnimationManager::getBlendStateWithClipData(single);
                profiles[i].build(scratch, m_rig, clip, state.name == "walk_run");
            }
        }
    }

    void AnimationComponent::advanceGait(AnimationStateRes& state, const LocomotionMotion& motion, float dt,
                                         float duration, bool entering)
    {
        auto& blend = state.blend_state;
        const auto found = m_profiles.find(state.name);
        const bool profiled = found != m_profiles.end() && !found->second.empty() &&
            found->second.size() == static_cast<size_t>(blend.clip_count) &&
            std::all_of(found->second.begin(), found->second.end(), [](const GaitProfile& p) { return p.frames.size() >= 2; });
        bool distance_driven = profiled && state.name == "walk_run";
        float stride = 0.f;
        if (distance_driven)
        {
            for (size_t i = 0; i < found->second.size(); ++i)
            {
                distance_driven = distance_driven && found->second[i].has_cycle;
                stride += blend.blend_weight[i] * found->second[i].cycle_distance;
            }
        }

        if (entering && m_has_pose && profiled && (distance_driven || state.name == "walk_stop" || state.name == "jump_end"))
        {
            FootFrame current = measureFeet(m_skeleton, m_rig);
            for (int side = 0; side < 2; ++side)
            {
                current.planted[side] = m_contact[side] >= 0.5f;
            }
            const auto dominant = std::max_element(blend.blend_weight.begin(), blend.blend_weight.end());
            const auto& profile = found->second[dominant - blend.blend_weight.begin()];
            // A stop needs enough frames left to settle. A landing begins near the impact.
            float search_end = 1.f;
            if (state.name == "walk_stop")
            {
                search_end = 0.55f;
            }
            else if (state.name == "jump_end")
            {
                search_end = 0.2f;
            }
            const float entry = profile.closestEntry(current, search_end);
            m_state_phase = distance_driven ? profile.gaitPhase(entry) : entry;
        }

        const float step = distance_driven ? motion.horizontal_distance / stride : dt / duration;
        const float previous = m_state_phase;
        m_state_phase += step;
        if (m_animation_fsm.isLooping())
        {
            m_state_phase -= std::floor(m_state_phase);
        }
        else
        {
            m_state_phase = std::min(m_state_phase, 1.f);
        }

        m_contact = {};
        blend.blend_ratio.resize(blend.clip_count);
        m_previous_rates.assign(blend.clip_count, 1.f / duration);
        for (int i = 0; i < blend.clip_count; ++i)
        {
            float phase = m_state_phase;
            if (distance_driven)
            {
                const auto& profile = found->second[i];
                phase = profile.clipPhase(m_state_phase);
                float advance = phase - profile.clipPhase(previous);
                advance -= std::floor(advance);
                m_previous_rates[i] = dt > 0.f ? advance / dt : 0.f;
            }
            blend.blend_ratio[i] = phase;
            if (profiled && !motion.airborne)
            {
                const FootFrame& sample = found->second[i].frameAt(phase);
                for (int side = 0; side < 2; ++side)
                {
                    if (sample.planted[side])
                    {
                        m_contact[side] += blend.blend_weight[i];
                    }
                }
            }
        }
    }

    void AnimationComponent::updateAnimation(float delta_time, float speed_ratio, bool is_moving, bool is_jumping)
    {
        // Preview callers supply speed in multiples of the default player's 2 m/s walk speed.
        LocomotionMotion motion;
        motion.wants_move = is_moving;
        motion.airborne = is_jumping;
        motion.speed_ratio = speed_ratio;
        motion.horizontal_speed = speed_ratio * 2.f;
        motion.horizontal_distance = motion.horizontal_speed * std::max(delta_time, 0.f);
        updateAnimation(delta_time, motion);
    }

    void AnimationComponent::updateAnimation(float delta_time, const LocomotionMotion& motion, const Transform* model,
                                             PhysicsScene* scene)
    {
        BlendState* active_blend = &m_animation_res.blend_state;
        if (m_animation_res.use_locomotion)
        {
            const bool entering = m_animation_fsm.update(motion, m_state_phase >= 1.f, m_state_time);
            if (entering)
            {
                const bool interrupted = m_transition.elapsed < m_transition.duration;
                m_transition = {};
                m_transition.duration = m_animation_fsm.getState() == AnimationFSM::State::jump_end ? 0.10f : 0.15f;
                if (interrupted || m_previous_blend.clip_count == 0)
                {
                    m_transition.snapshot = m_has_pose ? m_last_base_pose : m_skeleton.currentLocalPose();
                }
                else
                {
                    m_transition.outgoing = m_previous_blend;
                    m_transition.phase_rates = m_previous_rates;
                    m_transition.looping = m_previous_looping;
                }
                m_state_phase = 0.f;
                m_state_time = 0.f;
            }
            auto&      states = m_animation_res.locomotion_states;
            const auto state  = std::find_if(states.begin(), states.end(), [this](const AnimationStateRes& resource) {
                return resource.name == m_animation_fsm.getStateName();
            });
            if (state == states.end())
            {
                throw std::invalid_argument(std::string("Missing animation state: ") + m_animation_fsm.getStateName());
            }
            m_state_time += std::max(delta_time, 0.f);
            updateSpeedWeights(*state, motion.speed_ratio);
            active_blend = &state->blend_state;

            // Shared phase keeps blended walk and run footfalls synchronized.
            float duration     = 0.f;
            float total_weight = 0.f;
            for (int index = 0; index < active_blend->clip_count; ++index)
            {
                const float weight = std::max(active_blend->blend_weight.at(index), 0.f);
                duration += active_blend->blend_clip_file_length.at(index) * weight;
                total_weight += weight;
            }
            if (duration <= 0.f || total_weight <= 0.f)
            {
                throw std::invalid_argument("Locomotion animation needs a positive duration and weight.");
            }
            advanceGait(*state, motion, std::max(delta_time, 0.f), duration / total_weight, entering);
            m_previous_looping = m_animation_fsm.isLooping();
            m_previous_blend = *active_blend;
        }
        else
        {
            // Legacy resources advance each clip independently at its own duration.
            for (int index = 0; index < active_blend->clip_count; ++index)
            {
                float&      phase    = active_blend->blend_ratio.at(index);
                const float duration = active_blend->blend_clip_file_length.at(index);
                if (duration > 0.f)
                {
                    phase += std::max(delta_time, 0.f) / duration;
                    phase -= std::floor(phase);
                }
            }
        }

        LocalPose pose = m_skeleton.sampleLocalPose(AnimationManager::getBlendStateWithClipData(*active_blend));
        if (m_animation_res.use_locomotion && m_transition.elapsed < m_transition.duration)
        {
            m_transition.elapsed += std::max(delta_time, 0.f);
            const float t = std::min(m_transition.elapsed / m_transition.duration, 1.f);
            const float weight = t * t * (3.f - 2.f * t);
            LocalPose source = m_transition.snapshot;
            if (m_transition.outgoing.clip_count > 0)
            {
                for (int i = 0; i < m_transition.outgoing.clip_count; ++i)
                {
                    float& phase = m_transition.outgoing.blend_ratio[i];
                    phase += std::max(delta_time, 0.f) * m_transition.phase_rates[i];
                    phase = m_transition.looping ? phase - std::floor(phase) : std::min(phase, 1.f);
                }
                source = m_skeleton.sampleLocalPose(AnimationManager::getBlendStateWithClipData(m_transition.outgoing));
            }
            for (size_t i = 0; i < pose.size(); ++i)
            {
                pose[i].m_position = Vector3::lerp(source[i].m_position, pose[i].m_position, weight);
                pose[i].m_scale = Vector3::lerp(source[i].m_scale, pose[i].m_scale, weight);
                pose[i].m_rotation = Quaternion::sLerp(weight, source[i].m_rotation, pose[i].m_rotation, true);
            }
        }
        m_skeleton.applyLocalPose(pose);
        m_last_base_pose = std::move(pose);
        m_has_pose = true;
        if (model && !m_profiles.empty())
        {
            const float dt = std::max(0.f, delta_time);
            updateMeshFacing(*model, motion, dt);
            updateGroundHeight(model->m_position.z, motion, dt);
            applyFootLocks(getMeshTransform(*model), dt, motion.airborne, scene);
        }
        else
        {
            m_foot_locks = {};
        }
        m_animation_res.animation_result = m_skeleton.outputAnimationResult();
    }

    Transform AnimationComponent::getMeshTransform(const Transform& actor) const
    {
        Transform mesh = actor;
        mesh.m_position.z += m_mesh_height_offset;
        mesh.m_rotation = actor.m_rotation * Quaternion(Radian(m_facing_yaw), Vector3::UNIT_Z);
        return mesh;
    }

    void AnimationComponent::updateMeshFacing(const Transform& actor, const LocomotionMotion& motion, float dt)
    {
        // Keep the last heading at rest and through a jump. Small contact corrections
        // against a wall should not turn the character.
        if (motion.airborne || motion.horizontal_speed < 0.05f || motion.horizontal_displacement.isZeroLength())
        {
            return;
        }
        const Vector3 local = actor.m_rotation.inverse() * motion.horizontal_displacement;
        const float target = std::atan2(local.x, -local.y);
        const float error = std::remainder(target - m_facing_yaw, Math_TWO_PI);
        const float response = 1.f - std::exp(-14.f * dt);
        const float max_turn = Math_TWO_PI * dt;
        m_facing_yaw = std::remainder(m_facing_yaw + std::clamp(error * response, -max_turn, max_turn), Math_TWO_PI);
    }

    void AnimationComponent::updateGroundHeight(float height, const LocomotionMotion& motion, float dt)
    {
        const float change = height - m_last_actor_height.value_or(height);
        m_last_actor_height = height;
        if (motion.airborne || motion.just_landed || std::abs(change) > 0.32f)
        {
            m_mesh_height_offset = 0.f;
            return;
        }

        // Tread collisions can raise the capsule several centimetres in one tick.
        // Ease the displayed body toward that height while leaving the collision shape exact.
        const float retention = std::exp(-18.f * dt);
        m_mesh_height_offset = std::clamp((m_mesh_height_offset - change) * retention, -0.15f, 0.15f);
    }

    void AnimationComponent::applyFootLocks(const Transform& model, float dt, bool airborne, PhysicsScene* scene)
    {
        if (std::abs(model.m_scale.x * model.m_scale.y * model.m_scale.z) < 1e-6f)
        {
            m_foot_locks = {};
            return;
        }
        const Matrix4x4 to_world = model.getMatrix();
        const Matrix4x4 to_model = to_world.inverseAffine();
        const FootFrame feet = measureFeet(m_skeleton, m_rig);
        for (int side = 0; side < 2; ++side)
        {
            FootLock& lock = m_foot_locks[side];
            const Vector3 toe = feet.toes[side];
            // Require both an authored stance and a low displayed toe during pose transitions.
            // Hysteresis prevents flicker when walk and run disagree near a contact boundary.
            if (airborne || m_contact[side] < 0.35f || toe.z > 0.10f)
            {
                lock.planted = false;
            }
            else if (!lock.planted && m_contact[side] > 0.65f && toe.z < 0.065f)
            {
                if (lock.weight == 0.f)
                {
                    lock.world_toe = to_world.transformAffine(toe);
                    if (scene)
                    {
                        // Each foot can land on a different tread. Acquire the anchor from
                        // the walkable surface below that toe, once at the start of stance.
                        const Vector3 origin = lock.world_toe + Vector3::UNIT_Z * 0.32f;
                        std::vector<PhysicsHitInfo> ground;
                        if (!scene->raycast(origin, Vector3::NEGATIVE_UNIT_Z, 0.67f, ground) ||
                            ground.front().hit_normal.z < 0.7071068f)
                        {
                            continue;
                        }
                        const float sole_height = ground.front().hit_position.z + 0.01f;
                        if (std::abs(sole_height - lock.world_toe.z) > 0.035f)
                        {
                            lock.world_toe.z = sole_height;
                        }
                    }
                }
                lock.planted = true;
            }
            if (lock.planted)
            {
                lock.weight = std::min(1.f, lock.weight + dt / 0.045f);
            }
            else
            {
                lock.weight = std::max(0.f, lock.weight - dt / 0.065f);
            }
            if (lock.weight == 0.f)
            {
                continue;
            }
            Vector3 correction = to_model.transformAffine(lock.world_toe) - toe;
            // Limit extension when a single landing clip must cover running or sideways motion.
            const auto& leg = m_rig.legs[side];
            const Bone* bones = m_skeleton.getBones();
            const Vector3 knee = bones[leg.calf]._getDerivedPosition();
            const float leg_length = (bones[leg.thigh]._getDerivedPosition() - knee).length() +
                                     (feet.ankles[side] - knee).length();
            const float max_correction = 0.3f * leg_length;
            if (correction.length() > max_correction)
            {
                correction = correction.normalisedCopy() * max_correction;
                lock.world_toe = to_world.transformAffine(toe + correction);
            }
            m_skeleton.solveLeg(m_rig.legs[side], feet.ankles[side] + correction * lock.weight);
        }
    }

    const char* AnimationComponent::getAnimationStateName() const { return m_animation_fsm.getStateName(); }

    const AnimationResult& AnimationComponent::getResult() const { return m_animation_res.animation_result; }

    const Skeleton& AnimationComponent::getSkeleton() const { return m_skeleton; }
} // namespace Piccolo
