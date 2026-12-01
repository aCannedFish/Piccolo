#pragma once

#include "runtime/core/meta/reflection/reflection.h"

#include <algorithm>

namespace Piccolo
{
    // Controls radial darkening in viewport space. A radius of one is half the viewport height.
    REFLECTION_TYPE(VignetteSettings)
    /// 保存VignetteSettings 数据所需的配置与运行数据。
    CLASS(VignetteSettings, Fields)
    {
        REFLECTION_BODY(VignetteSettings);

    public:
        /// 记录m_enabled 数据是否成立或启用。
        bool  m_enabled {false};
        /// 保存当前对象使用的m_strength 数据。
        float m_strength {0.35f};
        /// 保存当前对象使用的m_inner_radius 数据。
        float m_inner_radius {0.5f};
        /// 保存当前对象使用的m_outer_radius 数据。
        float m_outer_radius {1.5f};

        // Keep smoothstep's edges ordered and the attenuation in the range [0, 1].
        /// 执行 sanitize 对应的处理流程。
        void sanitize()
        {
            m_strength     = std::clamp(m_strength, 0.f, 1.f);
            m_inner_radius = std::max(m_inner_radius, 0.f);
            m_outer_radius = std::max(m_outer_radius, m_inner_radius + 0.001f);
        }
    };
} // namespace Piccolo
