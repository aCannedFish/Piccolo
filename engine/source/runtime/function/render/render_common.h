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
        /// 保存当前对象使用的方向。
        Vector3 direction;
        /// 保存当前对象使用的方向。
        float   _padding_direction;
        /// 保存当前对象使用的color 数据。
        Vector3 color;
        /// 保存当前对象使用的_padding_color 数据。
        float   _padding_color;
    };

    /// 封装 VulkanScenePointLight 类型相关的数据和操作。
    struct VulkanScenePointLight
    {
        /// 保存当前对象使用的位置。
        Vector3 position;
        /// 保存当前对象使用的radius 数据。
        float   radius;
        /// 保存当前对象使用的intensity 数据。
        Vector3 intensity;
        /// 保存当前对象使用的_padding_intensity 数据。
        float   _padding_intensity;
    };

    /// 封装 MeshPerframeStorageBufferObject 类型相关的数据和操作。
    struct MeshPerframeStorageBufferObject
    {
        /// 保存当前对象使用的proj_view_matrix 数据。
        Matrix4x4                   proj_view_matrix;
        /// 保存当前对象使用的相机位置。
        Vector3                     camera_position;
        /// 保存当前对象使用的相机位置。
        float                       _padding_camera_position;
        /// 保存当前对象使用的光源。
        Vector3                     ambient_light;
        /// 保存当前对象使用的光源。
        float                       _padding_ambient_light;
        /// 保存当前对象使用的光源。
        uint32_t                    point_light_num;
        /// 保存当前对象使用的光源。
        uint32_t                    _padding_point_light_num_1;
        /// 保存当前对象使用的光源。
        uint32_t                    _padding_point_light_num_2;
        /// 保存当前对象使用的光源。
        uint32_t                    _padding_point_light_num_3;
        VulkanScenePointLight       scene_point_lights[s_max_point_light_count];
        /// 保存当前对象使用的场景光源。
        VulkanSceneDirectionalLight scene_directional_light;
        /// 保存当前对象使用的光源。
        Matrix4x4                   directional_light_proj_view;
    };

    /// 封装 VulkanMeshInstance 类型相关的数据和操作。
    struct VulkanMeshInstance
    {
        /// 记录顶点是否成立或启用。
        float     enable_vertex_blending;
        /// 保存当前对象使用的顶点。
        float     _padding_enable_vertex_blending_1;
        /// 保存当前对象使用的顶点。
        float     _padding_enable_vertex_blending_2;
        /// 保存当前对象使用的顶点。
        float     _padding_enable_vertex_blending_3;
        /// 保存当前对象使用的model_matrix 数据。
        Matrix4x4 model_matrix;
    };

    /// 封装 MeshPerdrawcallStorageBufferObject 类型相关的数据和操作。
    struct MeshPerdrawcallStorageBufferObject
    {
        VulkanMeshInstance mesh_instances[s_mesh_per_drawcall_max_instance_count];
    };

    /// 封装 MeshPerdrawcallVertexBlendingStorageBufferObject 类型相关的数据和操作。
    struct MeshPerdrawcallVertexBlendingStorageBufferObject
    {
        Matrix4x4 joint_matrices[s_mesh_vertex_blending_max_joint_count * s_mesh_per_drawcall_max_instance_count];
    };

    /// 封装 MeshPerMaterialUniformBufferObject 类型相关的数据和操作。
    struct MeshPerMaterialUniformBufferObject
    {
        /// 保存当前对象使用的baseColorFactor 数据。
        Vector4 baseColorFactor {0.0f, 0.0f, 0.0f, 0.0f};

        /// 保存当前对象使用的f 数据。
        float metallicFactor    = 0.0f;
        /// 保存当前对象使用的f 数据。
        float roughnessFactor   = 0.0f;
        /// 保存当前对象使用的f 数据。
        float normalScale       = 0.0f;
        /// 保存当前对象使用的f 数据。
        float occlusionStrength = 0.0f;

        Vector3  emissiveFactor  = {0.0f, 0.0f, 0.0f};
        uint32_t is_blend        = 0;
        uint32_t is_double_sided = 0;
    };

    /// 封装 MeshPointLightShadowPerframeStorageBufferObject 类型相关的数据和操作。
    struct MeshPointLightShadowPerframeStorageBufferObject
    {
        /// 保存当前对象使用的光源。
        uint32_t point_light_num;
        /// 保存当前对象使用的光源。
        uint32_t _padding_point_light_num_1;
        /// 保存当前对象使用的光源。
        uint32_t _padding_point_light_num_2;
        /// 保存当前对象使用的光源。
        uint32_t _padding_point_light_num_3;
        Vector4  point_lights_position_and_radius[s_max_point_light_count];
    };

    /// 封装 MeshPointLightShadowPerdrawcallStorageBufferObject 类型相关的数据和操作。
    struct MeshPointLightShadowPerdrawcallStorageBufferObject
    {
        VulkanMeshInstance mesh_instances[s_mesh_per_drawcall_max_instance_count];
    };

    /// 封装 MeshPointLightShadowPerdrawcallVertexBlendingStorageBufferObject 类型相关的数据和操作。
    struct MeshPointLightShadowPerdrawcallVertexBlendingStorageBufferObject
    {
        Matrix4x4 joint_matrices[s_mesh_vertex_blending_max_joint_count * s_mesh_per_drawcall_max_instance_count];
    };

    /// 封装 MeshDirectionalLightShadowPerframeStorageBufferObject 类型相关的数据和操作。
    struct MeshDirectionalLightShadowPerframeStorageBufferObject
    {
        /// 保存当前对象使用的光源。
        Matrix4x4 light_proj_view;
    };

    /// 封装 MeshDirectionalLightShadowPerdrawcallStorageBufferObject 类型相关的数据和操作。
    struct MeshDirectionalLightShadowPerdrawcallStorageBufferObject
    {
        VulkanMeshInstance mesh_instances[s_mesh_per_drawcall_max_instance_count];
    };

    /// 封装 MeshDirectionalLightShadowPerdrawcallVertexBlendingStorageBufferObject 类型相关的数据和操作。
    struct MeshDirectionalLightShadowPerdrawcallVertexBlendingStorageBufferObject
    {
        Matrix4x4 joint_matrices[s_mesh_vertex_blending_max_joint_count * s_mesh_per_drawcall_max_instance_count];
    };

    /// 封装 AxisStorageBufferObject 类型相关的数据和操作。
    struct AxisStorageBufferObject
    {
        /// 定义单位值常量。
        Matrix4x4 model_matrix  = Matrix4x4::IDENTITY;
        uint32_t  selected_axis = 3;
    };

    /// 封装 ParticleBillboardPerframeStorageBufferObject 类型相关的数据和操作。
    struct ParticleBillboardPerframeStorageBufferObject
    {
        /// 保存当前对象使用的proj_view_matrix 数据。
        Matrix4x4 proj_view_matrix;
        /// 保存当前对象使用的方向。
        Vector3   right_direction;
        /// 保存当前对象使用的位置。
        float     _padding_right_position;
        /// 保存当前对象使用的方向。
        Vector3   up_direction;
        /// 保存当前对象使用的方向。
        float     _padding_up_direction;
        /// 保存当前对象使用的方向。
        Vector3   foward_direction;
        /// 保存当前对象使用的位置。
        float     _padding_forward_position;
    };

    /// 封装 ParticleCollisionPerframeStorageBufferObject 类型相关的数据和操作。
    struct ParticleCollisionPerframeStorageBufferObject
    {
        /// 保存当前对象使用的view_matrix 数据。
        Matrix4x4 view_matrix;
        /// 保存当前对象使用的proj_view_matrix 数据。
        Matrix4x4 proj_view_matrix;
        /// 保存当前对象使用的proj_inv_matrix 数据。
        Matrix4x4 proj_inv_matrix;
    };

    // TODO: 4096 may not be the best
    static constexpr int s_particle_billboard_buffer_size = 4096;
    /// 封装 ParticleBillboardPerdrawcallStorageBufferObject 类型相关的数据和操作。
    struct ParticleBillboardPerdrawcallStorageBufferObject
    {
        Vector4 positions[s_particle_billboard_buffer_size];
        Vector4 sizes[s_particle_billboard_buffer_size];
        Vector4 colors[s_particle_billboard_buffer_size];
    };

    /// 封装 MeshInefficientPickPerframeStorageBufferObject 类型相关的数据和操作。
    struct MeshInefficientPickPerframeStorageBufferObject
    {
        /// 保存当前对象使用的proj_view_matrix 数据。
        Matrix4x4 proj_view_matrix;
        /// 保存当前对象使用的rt_width 数据。
        uint32_t  rt_width;
        /// 保存当前对象使用的rt_height 数据。
        uint32_t  rt_height;
    };

    /// 封装 MeshInefficientPickPerdrawcallStorageBufferObject 类型相关的数据和操作。
    struct MeshInefficientPickPerdrawcallStorageBufferObject
    {
        Matrix4x4 model_matrices[s_mesh_per_drawcall_max_instance_count];
        uint32_t  node_ids[s_mesh_per_drawcall_max_instance_count];
        float     enable_vertex_blendings[s_mesh_per_drawcall_max_instance_count];
    };

    /// 封装 MeshInefficientPickPerdrawcallVertexBlendingStorageBufferObject 类型相关的数据和操作。
    struct MeshInefficientPickPerdrawcallVertexBlendingStorageBufferObject
    {
        Matrix4x4 joint_matrices[s_mesh_vertex_blending_max_joint_count * s_mesh_per_drawcall_max_instance_count];
    };

    // mesh
    /// 封装 VulkanMesh 类型相关的数据和操作。
    struct VulkanMesh
    {
        /// 记录顶点是否成立或启用。
        bool enable_vertex_blending;

        /// 保存当前对象使用的网格顶点。
        uint32_t mesh_vertex_count;

        /// 引用当前流程使用的网格顶点位置缓冲区。
        RHIBuffer*    mesh_vertex_position_buffer;
        /// 保存当前对象使用的网格顶点位置缓冲区。
        VmaAllocation mesh_vertex_position_buffer_allocation;

        /// 引用当前流程使用的网格顶点缓冲区。
        RHIBuffer*    mesh_vertex_varying_enable_blending_buffer;
        /// 保存当前对象使用的网格顶点缓冲区。
        VmaAllocation mesh_vertex_varying_enable_blending_buffer_allocation;

        /// 引用当前流程使用的网格顶点缓冲区。
        RHIBuffer*    mesh_vertex_joint_binding_buffer;
        /// 保存当前对象使用的网格顶点缓冲区。
        VmaAllocation mesh_vertex_joint_binding_buffer_allocation;

        /// 引用当前流程使用的网格顶点描述符。
        RHIDescriptorSet* mesh_vertex_blending_descriptor_set;

        /// 引用当前流程使用的网格顶点缓冲区。
        RHIBuffer*    mesh_vertex_varying_buffer;
        /// 保存当前对象使用的网格顶点缓冲区。
        VmaAllocation mesh_vertex_varying_buffer_allocation;

        /// 保存当前对象使用的网格索引。
        uint32_t mesh_index_count;

        /// 引用当前流程使用的网格索引缓冲区。
        RHIBuffer*    mesh_index_buffer;
        /// 保存当前对象使用的网格索引缓冲区。
        VmaAllocation mesh_index_buffer_allocation;
    };

    // material
    /// 封装 VulkanPBRMaterial 类型相关的数据和操作。
    struct VulkanPBRMaterial
    {
        /// 引用当前流程使用的纹理图像。
        RHIImage*       base_color_texture_image;
        /// 引用当前流程使用的图像。
        RHIImageView*   base_color_image_view;
        /// 保存当前对象使用的图像。
        VmaAllocation   base_color_image_allocation;

        /// 引用当前流程使用的纹理图像。
        RHIImage*       metallic_roughness_texture_image;
        /// 引用当前流程使用的图像。
        RHIImageView*   metallic_roughness_image_view;
        /// 保存当前对象使用的图像。
        VmaAllocation   metallic_roughness_image_allocation;

        /// 引用当前流程使用的法线纹理图像。
        RHIImage*       normal_texture_image;
        /// 引用当前流程使用的法线图像。
        RHIImageView*   normal_image_view;
        /// 保存当前对象使用的法线图像。
        VmaAllocation   normal_image_allocation;

        /// 引用当前流程使用的纹理图像。
        RHIImage*       occlusion_texture_image;
        /// 引用当前流程使用的图像。
        RHIImageView*   occlusion_image_view;
        /// 保存当前对象使用的图像。
        VmaAllocation   occlusion_image_allocation;

        /// 引用当前流程使用的纹理图像。
        RHIImage*       emissive_texture_image;
        /// 引用当前流程使用的图像。
        RHIImageView*   emissive_image_view;
        /// 保存当前对象使用的图像。
        VmaAllocation   emissive_image_allocation;

        /// 引用当前流程使用的材质缓冲区。
        RHIBuffer*      material_uniform_buffer;
        /// 保存当前对象使用的材质缓冲区。
        VmaAllocation   material_uniform_buffer_allocation;

        /// 引用当前流程使用的材质描述符。
        RHIDescriptorSet* material_descriptor_set;
    };

    // nodes
    /// 封装 RenderMeshNode 类型相关的数据和操作。
    struct RenderMeshNode
    {
        /// 引用当前流程使用的model_matrix 数据。
        const Matrix4x4*   model_matrix {nullptr};
        /// 引用当前流程使用的joint_matrices 数据。
        const Matrix4x4*   joint_matrices {nullptr};
        /// 保存当前对象使用的joint_count 数据。
        uint32_t           joint_count {0};
        /// 引用当前流程使用的网格。
        VulkanMesh*        ref_mesh {nullptr};
        /// 引用当前流程使用的材质。
        VulkanPBRMaterial* ref_material {nullptr};
        /// 保存当前对象使用的节点。
        uint32_t           node_id;
        /// 记录顶点是否成立或启用。
        bool               enable_vertex_blending {false};
    };

    /// 封装 RenderAxisNode 类型相关的数据和操作。
    struct RenderAxisNode
    {
        /// 保存当前对象使用的model_matrix 数据。
        Matrix4x4   model_matrix {Matrix4x4::IDENTITY};
        /// 引用当前流程使用的网格。
        VulkanMesh* ref_mesh {nullptr};
        /// 保存当前对象使用的节点。
        uint32_t    node_id;
        /// 记录顶点是否成立或启用。
        bool        enable_vertex_blending {false};
    };

    /// 封装 TextureDataToUpdate 类型相关的数据和操作。
    struct TextureDataToUpdate
    {
        /// 引用当前流程使用的图像。
        void*              base_color_image_pixels;
        /// 保存当前对象使用的图像。
        uint32_t           base_color_image_width;
        /// 保存当前对象使用的图像。
        uint32_t           base_color_image_height;
        /// 保存当前对象使用的图像。
        RHIFormat base_color_image_format;
        /// 引用当前流程使用的图像。
        void*              metallic_roughness_image_pixels;
        /// 保存当前对象使用的图像。
        uint32_t           metallic_roughness_image_width;
        /// 保存当前对象使用的图像。
        uint32_t           metallic_roughness_image_height;
        /// 保存当前对象使用的图像。
        RHIFormat metallic_roughness_image_format;
        /// 引用当前流程使用的法线图像。
        void*              normal_roughness_image_pixels;
        /// 保存当前对象使用的法线图像。
        uint32_t           normal_roughness_image_width;
        /// 保存当前对象使用的法线图像。
        uint32_t           normal_roughness_image_height;
        /// 保存当前对象使用的法线图像。
        RHIFormat normal_roughness_image_format;
        /// 引用当前流程使用的图像。
        void*              occlusion_image_pixels;
        /// 保存当前对象使用的图像。
        uint32_t           occlusion_image_width;
        /// 保存当前对象使用的图像。
        uint32_t           occlusion_image_height;
        /// 保存当前对象使用的图像。
        RHIFormat occlusion_image_format;
        /// 引用当前流程使用的图像。
        void*              emissive_image_pixels;
        /// 保存当前对象使用的图像。
        uint32_t           emissive_image_width;
        /// 保存当前对象使用的图像。
        uint32_t           emissive_image_height;
        /// 保存当前对象使用的图像。
        RHIFormat emissive_image_format;
        /// 引用当前流程使用的材质。
        VulkanPBRMaterial* now_material;
    };
} // namespace Piccolo
