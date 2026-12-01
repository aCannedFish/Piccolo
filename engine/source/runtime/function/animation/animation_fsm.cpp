#include "runtime/function/animation/animation_fsm.h"

namespace Piccolo
{
    /// 更新当前对象。
    bool AnimationFSM::update(bool is_moving, bool is_jumping, bool clip_finished)
    {
        // Older preview callers provide flags only. Use clip completion for their landing transition.
        LocomotionMotion motion;
        motion.wants_move = is_moving;
        motion.horizontal_speed = is_moving ? 1.f : 0.f;
        motion.airborne = is_jumping;
        return update(motion, clip_finished, 0.f);
    }

    /// 更新当前对象。
    bool AnimationFSM::update(const LocomotionMotion& motion, bool clip_finished, float state_time)
    {
        const State previous = m_state;
        // Holding a direction against a wall should not repeatedly start and stop a stride.
        const bool walking = motion.wants_move && motion.horizontal_speed > 0.02f;
        // Above this speed the player still needs several steps to brake. Keep sampling
        // the distance-driven gait until the remaining travel fits the forward-stop clip.
        const bool final_step = !motion.wants_move && motion.speed_ratio <= 0.55f;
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
                else if (final_step)
                {
                    m_state = State::walk_stop;
                }
                else if (clip_finished || motion.speed_ratio >= 1.f)
                {
                    m_state = State::walk_run;
                }
                break;
            case State::walk_run:
                if (motion.airborne)
                {
                    m_state = State::jump_start;
                }
                else if (final_step)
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
                    m_state = final_step ? State::walk_stop : State::walk_run;
                }
                else if (clip_finished)
                {
                    m_state = walking ? State::walk_run : State::idle;
                }
                break;
        }
        return previous != m_state;
    }

    /// 返回状态。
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

    /// 检查looping 数据。
    bool AnimationFSM::isLooping() const
    {
        return m_state == State::idle || m_state == State::walk_run || m_state == State::jump_loop;
    }
} // namespace Piccolo
