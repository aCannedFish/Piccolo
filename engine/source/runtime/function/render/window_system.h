#pragma once

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include <array>
#include <functional>
#include <vector>

namespace Piccolo
{
    /// 保存窗口所需的配置与运行数据。
    struct WindowCreateInfo
    {
        /// 保存宽度。
        int         width {1280};
        /// 保存高度。
        int         height {720};
        /// 持有窗口标题的引用或句柄。
        const char* title {"Piccolo"};
        /// 标记状态全屏标记是否启用。
        bool        is_fullscreen {false};
    };

    /// 组织窗口系统的初始化、逐帧更新与清理流程。
    class WindowSystem
    {
    public:
        /// 构造 WindowSystem 实例所需的状态。
        WindowSystem() = default;
        /// 释放 WindowSystem 实例所需的状态。
        ~WindowSystem();
        /// 初始化当前对象。
        void               initialize(WindowCreateInfo create_info);
        /// 轮询events 数据。
        void               pollEvents() const;
        /// 检查是否需要close 数据。
        bool               shouldClose() const;
        /// 设置title 数据。
        void               setTitle(const char* title);
        /// 返回窗口。
        GLFWwindow*        getWindow() const;
        /// 返回窗口。
        std::array<int, 2> getWindowSize() const;

        typedef std::function<void()>                   onResetFunc;
        typedef std::function<void(int, int, int, int)> onKeyFunc;
        typedef std::function<void(unsigned int)>       onCharFunc;
        typedef std::function<void(int, unsigned int)>  onCharModsFunc;
        typedef std::function<void(int, int, int)>      onMouseButtonFunc;
        typedef std::function<void(double, double)>     onCursorPosFunc;
        typedef std::function<void(int)>                onCursorEnterFunc;
        typedef std::function<void(double, double)>     onScrollFunc;
        typedef std::function<void(int, const char**)>  onDropFunc;
        typedef std::function<void(int, int)>           onWindowSizeFunc;
        typedef std::function<void()>                   onWindowCloseFunc;

        /// 注册on_reset_func 数据。
        void registerOnResetFunc(onResetFunc func) { m_onResetFunc.push_back(func); }
        /// 注册on_key_func 数据。
        void registerOnKeyFunc(onKeyFunc func) { m_onKeyFunc.push_back(func); }
        /// 注册on_char_func 数据。
        void registerOnCharFunc(onCharFunc func) { m_onCharFunc.push_back(func); }
        /// 注册on_char_mods_func 数据。
        void registerOnCharModsFunc(onCharModsFunc func) { m_onCharModsFunc.push_back(func); }
        /// 注册on_mouse_button_func 数据。
        void registerOnMouseButtonFunc(onMouseButtonFunc func) { m_onMouseButtonFunc.push_back(func); }
        /// 注册on_cursor_pos_func 数据。
        void registerOnCursorPosFunc(onCursorPosFunc func) { m_onCursorPosFunc.push_back(func); }
        /// 注册on_cursor_enter_func 数据。
        void registerOnCursorEnterFunc(onCursorEnterFunc func) { m_onCursorEnterFunc.push_back(func); }
        /// 注册on_scroll_func 数据。
        void registerOnScrollFunc(onScrollFunc func) { m_onScrollFunc.push_back(func); }
        /// 注册on_drop_func 数据。
        void registerOnDropFunc(onDropFunc func) { m_onDropFunc.push_back(func); }
        /// 注册窗口。
        void registerOnWindowSizeFunc(onWindowSizeFunc func) { m_onWindowSizeFunc.push_back(func); }
        /// 注册窗口。
        void registerOnWindowCloseFunc(onWindowCloseFunc func) { m_onWindowCloseFunc.push_back(func); }

        /// 检查mouse_button_down 数据。
        bool isMouseButtonDown(int button) const
        {
            if (button < GLFW_MOUSE_BUTTON_1 || button > GLFW_MOUSE_BUTTON_LAST)
            {
                return false;
            }
            return glfwGetMouseButton(m_window, button) == GLFW_PRESS;
        }
        /// 返回focus_mode 数据。
        bool getFocusMode() const { return m_is_focus_mode; }
        /// 设置focus_mode 数据。
        void setFocusMode(bool mode);

