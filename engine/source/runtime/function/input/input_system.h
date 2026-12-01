#pragma once

#include "runtime/core/math/math.h"

namespace Piccolo
{
    /// 列出命令可使用的离散取值。
    enum class GameCommand : unsigned int
    {
        forward  = 1 << 0,                 // W
        backward = 1 << 1,                 // S
        left     = 1 << 2,                 // A
        right    = 1 << 3,                 // D
        jump     = 1 << 4,                 // SPACE
        squat    = 1 << 5,                 // not implemented yet
        sprint   = 1 << 6,                 // LEFT SHIFT
        fire     = 1 << 7,                 // not implemented yet
        free_carema = 1 << 8,              // F
        invalid  = (unsigned int)(1 << 31) // lost focus
    };

    extern unsigned int k_complement_control_command;

    /// 组织输入系统的初始化、逐帧更新与清理流程。
    class InputSystem
    {

    public:
        /// 处理key 数据。
        void onKey(int key, int scancode, int action, int mods);
        /// 处理cursor_pos 数据。
        void onCursorPos(double current_cursor_x, double current_cursor_y);

        /// 初始化当前对象。
        void initialize();
        /// 更新当前对象。
        void tick();
        /// 清理当前对象。
        void clear();

        /// 保存当前对象使用的m_cursor_delta_x 数据。
        int m_cursor_delta_x {0};
        /// 保存当前对象使用的m_cursor_delta_y 数据。
        int m_cursor_delta_y {0};

        /// 保存当前对象使用的m_cursor_delta_yaw 数据。
        Radian m_cursor_delta_yaw {0};
        /// 保存当前对象使用的m_cursor_delta_pitch 数据。
        Radian m_cursor_delta_pitch {0};

        /// 重置命令。
        void         resetGameCommand() { m_game_command = 0; }
        /// 返回命令。
        unsigned int getGameCommand() const { return m_game_command; }

    private:
        /// 处理key_in_game_mode 数据。
        void onKeyInGameMode(int key, int scancode, int action, int mods);

        /// 计算cursor_delta_angles 数据。
        void calculateCursorDeltaAngles();

        /// 保存当前对象使用的命令。
        unsigned int m_game_command {0};

        /// 保存当前对象使用的m_last_cursor_x 数据。
        int m_last_cursor_x {0};
        /// 保存当前对象使用的m_last_cursor_y 数据。
        int m_last_cursor_y {0};
    };
} // namespace Piccolo
