#pragma once

#include "runtime/core/math/vector3.h"
#include "runtime/core/math/vector4.h"

namespace Piccolo
{
    /// 封装 RenderScene 类型相关的数据和操作。
    class RenderScene;
    /// 封装 RenderCamera 类型相关的数据和操作。
    class RenderCamera;

    /// 执行 roundUp 对应的处理流程。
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
        /// 保存当前对象使用的m_plane_right 数据。
        Vector4 m_plane_right;
        /// 保存当前对象使用的m_plane_left 数据。
        Vector4 m_plane_left;
        /// 保存当前对象使用的m_plane_top 数据。
        Vector4 m_plane_top;
        /// 保存当前对象使用的m_plane_bottom 数据。
        Vector4 m_plane_bottom;
        /// 保存当前对象使用的m_plane_near 数据。
        Vector4 m_plane_near;
        /// 保存当前对象使用的m_plane_far 数据。
        Vector4 m_plane_far;
    };

    /// 封装 BoundingBox 类型相关的数据和操作。
    struct BoundingBox
    {
        /// 执行 max 对应的处理流程。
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
        /// 保存当前对象使用的中心点。
        Vector3   m_center;
        /// 保存当前对象使用的m_radius 数据。
        float     m_radius;
    };

    /// 封装 FrustumPoints 类型相关的数据和操作。
    struct FrustumPoints
    {
        /// 保存当前对象使用的m_frustum_points 数据。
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

    /// 执行 TiledFrustumIntersectBox 对应的处理流程。
    bool TiledFrustumIntersectBox(ClusterFrustum const& f, BoundingBox const& b);

    /// 执行 BoundingBoxTransform 对应的处理流程。
    BoundingBox BoundingBoxTransform(BoundingBox const& b, Matrix4x4 const& m);

    /// 执行 BoxIntersectsWithSphere 对应的处理流程。
    bool BoxIntersectsWithSphere(BoundingBox const& b, BoundingSphere const& s);

    /// 计算光源相机。
    Matrix4x4 CalculateDirectionalLightCamera(RenderScene& scene, RenderCamera& camera);
} // namespace Piccolo
