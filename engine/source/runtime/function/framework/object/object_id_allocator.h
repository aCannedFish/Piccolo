#pragma once

#include <atomic>
#include <limits>

namespace Piccolo
{
    using GObjectID = std::size_t;

    constexpr GObjectID k_invalid_gobject_id = std::numeric_limits<std::size_t>::max();

    /// 封装 ObjectIDAllocator 类型相关的数据和操作。
    class ObjectIDAllocator
    {
    public:
        /// 分配当前对象。
        static GObjectID alloc();

    private:
        /// 保存下一个值ID。
        static std::atomic<GObjectID> m_next_id;
    };
} // namespace Piccolo
