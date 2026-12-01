#pragma once

#include "runtime/core/math/matrix4.h"
#include "runtime/core/math/vector3.h"
#include "runtime/core/math/vector4.h"

#include "runtime/function/render/render_type.h"
#include "interface/rhi.h"

#include <vk_mem_alloc.h>
#include <vulkan/vulkan.h>

namespace Piccolo
{
    static const uint32_t s_point_light_shadow_map_dimension       = 2048;
    static const uint32_t s_directional_light_shadow_map_dimension = 4096;

    // TODO: 64 may not be the best
    static uint32_t const s_mesh_per_drawcall_max_instance_count = 64;
    static uint32_t const s_mesh_vertex_blending_max_joint_count = 1024;
    static uint32_t const s_max_point_light_count                = 15;
    // should sync the macros in "shader_include/constants.h"

    /// 封装 VulkanSceneDirectionalLight 类型相关的数据和操作。
    struct VulkanSceneDirectionalLight
    {
        /// 保存方向。
        Vector3 direction;
        /// 保存方向。
        float   _padding_direction;
        /// 保存颜色。
        Vector3 color;
        /// 保存对齐填充。
        float   _padding_color;
    };

    /// 封装 VulkanScenePointLight 类型相关的数据和操作。
    struct VulkanScenePointLight
    {
        /// 保存位置。
        Vector3 position;
        /// 保存半径。
        float   radius;
        /// 保存强度。
        Vector3 intensity;
        /// 保存对齐填充强度。
        float   _padding_intensity;
    };

    /// 封装 MeshPerframeStorageBufferObject 类型相关的数据和操作。
    struct MeshPerframeStorageBufferObject
    {
        /// 保存图像视图。
        Matrix4x4                   proj_view_matrix;
        /// 保存相机位置。
        Vector3                     camera_position;
        /// 保存相机位置。
        float                       _padding_camera_position;
        /// 保存光源。
        Vector3                     ambient_light;
        /// 保存光源。
        float                       _padding_ambient_light;
        /// 保存光源。
        uint32_t                    point_light_num;
        /// 保存光源。
        uint32_t                    _padding_point_light_num_1;
        /// 保存光源。
        uint32_t                    _padding_point_light_num_2;
        /// 保存光源。
        uint32_t                    _padding_point_light_num_3;
        /// 保存当前对象使用的场景光源列表。
        VulkanScenePointLight       scene_point_lights[s_max_point_light_count];
        /// 保存场景光源。
        VulkanSceneDirectionalLight scene_directional_light;
        /// 保存光源。
        Matrix4x4                   directional_light_proj_view;
    };

    /// 封装 VulkanMeshInstance 类型相关的数据和操作。
    struct VulkanMeshInstance
    {
        /// 标记顶点是否启用。
        float     enable_vertex_blending;
        /// 保存顶点。
        float     _padding_enable_vertex_blending_1;
        /// 保存顶点。
        float     _padding_enable_vertex_blending_2;
        /// 保存顶点。
        float     _padding_enable_vertex_blending_3;
        /// 保存模型矩阵。
        Matrix4x4 model_matrix;
    };

    /// 封装 MeshPerdrawcallStorageBufferObject 类型相关的数据和操作。
    struct MeshPerdrawcallStorageBufferObject
    {
        /// 保存当前对象使用的网格。
        VulkanMeshInstance mesh_instances[s_mesh_per_drawcall_max_instance_count];
    };

    /// 封装 MeshPerdrawcallVertexBlendingStorageBufferObject 类型相关的数据和操作。
    struct MeshPerdrawcallVertexBlendingStorageBufferObject
    {
        /// 保存当前对象使用的关节矩阵。
        Matrix4x4 joint_matrices[s_mesh_vertex_blending_max_joint_count * s_mesh_per_drawcall_max_instance_count];
    };

    /// 封装 MeshPerMaterialUniformBufferObject 类型相关的数据和操作。
    struct MeshPerMaterialUniformBufferObject
    {
        /// 保存系数。
        Vector4 baseColorFactor {0.0f, 0.0f, 0.0f, 0.0f};

        /// 保存金属度系数。
        float metallicFactor    = 0.0f;
        /// 保存粗糙度系数。
        float roughnessFactor   = 0.0f;
        /// 保存法线。
        float normalScale       = 0.0f;
        /// 保存环境遮蔽强度。
        float occlusionStrength = 0.0f;

