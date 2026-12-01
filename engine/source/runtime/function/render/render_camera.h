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
        /// 保存当前对象使用的相机类型。
        RenderCameraType m_current_camera_type {RenderCameraType::Editor};

        /// 保存当前对象使用的Z 数据。
        static const Vector3 X, Y, Z;

        /// 保存当前对象使用的位置。
        Vector3    m_position {0.0f, 0.0f, 0.0f};
        /// 保存当前对象使用的旋转。
        Quaternion m_rotation {Quaternion::IDENTITY};
        /// 保存当前对象使用的旋转。
        Quaternion m_invRotation {Quaternion::IDENTITY};
        /// 保存当前对象使用的m_znear 数据。
        float      m_znear {1000.0f};
        /// 保存当前对象使用的m_zfar 数据。
        float      m_zfar {0.1f};
        /// 保存当前对象使用的m_up_axis 数据。
        Vector3    m_up_axis {Z};

        /// 保存当前对象使用的MIN_FOV 数据。
        static constexpr float MIN_FOV {10.0f};
        /// 保存当前对象使用的MAX_FOV 数据。
        static constexpr float MAX_FOV {89.0f};
        /// 保存当前对象使用的索引。
        static constexpr int   MAIN_VIEW_MATRIX_INDEX {0};

        /// 保存当前流程维护的m_view_matrices 数据集合。
        std::vector<Matrix4x4> m_view_matrices {Matrix4x4::IDENTITY};

        /// 设置相机类型。
        void setCurrentCameraType(RenderCameraType type);
        /// 设置main_view_matrix 数据。
        void setMainViewMatrix(const Matrix4x4& view_matrix, RenderCameraType type = RenderCameraType::Editor);

        /// 移动当前对象。
        void move(Vector3 delta);
        /// 旋转当前对象。
        void rotate(Vector2 delta);
        /// 执行 zoom 对应的处理流程。
        void zoom(float offset);
        /// 执行 lookAt 对应的处理流程。
        void lookAt(const Vector3& position, const Vector3& target, const Vector3& up);

        /// 设置aspect 数据。
        void setAspect(float aspect);
        /// 设置fovx 数据。
        void setFOVx(float fovx) { m_fovx = fovx; }

        /// 执行 position 对应的处理流程。
        Vector3    position() const { return m_position; }
        /// 执行 rotation 对应的处理流程。
        Quaternion rotation() const { return m_rotation; }

        /// 执行 forward 对应的处理流程。
        Vector3   forward() const { return (m_invRotation * Y); }
        /// 执行 up 对应的处理流程。
        Vector3   up() const { return (m_invRotation * Z); }
        /// 执行 right 对应的处理流程。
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
        /// 保存当前对象使用的m_aspect 数据。
        float m_aspect {0.f};
        /// 执行 Degree 对应的处理流程。
        float m_fovx {Degree(89.f).valueDegrees()};
        /// 保存当前对象使用的m_fovy 数据。
        float m_fovy {0.f};

        /// 保存当前对象使用的m_view_matrix_mutex 数据。
        std::mutex m_view_matrix_mutex;
    };

    inline const Vector3 RenderCamera::X = {1.0f, 0.0f, 0.0f};
    inline const Vector3 RenderCamera::Y = {0.0f, 1.0f, 0.0f};
    inline const Vector3 RenderCamera::Z = {0.0f, 0.0f, 1.0f};

} // namespace Piccolo
