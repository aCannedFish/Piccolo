#include "runtime/core/math/axis_aligned.h"

namespace Piccolo
{
    /// 构造 AxisAlignedBox 实例所需的状态。
    AxisAlignedBox::AxisAlignedBox(const Vector3& center, const Vector3& half_extent) { update(center, half_extent); }

    /// 合并当前对象。
    void AxisAlignedBox::merge(const Vector3& new_point)
    {
        m_min_corner.makeFloor(new_point);
        m_max_corner.makeCeil(new_point);

        m_center      = 0.5f * (m_min_corner + m_max_corner);
        m_half_extent = m_center - m_min_corner;
    }

    /// 更新当前对象。
    void AxisAlignedBox::update(const Vector3& center, const Vector3& half_extent)
    {
        m_center      = center;
        m_half_extent = half_extent;
        m_min_corner  = center - half_extent;
        m_max_corner  = center + half_extent;
    }

} // namespace Piccolo