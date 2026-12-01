#pragma once

#include <atomic>
#include <chrono>
#include <filesystem>
#include <string>
#include <unordered_set>

namespace Piccolo
{
    extern bool                            g_is_editor_mode;
    extern std::unordered_set<std::string> g_editor_tick_component_types;

    /// 封装 PiccoloEngine 类型相关的数据和操作。
    class PiccoloEngine
    {
        friend class PiccoloEditor;

        /// 保存帧率透明度。
        static const float s_fps_alpha;

    public:
        /// 注册反射类型并按配置启动全部运行时系统。
        void startEngine(const std::string& config_file_path);
        /// 按依赖逆序关闭运行时系统并清空反射注册表。
        void shutdownEngine();

        /// 初始化当前对象。
        void initialize();
        /// 清理当前对象。
        void clear();

        /// 检查quit 数据。
        bool isQuit() const { return m_is_quit; }
        /// 进入主循环，持续更新逻辑和渲染，直到收到退出请求。
        void run();
        /// 更新帧。
        bool tickOneFrame(float delta_time);

        /// 返回fps 数据。
        int getFPS() const { return m_fps; }

    protected:
        /// 更新当前世界、关卡和输入系统的逻辑状态。
        void logicalTick(float delta_time);
        /// 提交本帧渲染系统更新和 GPU 命令。
        bool rendererTick(float delta_time);

        /// 计算fps 数据。
        void calculateFPS(float delta_time);

        /**
         *  Each frame can only be called once
         */
        /// 计算delta_time 数据。
        float calculateDeltaTime();

    protected:
        /// 标记状态退出状态是否启用。
        bool m_is_quit {false};

        /// 返回单调时钟当前时间点。
        std::chrono::steady_clock::time_point m_last_tick_time_point {std::chrono::steady_clock::now()};

        /// 保存平均值帧时长。
        float m_average_duration {0.f};
        /// 保存帧。
        int   m_frame_count {0};
        /// 保存帧率。
        int   m_fps {0};
    };

} // namespace Piccolo
