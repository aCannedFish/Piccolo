#pragma once

#include <spdlog/spdlog.h>

#include <cstdint>
#include <stdexcept>

namespace Piccolo
{

    /// 统一创建日志器，并按日志级别输出运行信息。
    class LogSystem final
    {
    public:
        /// 列出日志系统支持的严重级别，fatal 会终止当前流程。
        enum class LogLevel : uint8_t
        {
            debug,
            info,
            warn,
            error,
            fatal
        };

    public:
        /// 构造 LogSystem 实例所需的状态。
        LogSystem();
        /// 释放 LogSystem 实例所需的状态。
        ~LogSystem();

        template<typename... TARGS>
        /// 按指定级别格式化并输出日志；fatal 级别会继续抛出异常。
        void log(LogLevel level, TARGS&&... args)
        {
            switch (level)
            {
                case LogLevel::debug:
                    m_logger->debug(std::forward<TARGS>(args)...);
                    break;
                case LogLevel::info:
                    m_logger->info(std::forward<TARGS>(args)...);
                    break;
                case LogLevel::warn:
                    m_logger->warn(std::forward<TARGS>(args)...);
                    break;
                case LogLevel::error:
                    m_logger->error(std::forward<TARGS>(args)...);
                    break;
                case LogLevel::fatal:
                    m_logger->critical(std::forward<TARGS>(args)...);
                    fatalCallback(std::forward<TARGS>(args)...);
                    break;
                default:
                    break;
            }
        }

        template<typename... TARGS>
        /// 格式化致命错误信息并抛出异常，中止当前流程。
        void fatalCallback(TARGS&&... args)
        {
            const std::string format_str = fmt::format(std::forward<TARGS>(args)...);
            throw std::runtime_error(format_str);
        }

    private:
        /// 持有 spdlog 日志器，供各日志级别复用。
        std::shared_ptr<spdlog::logger> m_logger;
    };

} // namespace Piccolo