        /// 保存当前对象使用的系数。
        Vector3  emissiveFactor  = {0.0f, 0.0f, 0.0f};
        /// 记录状态混合是否成立或启用。
        uint32_t is_blend        = 0;
        /// 记录状态双面标记面剔除是否成立或启用。
        uint32_t is_double_sided = 0;
    };

    /// 封装 MeshPointLightShadowPerframeStorageBufferObject 类型相关的数据和操作。
    struct MeshPointLightShadowPerframeStorageBufferObject
    {
        /// 保存光源。
        uint32_t point_light_num;
        /// 保存光源。
        uint32_t _padding_point_light_num_1;
        /// 保存光源。
        uint32_t _padding_point_light_num_2;
        /// 保存光源。
        uint32_t _padding_point_light_num_3;
        /// 保存当前对象使用的光源列表位置半径。
        Vector4  point_lights_position_and_radius[s_max_point_light_count];
    };

    /// 封装 MeshPointLightShadowPerdrawcallStorageBufferObject 类型相关的数据和操作。
    struct MeshPointLightShadowPerdrawcallStorageBufferObject
    {
        /// 保存当前对象使用的网格。
        VulkanMeshInstance mesh_instances[s_mesh_per_drawcall_max_instance_count];
    };

    /// 封装 MeshPointLightShadowPerdrawcallVertexBlendingStorageBufferObject 类型相关的数据和操作。
    struct MeshPointLightShadowPerdrawcallVertexBlendingStorageBufferObject
    {
        /// 保存当前对象使用的关节矩阵。
        Matrix4x4 joint_matrices[s_mesh_vertex_blending_max_joint_count * s_mesh_per_drawcall_max_instance_count];
    };

    /// 封装 MeshDirectionalLightShadowPerframeStorageBufferObject 类型相关的数据和操作。
    struct MeshDirectionalLightShadowPerframeStorageBufferObject
    {
        /// 保存光源。
        Matrix4x4 light_proj_view;
    };

    /// 封装 MeshDirectionalLightShadowPerdrawcallStorageBufferObject 类型相关的数据和操作。
    struct MeshDirectionalLightShadowPerdrawcallStorageBufferObject
    {
        /// 保存当前对象使用的网格。
        VulkanMeshInstance mesh_instances[s_mesh_per_drawcall_max_instance_count];
    };

    /// 封装 MeshDirectionalLightShadowPerdrawcallVertexBlendingStorageBufferObject 类型相关的数据和操作。
    struct MeshDirectionalLightShadowPerdrawcallVertexBlendingStorageBufferObject
    {
        /// 保存当前对象使用的关节矩阵。
        Matrix4x4 joint_matrices[s_mesh_vertex_blending_max_joint_count * s_mesh_per_drawcall_max_instance_count];
    };

    /// 封装 AxisStorageBufferObject 类型相关的数据和操作。
    struct AxisStorageBufferObject
    {
        /// 定义单位值常量。
        Matrix4x4 model_matrix  = Matrix4x4::IDENTITY;
        /// 保存当前对象使用的选中项坐标轴。
        uint32_t  selected_axis = 3;
    };

    /// 封装 ParticleBillboardPerframeStorageBufferObject 类型相关的数据和操作。
    struct ParticleBillboardPerframeStorageBufferObject
    {
        /// 保存图像视图。
        Matrix4x4 proj_view_matrix;
        /// 保存方向。
        Vector3   right_direction;
        /// 保存位置。
        float     _padding_right_position;
        /// 保存方向。
        Vector3   up_direction;
        /// 保存方向。
        float     _padding_up_direction;
        /// 保存方向。
        Vector3   foward_direction;
        /// 保存位置。
        float     _padding_forward_position;
    };

    /// 封装 ParticleCollisionPerframeStorageBufferObject 类型相关的数据和操作。
    struct ParticleCollisionPerframeStorageBufferObject
    {
        /// 保存图像视图。
        Matrix4x4 view_matrix;
        /// 保存图像视图。
        Matrix4x4 proj_view_matrix;
        /// 保存逆矩阵。
        Matrix4x4 proj_inv_matrix;
    };

