#pragma once
#include "runtime/core/meta/reflection/reflection.h"

#include "runtime/core/math/vector3.h"

namespace Piccolo
{
    REFLECTION_TYPE(Color)
    /// 保存线性颜色的红、绿、蓝和透明度分量。
    CLASS(Color, Fields)
    {
        REFLECTION_BODY(Color);

    public:
        /// 保存红色分量。
        float r;
        /// 保存绿色分量。
        float g;
        /// 保存蓝色分量。
        float b;

        /// 把 RGB 分量转换为三维向量，便于上传着色器常量。
        Vector3 toVector3() const { return Vector3(r, g, b); }
    };
}
