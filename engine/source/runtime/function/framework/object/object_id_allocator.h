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
        /// 执行 alloc 对应的处理流程。
        static GObjectID alloc();

    private:
        /// 保存当前对象使用的m_next_id 数据。
        static std::atomic<GObjectID> m_next_id;
    };
} // namespace Piccolo
