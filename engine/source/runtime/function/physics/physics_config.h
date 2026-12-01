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
        /// 保存当前对象使用的m_max_body_count 数据。
        uint32_t m_max_body_count {10240};
        /// 保存当前对象使用的m_body_mutex_count 数据。
        uint32_t m_body_mutex_count {0} ;
        /// 保存当前对象使用的m_max_body_pairs 数据。
        uint32_t m_max_body_pairs {65536};
        /// 保存当前对象使用的m_max_contact_constraints 数据。
        uint32_t m_max_contact_constraints {10240};

        // job setting
        /// 保存当前对象使用的m_max_job_count 数据。
        uint32_t m_max_job_count {1024};
        /// 保存当前对象使用的m_max_barrier_count 数据。
        uint32_t m_max_barrier_count {8};
        /// 保存当前对象使用的m_max_concurrent_job_count 数据。
        uint32_t m_max_concurrent_job_count {4};

        /// 保存当前对象使用的m_gravity 数据。
        Vector3 m_gravity {0.f, 0.f, -9.8f};

        /// 保存当前对象使用的m_update_frequency 数据。
        float m_update_frequency {60.f};
    };
} // namespace Piccolo
