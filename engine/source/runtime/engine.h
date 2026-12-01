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

        /// 保存当前对象使用的s_fps_alpha 数据。
        static const float s_fps_alpha;

    public:
        /// 启动随机数引擎。
        void startEngine(const std::string& config_file_path);
        /// 关闭随机数引擎。
        void shutdownEngine();

        /// 初始化当前对象。
        void initialize();
        /// 清理当前对象。
        void clear();

        /// 检查quit 数据。
        bool isQuit() const { return m_is_quit; }
        /// 执行 run 对应的处理流程。
        void run();
        /// 更新帧。
        bool tickOneFrame(float delta_time);

        /// 返回fps 数据。
        int getFPS() const { return m_fps; }

    protected:
        /// 执行 logicalTick 对应的处理流程。
        void logicalTick(float delta_time);
        /// 执行 rendererTick 对应的处理流程。
        bool rendererTick(float delta_time);

        /// 计算fps 数据。
        void calculateFPS(float delta_time);

        /**
         *  Each frame can only be called once
         */
        /// 计算delta_time 数据。
        float calculateDeltaTime();

    protected:
        /// 记录m_is_quit 数据是否成立或启用。
        bool m_is_quit {false};

        /// 执行 now 对应的处理流程。
        std::chrono::steady_clock::time_point m_last_tick_time_point {std::chrono::steady_clock::now()};

        /// 保存当前对象使用的m_average_duration 数据。
        float m_average_duration {0.f};
        /// 保存当前对象使用的帧。
        int   m_frame_count {0};
        /// 保存当前对象使用的m_fps 数据。
        int   m_fps {0};
    };

} // namespace Piccolo
