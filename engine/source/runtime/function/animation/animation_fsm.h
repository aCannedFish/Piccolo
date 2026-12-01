#pragma once

#include "runtime/function/animation/locomotion_motion.h"

namespace Piccolo
{
    // Selects locomotion phases from motor contacts and one-shot playback completion.
    // Idle and moving jumps use the same clips in the shipped course assets.
    /// 封装 AnimationFSM 类型相关的数据和操作。
    class AnimationFSM
    {
    public:
        /// 列出状态可使用的离散取值。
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

        /// 更新当前对象。
        bool update(bool is_moving, bool is_jumping, bool clip_finished);
        /// 更新当前对象。
        bool        update(const LocomotionMotion& motion, bool clip_finished, float state_time);
        /// 返回状态。
        State getState() const { return m_state; }
        /// 返回状态。
        const char* getStateName() const;
        /// 检查looping 数据。
        bool        isLooping() const;

    private:
        /// 保存当前对象使用的状态。
        State m_state {State::idle};
    };
} // namespace Piccolo
