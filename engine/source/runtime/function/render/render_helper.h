#pragma once

#include "runtime/core/math/vector3.h"
#include "runtime/core/math/vector4.h"

namespace Piccolo
{
    /// 封装 RenderScene 类型相关的数据和操作。
    class RenderScene;
    /// 封装 RenderCamera 类型相关的数据和操作。
    class RenderCamera;

    /// 把数值向上对齐到指定倍数。
    static inline uint32_t roundUp(uint32_t value, uint32_t alignment)
    {
        uint32_t temp = value + alignment - static_cast<uint32_t>(1);
        return (temp - temp % alignment);
    }

    // TODO: support cluster lighting
    /// 封装 ClusterFrustum 类型相关的数据和操作。
    struct ClusterFrustum
    {
        // we don't consider the near and far plane currently
        /// 保存平面。
        Vector4 m_plane_right;
        /// 保存平面左方向。
        Vector4 m_plane_left;
        /// 保存平面。
        Vector4 m_plane_top;
        /// 保存平面。
        Vector4 m_plane_bottom;
        /// 保存平面近裁剪面。
        Vector4 m_plane_near;
        /// 保存平面远裁剪面。
        Vector4 m_plane_far;
    };

    /// 封装 BoundingBox 类型相关的数据和操作。
    struct BoundingBox
    {
        /// 返回两个输入值中的较大值。
        Vector3 min_bound {std::numeric_limits<float>::max(),
                           std::numeric_limits<float>::max(),
                           std::numeric_limits<float>::max()};
        Vector3 max_bound {std::numeric_limits<float>::min(),
                           std::numeric_limits<float>::min(),
                           std::numeric_limits<float>::min()};

        BoundingBox() {}

        BoundingBox(const Vector3& minv, const Vector3& maxv)
        {
            min_bound = minv;
            max_bound = maxv;
        }

        void merge(const BoundingBox& rhs)
        {
            min_bound.makeFloor(rhs.min_bound);
            max_bound.makeCeil(rhs.max_bound);
        }

        void merge(const Vector3& point)
        {
            min_bound.makeFloor(point);
            max_bound.makeCeil(point);
        }
    };

    /// 封装 BoundingSphere 类型相关的数据和操作。
    struct BoundingSphere
    {
        /// 保存中心点。
        Vector3   m_center;
        /// 保存半径。
        float     m_radius;
    };

    /// 封装 FrustumPoints 类型相关的数据和操作。
    struct FrustumPoints
    {
        /// 保存视锥点。
        Vector3 m_frustum_points;
    };

    /// 创建cluster_frustum_from_matrix 数据。
    ClusterFrustum CreateClusterFrustumFromMatrix(Matrix4x4 mat,
                                                  float     x_left,
                                                  float     x_right,
                                                  float     y_top,
                                                  float     y_bottom,
                                                  float     z_near,
                                                  float     z_far);

    /// 检查轴对齐包围盒是否与分块视锥相交。
    bool TiledFrustumIntersectBox(ClusterFrustum const& f, BoundingBox const& b);

    /// 把包围盒按模型矩阵变换到目标空间。
    BoundingBox BoundingBoxTransform(BoundingBox const& b, Matrix4x4 const& m);

    /// 检查轴对齐包围盒是否与球体相交。
    bool BoxIntersectsWithSphere(BoundingBox const& b, BoundingSphere const& s);

    /// 计算光源相机。
    Matrix4x4 CalculateDirectionalLightCamera(RenderScene& scene, RenderCamera& camera);
} // namespace Piccolo
