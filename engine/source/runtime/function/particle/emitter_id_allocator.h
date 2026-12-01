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
        /// 分配当前对象。
        static ParticleEmitterID alloc();
        /// 重置当前对象。
        static void reset();

    private:
        /// 保存下一个值ID。
        static std::atomic<ParticleEmitterID> m_next_id;
    };
} // namespace Piccolo
