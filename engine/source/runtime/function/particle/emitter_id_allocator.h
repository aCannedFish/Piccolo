#pragma once

#include <atomic>
#include <limits>

namespace Piccolo
{
    using ParticleEmitterID = std::size_t;

    constexpr ParticleEmitterID k_invalid_particke_emmiter_id = std::numeric_limits<std::size_t>::max();

    /// 封装 ParticleEmitterIDAllocator 类型相关的数据和操作。
    class ParticleEmitterIDAllocator
    {
    public:
        /// 执行 alloc 对应的处理流程。
        static ParticleEmitterID alloc();
        /// 重置当前对象。
        static void reset();

    private:
        /// 保存当前对象使用的m_next_id 数据。
        static std::atomic<ParticleEmitterID> m_next_id;
    };
} // namespace Piccolo