    // TODO: 4096 may not be the best
    static constexpr int s_particle_billboard_buffer_size = 4096;
    /// 封装 ParticleBillboardPerdrawcallStorageBufferObject 类型相关的数据和操作。
    struct ParticleBillboardPerdrawcallStorageBufferObject
    {
        /// 保存当前对象使用的位置。
        Vector4 positions[s_particle_billboard_buffer_size];
        /// 保存当前对象使用的sizes 数据。
        Vector4 sizes[s_particle_billboard_buffer_size];
        /// 保存当前对象使用的colors 数据。
        Vector4 colors[s_particle_billboard_buffer_size];
    };

    /// 封装 MeshInefficientPickPerframeStorageBufferObject 类型相关的数据和操作。
    struct MeshInefficientPickPerframeStorageBufferObject
    {
        /// 保存图像视图。
        Matrix4x4 proj_view_matrix;
        /// 保存渲染目标宽度。
        uint32_t  rt_width;
        /// 保存渲染目标高度。
        uint32_t  rt_height;
    };

    /// 封装 MeshInefficientPickPerdrawcallStorageBufferObject 类型相关的数据和操作。
    struct MeshInefficientPickPerdrawcallStorageBufferObject
    {
        /// 保存当前对象使用的模型矩阵矩阵。
        Matrix4x4 model_matrices[s_mesh_per_drawcall_max_instance_count];
        /// 保存当前对象使用的节点。
        uint32_t  node_ids[s_mesh_per_drawcall_max_instance_count];
        /// 记录开关顶点是否成立或启用。
        float     enable_vertex_blendings[s_mesh_per_drawcall_max_instance_count];
    };

    /// 封装 MeshInefficientPickPerdrawcallVertexBlendingStorageBufferObject 类型相关的数据和操作。
    struct MeshInefficientPickPerdrawcallVertexBlendingStorageBufferObject
    {
        /// 保存当前对象使用的关节矩阵。
        Matrix4x4 joint_matrices[s_mesh_vertex_blending_max_joint_count * s_mesh_per_drawcall_max_instance_count];
    };

    // mesh
    /// 封装 VulkanMesh 类型相关的数据和操作。
    struct VulkanMesh
    {
        /// 标记顶点是否启用。
        bool enable_vertex_blending;

        /// 保存网格顶点。
        uint32_t mesh_vertex_count;

        /// 持有网格顶点位置缓冲区的引用或句柄。
        RHIBuffer*    mesh_vertex_position_buffer;
        /// 保存网格顶点位置缓冲区。
        VmaAllocation mesh_vertex_position_buffer_allocation;

        /// 持有网格顶点缓冲区的引用或句柄。
        RHIBuffer*    mesh_vertex_varying_enable_blending_buffer;
        /// 保存网格顶点缓冲区。
        VmaAllocation mesh_vertex_varying_enable_blending_buffer_allocation;

        /// 持有网格顶点缓冲区的引用或句柄。
        RHIBuffer*    mesh_vertex_joint_binding_buffer;
        /// 保存网格顶点缓冲区。
        VmaAllocation mesh_vertex_joint_binding_buffer_allocation;

        /// 持有网格顶点描述符的引用或句柄。
        RHIDescriptorSet* mesh_vertex_blending_descriptor_set;

        /// 持有网格顶点缓冲区的引用或句柄。
        RHIBuffer*    mesh_vertex_varying_buffer;
        /// 保存网格顶点缓冲区。
        VmaAllocation mesh_vertex_varying_buffer_allocation;

        /// 保存网格索引。
        uint32_t mesh_index_count;

        /// 持有网格索引缓冲区的引用或句柄。
        RHIBuffer*    mesh_index_buffer;
        /// 保存网格索引缓冲区。
        VmaAllocation mesh_index_buffer_allocation;
    };

    // material
    /// 封装 VulkanPBRMaterial 类型相关的数据和操作。
    struct VulkanPBRMaterial
    {
        /// 持有纹理图像的引用或句柄。
        RHIImage*       base_color_texture_image;
        /// 持有图像的引用或句柄。
        RHIImageView*   base_color_image_view;
        /// 保存图像。
        VmaAllocation   base_color_image_allocation;

