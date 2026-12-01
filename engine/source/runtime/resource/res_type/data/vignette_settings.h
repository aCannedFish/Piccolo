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
        /// 标记启用状态是否启用。
        bool  m_enabled {false};
        /// 保存强度。
        float m_strength {0.35f};
        /// 保存半径。
        float m_inner_radius {0.5f};
        /// 保存半径。
        float m_outer_radius {1.5f};

        // Keep smoothstep's edges ordered and the attenuation in the range [0, 1].
        /// 限制配置参数范围，并保证内外半径顺序有效。
        void sanitize()
        {
            m_strength     = std::clamp(m_strength, 0.f, 1.f);
            m_inner_radius = std::max(m_inner_radius, 0.f);
            m_outer_radius = std::max(m_outer_radius, m_inner_radius + 0.001f);
        }
    };
} // namespace Piccolo
