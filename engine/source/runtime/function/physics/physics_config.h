#pragma once

#include <cstdint>

#include "core/math/vector3.h"

namespace Piccolo
{
    /// 保存物理配置所需的配置与运行数据。
    class PhysicsConfig
    {
    public:
        // scene setting
        /// 保存最大值刚体数量。
        uint32_t m_max_body_count {10240};
        /// 保存刚体互斥量数量。
        uint32_t m_body_mutex_count {0} ;
        /// 保存最大值刚体。
        uint32_t m_max_body_pairs {65536};
        /// 保存最大值。
        uint32_t m_max_contact_constraints {10240};

        // job setting
        /// 保存最大值任务数量。
        uint32_t m_max_job_count {1024};
        /// 保存最大值数量。
        uint32_t m_max_barrier_count {8};
        /// 保存最大值任务数量。
        uint32_t m_max_concurrent_job_count {4};

        /// 保存重力。
        Vector3 m_gravity {0.f, 0.f, -9.8f};

        /// 保存更新频率。
        float m_update_frequency {60.f};
    };
} // namespace Piccolo
