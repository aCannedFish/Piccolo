#pragma once

#include "runtime/core/math/axis_aligned.h"
#include "runtime/core/math/matrix4.h"

#include <cstdint>
#include <vector>

namespace Piccolo
{
    /// 封装 RenderEntity 类型相关的数据和操作。
    class RenderEntity
    {
    public:
        /// 保存当前对象使用的实例。
        uint32_t  m_instance_id {0};
        /// 保存当前对象使用的m_model_matrix 数据。
        Matrix4x4 m_model_matrix {Matrix4x4::IDENTITY};

        // mesh
        /// 保存当前对象使用的网格资产。
        size_t                 m_mesh_asset_id {0};
        /// 记录顶点是否成立或启用。
        bool                   m_enable_vertex_blending {false};
        /// 保存当前流程维护的m_joint_matrices 数据集合。
        std::vector<Matrix4x4> m_joint_matrices;
        /// 保存当前对象使用的m_bounding_box 数据。
        AxisAlignedBox         m_bounding_box;

        // material
        /// 保存当前对象使用的材质资产。
        size_t  m_material_asset_id {0};
        /// 记录m_blend 数据是否成立或启用。
        bool    m_blend {false};
        /// 记录m_double_sided 数据是否成立或启用。
        bool    m_double_sided {false};
        /// 保存当前对象使用的m_base_color_factor 数据。
        Vector4 m_base_color_factor {1.0f, 1.0f, 1.0f, 1.0f};
        /// 保存当前对象使用的m_metallic_factor 数据。
        float   m_metallic_factor {1.0f};
        /// 保存当前对象使用的m_roughness_factor 数据。
        float   m_roughness_factor {1.0f};
        /// 保存当前对象使用的法线。
        float   m_normal_scale {1.0f};
        /// 保存当前对象使用的m_occlusion_strength 数据。
        float   m_occlusion_strength {1.0f};
        /// 保存当前对象使用的m_emissive_factor 数据。
        Vector3 m_emissive_factor {0.0f, 0.0f, 0.0f};
    };
} // namespace Piccolo
