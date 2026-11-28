#pragma once

#include "runtime/function/animation/locomotion_motion.h"

namespace Piccolo
{
    // Selects locomotion phases from motor contacts and one-shot playback completion.
    // Idle and moving jumps use the same clips in the shipped course assets.
    class AnimationFSM
    {
    public:
        enum class State
        {
            idle,
            walk_start,
            walk_run,
            walk_stop,
            jump_start,
            jump_loop,
            jump_end
        };

        bool update(bool is_moving, bool is_jumping, bool clip_finished);
        bool        update(const LocomotionMotion& motion, bool clip_finished, float state_time);
        State getState() const { return m_state; }
        const char* getStateName() const;
        bool        isLooping() const;

    private:
        State m_state {State::idle};
    };
} // namespace Piccolo
