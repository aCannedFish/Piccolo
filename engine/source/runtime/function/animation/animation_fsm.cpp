#include "runtime/function/animation/animation_fsm.h"

namespace Piccolo
{
    bool AnimationFSM::update(const LocomotionMotion& motion, bool clip_finished, float state_time)
    {
        const State previous = m_state;
        // Holding a direction against a wall should not repeatedly start and stop a stride.
        const bool walking = motion.wants_move && motion.horizontal_speed > 0.02f;
        if (motion.just_landed)
        {
            m_state = State::jump_end;
            return previous != m_state;
        }
        switch (m_state)
        {
            case State::idle:
                if (motion.airborne)
                {
                    m_state = State::jump_start;
                }
                else if (walking)
                {
                    m_state = State::walk_start;
                }
                break;
            case State::walk_start:
                if (motion.airborne)
                {
                    m_state = State::jump_start;
                }
                else if (!motion.wants_move)
                {
                    m_state = State::walk_stop;
                }
                else if (clip_finished)
                {
                    m_state = State::walk_run;
                }
                break;
            case State::walk_run:
                if (motion.airborne)
                {
                    m_state = State::jump_start;
                }
                else if (!motion.wants_move)
                {
                    m_state = State::walk_stop;
                }
                break;
            case State::walk_stop:
                if (motion.airborne)
                {
                    m_state = State::jump_start;
                }
                else if (walking)
                {
                    m_state = State::walk_start;
                }
                else if (clip_finished)
                {
                    m_state = State::idle;
                }
                break;
            case State::jump_start:
                if (!motion.airborne)
                {
                    m_state = State::jump_end;
                }
                else if (clip_finished)
                {
                    m_state = State::jump_loop;
                }
                break;
            case State::jump_loop:
                if (!motion.airborne)
                {
                    m_state = State::jump_end;
                }
                break;
            case State::jump_end:
                if (motion.airborne)
                {
                    m_state = State::jump_start;
                }
                else if (state_time >= 0.12f && motion.horizontal_speed > 0.1f)
                {
                    m_state = motion.wants_move ? State::walk_run : State::walk_stop;
                }
                else if (clip_finished)
                {
                    m_state = walking ? State::walk_run : State::idle;
                }
                break;
        }
        return previous != m_state;
    }

    const char* AnimationFSM::getStateName() const
    {
        switch (m_state)
        {
            case State::idle:
                return "idle";
            case State::walk_start:
                return "walk_start";
            case State::walk_run:
                return "walk_run";
            case State::walk_stop:
                return "walk_stop";
            case State::jump_start:
                return "jump_start";
            case State::jump_loop:
                return "jump_loop";
            case State::jump_end:
                return "jump_end";
        }
        return "idle";
    }

    bool AnimationFSM::isLooping() const
    {
        return m_state == State::idle || m_state == State::walk_run || m_state == State::jump_loop;
    }
} // namespace Piccolo
