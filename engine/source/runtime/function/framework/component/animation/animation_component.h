#pragma once

#include "runtime/function/animation/animation_fsm.h"
#include "runtime/function/animation/gait_profile.h"

#include <map>
#include "runtime/function/framework/component/component.h"
#include "runtime/resource/res_type/components/animation.h"

namespace Piccolo
{
    // Advances clip playback and publishes the skeleton matrices used by rendering.
    REFLECTION_TYPE(AnimationComponent)
    CLASS(AnimationComponent : public Component, WhiteListFields)
    {
        REFLECTION_BODY(AnimationComponent)

    public:
        AnimationComponent() = default;

        void postLoadResource(std::weak_ptr<GObject> parent_object) override;

        void tick(float delta_time) override;

        // Explicit motor signals let gameplay and preview tools use the same playback path.
        void updateAnimation(float delta_time, float speed_ratio, bool is_moving, bool is_jumping);
        void updateAnimation(float delta_time, const LocomotionMotion& motion);
        const char* getAnimationStateName() const;

        const AnimationResult& getResult() const;

        const Skeleton& getSkeleton() const;

    protected:
        META(Enable)
        AnimationComponentRes m_animation_res;

        // An uninterrupted fade advances the outgoing clips. An interrupted fade starts
        // from the last displayed pose so that a second transition cannot pop.
        struct PoseTransition
        {
            float duration {0.f};
            float elapsed {0.f};
            BlendState outgoing;
            bool looping {false};
            std::vector<float> phase_rates;
            LocalPose snapshot;
        };
        // Each state can reference multiple gait clips with different touchdown phases.
        BipedRig m_rig;
        std::map<std::string, std::vector<GaitProfile>> m_profiles;
        std::array<float, 2> m_contact {};
        bool m_has_pose {false};
        void buildGaitProfiles(const SkeletonData& definition);
        void advanceGait(AnimationStateRes& state, const LocomotionMotion& motion, float delta_time,
                         float duration, bool entering);

        PoseTransition m_transition;
        BlendState m_previous_blend;
        std::vector<float> m_previous_rates;
        bool m_previous_looping {false};

        Skeleton m_skeleton;
        AnimationFSM m_animation_fsm;
        float m_state_time {0.f};
        float m_state_phase {0.f};
    };
} // namespace Piccolo
