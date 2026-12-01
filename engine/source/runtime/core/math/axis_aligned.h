#pragma once

#include "runtime/core/math/vector3.h"
#include "runtime/core/meta/reflection/reflection.h"
#include <limits>

namespace Piccolo
{
    REFLECTION_TYPE(AxisAlignedBox)
    /// 保存轴对齐包围盒的中心与半尺寸，并计算边界角点。
    CLASS(AxisAlignedBox, Fields)
    {
        REFLECTION_BODY(AxisAlignedBox)
    public:
        /// 构造 AxisAlignedBox 实例所需的状态。
        AxisAlignedBox() {}
        /// 构造 AxisAlignedBox 实例所需的状态。
        AxisAlignedBox(const Vector3& center, const Vector3& half_extent);

        /// 合并当前对象。
        void merge(const Vector3& new_point);
        /// 更新当前对象。
        void update(const Vector3& center, const Vector3& half_extent);

        /// 返回中心点。
        const Vector3& getCenter() const { return m_center; }
        /// 返回半尺寸范围。
        const Vector3& getHalfExtent() const { return m_half_extent; }
        /// 返回边界角点。
        const Vector3& getMinCorner() const { return m_min_corner; }
        /// 返回边界角点。
        const Vector3& getMaxCorner() const { return m_max_corner; }

    private:
        /// 保存当前对象使用的中心点。
        Vector3 m_center {Vector3::ZERO};
        /// 保存当前对象使用的半尺寸范围。
        Vector3 m_half_extent {Vector3::ZERO};

        Vector3 m_min_corner {
            std::numeric_limits<float>::max(), std::numeric_limits<float>::max(), std::numeric_limits<float>::max()};
        Vector3 m_max_corner {
            -std::numeric_limits<float>::max(), -std::numeric_limits<float>::max(), -std::numeric_limits<float>::max()};
    };
} // namespace Piccolo