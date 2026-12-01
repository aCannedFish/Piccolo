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
        /// 保存实例。
        uint32_t  m_instance_id {0};
        /// 保存模型矩阵。
        Matrix4x4 m_model_matrix {Matrix4x4::IDENTITY};

        // mesh
        /// 保存网格资产。
        size_t                 m_mesh_asset_id {0};
        /// 标记顶点是否启用。
        bool                   m_enable_vertex_blending {false};
        /// 保存关节矩阵集合。
        std::vector<Matrix4x4> m_joint_matrices;
        /// 保存包围盒包围盒。
        AxisAlignedBox         m_bounding_box;

        // material
        /// 保存材质资产。
        size_t  m_material_asset_id {0};
        /// 标记混合是否启用。
        bool    m_blend {false};
        /// 标记双面标记面剔除是否启用。
        bool    m_double_sided {false};
        /// 保存系数。
        Vector4 m_base_color_factor {1.0f, 1.0f, 1.0f, 1.0f};
        /// 保存金属度系数。
        float   m_metallic_factor {1.0f};
        /// 保存粗糙度系数。
        float   m_roughness_factor {1.0f};
        /// 保存法线。
        float   m_normal_scale {1.0f};
        /// 保存环境遮蔽强度。
        float   m_occlusion_strength {1.0f};
        /// 保存系数。
        Vector3 m_emissive_factor {0.0f, 0.0f, 0.0f};
    };
} // namespace Piccolo
