#pragma once
#include "runtime/core/math/matrix4.h"
#include "runtime/core/math/quaternion.h"
#include "runtime/core/math/vector3.h"
#include "runtime/core/meta/reflection/reflection.h"

namespace Piccolo
{
    REFLECTION_TYPE(Transform)
    /// 保存对象的平移、旋转和缩放，并生成对应的变换矩阵。
    CLASS(Transform, Fields)
    {
        REFLECTION_BODY(Transform);

    public:
        /// 保存当前对象使用的位置。
        Vector3    m_position {Vector3::ZERO};
        /// 保存当前变换的三轴缩放。
        Vector3    m_scale {Vector3::UNIT_SCALE};
        /// 保存当前对象使用的旋转。
        Quaternion m_rotation {Quaternion::IDENTITY};

        /// 构造 Transform 实例所需的状态。
        Transform() = default;
        /// 构造 Transform 实例所需的状态。
        Transform(const Vector3& position, const Quaternion& rotation, const Vector3& scale) :
            m_position {position}, m_scale {scale}, m_rotation {rotation}
        {}

        /// 根据当前平移、旋转和缩放生成变换矩阵。
        Matrix4x4 getMatrix() const
        {
            Matrix4x4 temp;
            temp.makeTransform(m_position, m_scale, m_rotation);
            return temp;
        }
    };
} // namespace Piccolo
