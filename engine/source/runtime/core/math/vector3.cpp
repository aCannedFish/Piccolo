#include "runtime/core/math/vector3.h"

namespace Piccolo
{
    /// 定义 ZERO 静态常量。
    const Vector3 Vector3::ZERO(0, 0, 0);
    /// 定义 UNIT_X 静态常量。
    const Vector3 Vector3::UNIT_X(1, 0, 0);
    /// 定义 UNIT_Y 静态常量。
    const Vector3 Vector3::UNIT_Y(0, 1, 0);
    /// 定义 UNIT_Z 静态常量。
    const Vector3 Vector3::UNIT_Z(0, 0, 1);
    /// 定义 NEGATIVE_UNIT_X 静态常量。
    const Vector3 Vector3::NEGATIVE_UNIT_X(-1, 0, 0);
    /// 定义 NEGATIVE_UNIT_Y 静态常量。
    const Vector3 Vector3::NEGATIVE_UNIT_Y(0, -1, 0);
    /// 定义 NEGATIVE_UNIT_Z 静态常量。
    const Vector3 Vector3::NEGATIVE_UNIT_Z(0, 0, -1);
    /// 定义 UNIT_SCALE 静态常量。
    const Vector3 Vector3::UNIT_SCALE(1, 1, 1);
} // namespace Piccolo