        /// 持有纹理图像的引用或句柄。
        RHIImage*       metallic_roughness_texture_image;
        /// 持有图像的引用或句柄。
        RHIImageView*   metallic_roughness_image_view;
        /// 保存图像。
        VmaAllocation   metallic_roughness_image_allocation;

        /// 持有法线纹理图像的引用或句柄。
        RHIImage*       normal_texture_image;
        /// 持有法线图像的引用或句柄。
        RHIImageView*   normal_image_view;
        /// 保存法线图像。
        VmaAllocation   normal_image_allocation;

        /// 持有纹理图像的引用或句柄。
        RHIImage*       occlusion_texture_image;
        /// 持有图像的引用或句柄。
        RHIImageView*   occlusion_image_view;
        /// 保存图像。
        VmaAllocation   occlusion_image_allocation;

        /// 持有纹理图像的引用或句柄。
        RHIImage*       emissive_texture_image;
        /// 持有图像的引用或句柄。
        RHIImageView*   emissive_image_view;
        /// 保存图像。
        VmaAllocation   emissive_image_allocation;

        /// 持有材质缓冲区的引用或句柄。
        RHIBuffer*      material_uniform_buffer;
        /// 保存材质缓冲区。
        VmaAllocation   material_uniform_buffer_allocation;

        /// 持有材质描述符的引用或句柄。
        RHIDescriptorSet* material_descriptor_set;
    };

    // nodes
    /// 封装 RenderMeshNode 类型相关的数据和操作。
    struct RenderMeshNode
    {
        /// 持有模型矩阵的引用或句柄。
        const Matrix4x4*   model_matrix {nullptr};
        /// 持有关节矩阵的引用或句柄。
        const Matrix4x4*   joint_matrices {nullptr};
        /// 保存关节数量。
        uint32_t           joint_count {0};
        /// 持有网格的引用或句柄。
        VulkanMesh*        ref_mesh {nullptr};
        /// 持有材质的引用或句柄。
        VulkanPBRMaterial* ref_material {nullptr};
        /// 保存节点。
        uint32_t           node_id;
        /// 标记顶点是否启用。
        bool               enable_vertex_blending {false};
    };

    /// 封装 RenderAxisNode 类型相关的数据和操作。
    struct RenderAxisNode
    {
        /// 保存模型矩阵。
        Matrix4x4   model_matrix {Matrix4x4::IDENTITY};
        /// 持有网格的引用或句柄。
        VulkanMesh* ref_mesh {nullptr};
        /// 保存节点。
        uint32_t    node_id;
        /// 标记顶点是否启用。
        bool        enable_vertex_blending {false};
    };

    /// 封装 TextureDataToUpdate 类型相关的数据和操作。
    struct TextureDataToUpdate
    {
        /// 持有图像的引用或句柄。
        void*              base_color_image_pixels;
        /// 保存图像。
        uint32_t           base_color_image_width;
        /// 保存图像。
        uint32_t           base_color_image_height;
        /// 保存图像。
        RHIFormat base_color_image_format;
        /// 持有图像的引用或句柄。
        void*              metallic_roughness_image_pixels;
        /// 保存图像。
        uint32_t           metallic_roughness_image_width;
        /// 保存图像。
        uint32_t           metallic_roughness_image_height;
        /// 保存图像。
        RHIFormat metallic_roughness_image_format;
        /// 持有法线图像的引用或句柄。
        void*              normal_roughness_image_pixels;
        /// 保存法线图像。
        uint32_t           normal_roughness_image_width;
        /// 保存法线图像。
        uint32_t           normal_roughness_image_height;
        /// 保存法线图像。
        RHIFormat normal_roughness_image_format;
        /// 持有图像的引用或句柄。
        void*              occlusion_image_pixels;
        /// 保存图像。
        uint32_t           occlusion_image_width;
        /// 保存图像。
        uint32_t           occlusion_image_height;
        /// 保存图像。
        RHIFormat occlusion_image_format;
        /// 持有图像的引用或句柄。
        void*              emissive_image_pixels;
        /// 保存图像。
        uint32_t           emissive_image_width;
        /// 保存图像。
        uint32_t           emissive_image_height;
        /// 保存图像。
        RHIFormat emissive_image_format;
        /// 持有材质的引用或句柄。
        VulkanPBRMaterial* now_material;
    };
} // namespace Piccolo