    protected:
        // window event callbacks
        /// 把 GLFW 键盘事件分发给已注册回调。
        static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
        {
            WindowSystem* app = (WindowSystem*)glfwGetWindowUserPointer(window);
            if (app)
            {
                app->onKey(key, scancode, action, mods);
            }
        }
        /// 把字符输入分发给已注册回调。
        static void charCallback(GLFWwindow* window, unsigned int codepoint)
        {
            WindowSystem* app = (WindowSystem*)glfwGetWindowUserPointer(window);
            if (app)
            {
                app->onChar(codepoint);
            }
        }
        /// 把带修饰键的字符输入分发给已注册回调。
        static void charModsCallback(GLFWwindow* window, unsigned int codepoint, int mods)
        {
            WindowSystem* app = (WindowSystem*)glfwGetWindowUserPointer(window);
            if (app)
            {
                app->onCharMods(codepoint, mods);
            }
        }
        /// 把 GLFW 鼠标按键事件分发给已注册回调。
        static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
        {
            WindowSystem* app = (WindowSystem*)glfwGetWindowUserPointer(window);
            if (app)
            {
                app->onMouseButton(button, action, mods);
            }
        }
        /// 把 GLFW 指针位置事件分发给已注册回调。
        static void cursorPosCallback(GLFWwindow* window, double xpos, double ypos)
        {
            WindowSystem* app = (WindowSystem*)glfwGetWindowUserPointer(window);
            if (app)
            {
                app->onCursorPos(xpos, ypos);
            }
        }
        /// 把 GLFW 指针进出窗口事件分发给已注册回调。
        static void cursorEnterCallback(GLFWwindow* window, int entered)
        {
            WindowSystem* app = (WindowSystem*)glfwGetWindowUserPointer(window);
            if (app)
            {
                app->onCursorEnter(entered);
            }
        }
        /// 把 GLFW 滚轮事件分发给已注册回调。
        static void scrollCallback(GLFWwindow* window, double xoffset, double yoffset)
        {
            WindowSystem* app = (WindowSystem*)glfwGetWindowUserPointer(window);
            if (app)
            {
                app->onScroll(xoffset, yoffset);
            }
        }
        /// 把 GLFW 文件拖放事件分发给已注册回调。
        static void dropCallback(GLFWwindow* window, int count, const char** paths)
        {
            WindowSystem* app = (WindowSystem*)glfwGetWindowUserPointer(window);
            if (app)
            {
                app->onDrop(count, paths);
            }
        }
        /// 接收窗口尺寸变化并更新 WindowSystem 缓存。
        static void windowSizeCallback(GLFWwindow* window, int width, int height)
        {
            WindowSystem* app = (WindowSystem*)glfwGetWindowUserPointer(window);
            if (app)
            {
                app->m_width  = width;
                app->m_height = height;
            }
        }
        /// 把窗口关闭事件转换为退出请求。
        static void windowCloseCallback(GLFWwindow* window) { glfwSetWindowShouldClose(window, true); }

        /// 处理reset 数据。
        void onReset()
        {
            for (auto& func : m_onResetFunc)
                func();
        }
        /// 处理key 数据。
        void onKey(int key, int scancode, int action, int mods)
        {
            for (auto& func : m_onKeyFunc)
                func(key, scancode, action, mods);
        }
        /// 处理char 数据。
        void onChar(unsigned int codepoint)
        {
            for (auto& func : m_onCharFunc)
                func(codepoint);
        }
        /// 处理char_mods 数据。
        void onCharMods(int codepoint, unsigned int mods)
        {
            for (auto& func : m_onCharModsFunc)
                func(codepoint, mods);
        }
        /// 处理mouse_button 数据。
        void onMouseButton(int button, int action, int mods)
        {
            for (auto& func : m_onMouseButtonFunc)
                func(button, action, mods);
        }
        /// 处理cursor_pos 数据。
        void onCursorPos(double xpos, double ypos)
        {
            for (auto& func : m_onCursorPosFunc)
                func(xpos, ypos);
        }
        /// 处理cursor_enter 数据。
        void onCursorEnter(int entered)
        {
            for (auto& func : m_onCursorEnterFunc)
                func(entered);
        }
        /// 处理scroll 数据。
        void onScroll(double xoffset, double yoffset)
        {
            for (auto& func : m_onScrollFunc)
                func(xoffset, yoffset);
        }
        /// 处理drop 数据。
        void onDrop(int count, const char** paths)
        {
            for (auto& func : m_onDropFunc)
                func(count, paths);
        }
        /// 处理窗口。
        void onWindowSize(int width, int height)
        {
            for (auto& func : m_onWindowSizeFunc)
                func(width, height);
        }

    private:
        /// 持有窗口的引用或句柄。
        GLFWwindow* m_window {nullptr};
        /// 保存宽度。
        int         m_width {0};
        /// 保存高度。
        int         m_height {0};

        /// 标记模式是否启用。
        bool m_is_focus_mode {false};

        /// 保存函数表集合。
        std::vector<onResetFunc>       m_onResetFunc;
        /// 保存函数表集合。
        std::vector<onKeyFunc>         m_onKeyFunc;
        /// 保存函数表集合。
        std::vector<onCharFunc>        m_onCharFunc;
        /// 保存函数表集合。
        std::vector<onCharModsFunc>    m_onCharModsFunc;
        /// 保存函数表集合。
        std::vector<onMouseButtonFunc> m_onMouseButtonFunc;
        /// 保存Cursor位置函数表集合。
        std::vector<onCursorPosFunc>   m_onCursorPosFunc;
        /// 保存Cursor函数表集合。
        std::vector<onCursorEnterFunc> m_onCursorEnterFunc;
        /// 保存函数表集合。
        std::vector<onScrollFunc>      m_onScrollFunc;
        /// 保存函数表集合。
        std::vector<onDropFunc>        m_onDropFunc;
        /// 保存窗口集合。
        std::vector<onWindowSizeFunc>  m_onWindowSizeFunc;
        /// 保存窗口集合。
        std::vector<onWindowCloseFunc> m_onWindowCloseFunc;


    };
} // namespace Piccolo
