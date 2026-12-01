#pragma once

#include "runtime/core/math/math_headers.h"

#include <mutex>

namespace Piccolo
{
    /// 列出渲染相机类型可使用的离散取值。
    enum class RenderCameraType : int
    {
        Editor,
        Motor
    };

    /// 封装 RenderCamera 类型相关的数据和操作。
    class RenderCamera
    {
    public:
        /// 保存相机类型。
        RenderCameraType m_current_camera_type {RenderCameraType::Editor};

        /// 保存Z 分量。
        static const Vector3 X, Y, Z;

        /// 保存位置。
        Vector3    m_position {0.0f, 0.0f, 0.0f};
        /// 保存旋转。
        Quaternion m_rotation {Quaternion::IDENTITY};
        /// 保存旋转。
        Quaternion m_invRotation {Quaternion::IDENTITY};
        /// 保存近裁剪面。
        float      m_znear {1000.0f};
        /// 保存远裁剪面。
        float      m_zfar {0.1f};
        /// 保存坐标轴。
        Vector3    m_up_axis {Z};

        /// 保存最小值视场角。
        static constexpr float MIN_FOV {10.0f};
        /// 保存最大值视场角。
        static constexpr float MAX_FOV {89.0f};
        /// 保存索引。
        static constexpr int   MAIN_VIEW_MATRIX_INDEX {0};

        /// 保存图像视图矩阵集合。
        std::vector<Matrix4x4> m_view_matrices {Matrix4x4::IDENTITY};

        /// 设置相机类型。
        void setCurrentCameraType(RenderCameraType type);
        /// 设置main_view_matrix 数据。
        void setMainViewMatrix(const Matrix4x4& view_matrix, RenderCameraType type = RenderCameraType::Editor);

        /// 移动当前对象。
        void move(Vector3 delta);
        /// 旋转当前对象。
        void rotate(Vector2 delta);
        /// 调整相机视场角并限制在合法范围。
        void zoom(float offset);
        /// 设置观察at 数据。
        void lookAt(const Vector3& position, const Vector3& target, const Vector3& up);

        /// 设置aspect 数据。
        void setAspect(float aspect);
        /// 设置fovx 数据。
        void setFOVx(float fovx) { m_fovx = fovx; }

        /// 返回相机或节点当前位置。
        Vector3    position() const { return m_position; }
        /// 返回当前旋转四元数。
        Quaternion rotation() const { return m_rotation; }

        /// 返回相机当前的前方向。
        Vector3   forward() const { return (m_invRotation * Y); }
        /// 返回相机当前的上方向。
        Vector3   up() const { return (m_invRotation * Z); }
        /// 返回相机当前的右方向。
        Vector3   right() const { return (m_invRotation * X); }
        /// 返回fov 数据。
        Vector2   getFOV() const { return {m_fovx, m_fovy}; }
        /// 返回view_matrix 数据。
        Matrix4x4 getViewMatrix();
        /// 返回pers_proj_matrix 数据。
        Matrix4x4 getPersProjMatrix() const;
        /// 返回look_at_matrix 数据。
        Matrix4x4 getLookAtMatrix() const { return Math::makeLookAtMatrix(position(), position() + forward(), up()); }
        /// 返回fov_ydeprecated 数据。
        float     getFovYDeprecated() const { return m_fovy; }

    protected:
        /// 保存宽高比。
        float m_aspect {0.f};
        /// 以角度制构造角度值。
        float m_fovx {Degree(89.f).valueDegrees()};
        /// 保存垂直视场角。
        float m_fovy {0.f};

        /// 保存图像视图互斥量。
        std::mutex m_view_matrix_mutex;
    };

    inline const Vector3 RenderCamera::X = {1.0f, 0.0f, 0.0f};
    inline const Vector3 RenderCamera::Y = {0.0f, 1.0f, 0.0f};
    inline const Vector3 RenderCamera::Z = {0.0f, 0.0f, 1.0f};

} // namespace Piccolo
