#pragma once

#include "runtime/core/math/vector2.h"

#include "runtime/function/render/render_camera.h"

#include <vector>

namespace Piccolo
{
    /// 封装 PiccoloEditor 类型相关的数据和操作。
    class PiccoloEditor;

    /// 列出编辑器命令可使用的离散取值。
    enum class EditorCommand : unsigned int
    {
        camera_left      = 1 << 0,  // A
        camera_back      = 1 << 1,  // S
        camera_foward    = 1 << 2,  // W
        camera_right     = 1 << 3,  // D
        camera_up        = 1 << 4,  // Q
        camera_down      = 1 << 5,  // E
        translation_mode = 1 << 6,  // T
        rotation_mode    = 1 << 7,  // R
        scale_mode       = 1 << 8,  // C
        exit             = 1 << 9,  // Esc
        delete_object    = 1 << 10, // Delete
    };

    /// 把 GLFW 输入事件转换为编辑器相机、对象拾取和坐标轴操作。
    class EditorInputManager
    {
    public:
        /// 向 WindowSystem 注册键盘、鼠标、滚轮和窗口事件回调。
        void initialize();
        /// 每帧消费持续按键状态并移动编辑器相机。
        void tick(float delta_time);

    public:
        /// 把本类事件处理函数绑定到窗口回调列表。
        void registerInput();
        /// 根据场景视口 UV 更新鼠标当前悬停的坐标轴索引。
        void updateCursorOnAxis(Vector2 cursor_uv);
        /// 根据 WASD/QE 和编辑命令位掩码移动相机或删除对象。
        void processEditorCommand();
        /// 在编辑器模式下更新按键命令位掩码。
        void onKeyInEditorMode(int key, int scancode, int action, int mods);

        /// 接收窗口键盘事件，并按当前模式分发给编辑器输入处理。
        void onKey(int key, int scancode, int action, int mods);
        /// 处理窗口输入重置通知；当前没有额外状态需要恢复。
        void onReset();
        /// 处理指针移动，用于右键旋转相机、左键拖动坐标轴和悬停检测。
        void onCursorPos(double xpos, double ypos);
        /// 指针离开窗口时清除上一位置，避免重新进入后产生大幅跳变。
        void onCursorEnter(int entered);
        /// 处理滚轮缩放、右键速度调节，以及 macOS Option 加双指旋转。
        void onScroll(double xoffset, double yoffset);
        /// 处理场景视口左键拾取，并过滤坐标轴拖动期间的点击。
        void onMouseButtonClicked(int key, int action);
        /// 窗口关闭时请求运行时按正常顺序停止全部系统。
        void onWindowClosed();

        /// 检查当前指针是否位于指定矩形内。
        bool isCursorInRect(Vector2 pos, Vector2 size) const;

    public:
        /// 返回游戏场景视口左上角的窗口坐标。
        Vector2 getEngineWindowPos() const { return m_engine_window_pos; };
        /// 返回游戏场景视口尺寸。
        Vector2 getEngineWindowSize() const { return m_engine_window_size; };
        /// 返回编辑器相机的平移速度。
        float   getCameraSpeed() const { return m_camera_speed; };

        /// 更新游戏场景视口左上角坐标。
        void setEngineWindowPos(Vector2 new_window_pos) { m_engine_window_pos = new_window_pos; };
        /// 更新游戏场景视口尺寸。
        void setEngineWindowSize(Vector2 new_window_size) { m_engine_window_size = new_window_size; };
        /// 重置编辑器命令。
        void resetEditorCommand() { m_editor_command = 0; }

    private:
        /// 游戏场景视口左上角坐标。
        Vector2 m_engine_window_pos {0.0f, 0.0f};
        /// 游戏场景视口尺寸。
        Vector2 m_engine_window_size {1280.0f, 768.0f};
        /// 上一次指针事件的窗口 X 坐标。
        float   m_mouse_x {0.0f};
        /// 上一次指针事件的窗口 Y 坐标。
        float   m_mouse_y {0.0f};
        /// WASD/QE 每帧移动相机的距离。
        float   m_camera_speed {0.05f};

        /// 当前悬停坐标轴索引，3 表示没有悬停轴。
        size_t       m_cursor_on_axis {3};
        /// 持续按键和一次性编辑命令组成的位掩码。
        unsigned int m_editor_command {0};
    };
} // namespace Piccolo
