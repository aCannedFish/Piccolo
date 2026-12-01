#pragma once

#include "runtime/function/render/render_resource_base.h"
#include "runtime/function/render/render_type.h"
#include "runtime/function/render/interface/rhi.h"

#include "runtime/function/render/render_common.h"

#include <vk_mem_alloc.h>
#include <vulkan/vulkan.h>

#include <array>
#include <cstdint>
#include <map>
#include <vector>
#include <cmath>

namespace Piccolo
{
    /// 封装 RHI 类型相关的数据和操作。
    class RHI;
    /// 封装 RenderPassBase 类型相关的数据和操作。
    class RenderPassBase;
    /// 封装 RenderCamera 类型相关的数据和操作。
    class RenderCamera;

    /// 封装 IBLResource 类型相关的数据和操作。
    struct IBLResource
    {
        /// 引用当前流程使用的纹理图像。
        RHIImage* _brdfLUT_texture_image;
        /// 引用当前流程使用的纹理图像。
        RHIImageView* _brdfLUT_texture_image_view;
        /// 引用当前流程使用的纹理。
        RHISampler* _brdfLUT_texture_sampler;
        /// 保存当前对象使用的纹理图像。
        VmaAllocation _brdfLUT_texture_image_allocation;

        /// 引用当前流程使用的纹理图像。
        RHIImage* _irradiance_texture_image;
        /// 引用当前流程使用的纹理图像。
        RHIImageView* _irradiance_texture_image_view;
        /// 引用当前流程使用的纹理。
        RHISampler* _irradiance_texture_sampler;
        /// 保存当前对象使用的纹理图像。
        VmaAllocation _irradiance_texture_image_allocation;

        /// 引用当前流程使用的纹理图像。
        RHIImage* _specular_texture_image;
        /// 引用当前流程使用的纹理图像。
        RHIImageView* _specular_texture_image_view;
        /// 引用当前流程使用的纹理。
        RHISampler* _specular_texture_sampler;
        /// 保存当前对象使用的纹理图像。
        VmaAllocation _specular_texture_image_allocation;
    };

    /// 保存IBLResourceData 数据所需的配置与运行数据。
    struct IBLResourceData
    {
        /// 引用当前流程使用的纹理图像。
        void* _brdfLUT_texture_image_pixels;
        /// 保存当前对象使用的纹理图像。
        uint32_t             _brdfLUT_texture_image_width;
        /// 保存当前对象使用的纹理图像。
        uint32_t             _brdfLUT_texture_image_height;
        /// 保存当前对象使用的纹理图像。
        RHIFormat   _brdfLUT_texture_image_format;
        /// 引用当前流程使用的纹理图像。
        std::array<void*, 6> _irradiance_texture_image_pixels;
        /// 保存当前对象使用的纹理图像。
        uint32_t             _irradiance_texture_image_width;
        /// 保存当前对象使用的纹理图像。
        uint32_t             _irradiance_texture_image_height;
        /// 保存当前对象使用的纹理图像。
        RHIFormat   _irradiance_texture_image_format;
        /// 引用当前流程使用的纹理图像。
        std::array<void*, 6> _specular_texture_image_pixels;
        /// 保存当前对象使用的纹理图像。
        uint32_t             _specular_texture_image_width;
        /// 保存当前对象使用的纹理图像。
        uint32_t             _specular_texture_image_height;
        /// 保存当前对象使用的纹理图像。
        RHIFormat   _specular_texture_image_format;
    };

    /// 封装 ColorGradingResource 类型相关的数据和操作。
    struct ColorGradingResource
    {
        /// 引用当前流程使用的纹理图像。
        RHIImage* _color_grading_LUT_texture_image;
        /// 引用当前流程使用的纹理图像。
        RHIImageView* _color_grading_LUT_texture_image_view;
        /// 保存当前对象使用的纹理图像。
        VmaAllocation _color_grading_LUT_texture_image_allocation;
    };

    /// 保存资源所需的配置与运行数据。
    struct ColorGradingResourceData
    {
        /// 引用当前流程使用的纹理图像。
        void* _color_grading_LUT_texture_image_pixels;
        /// 保存当前对象使用的纹理图像。
        uint32_t           _color_grading_LUT_texture_image_width;
        /// 保存当前对象使用的纹理图像。
        uint32_t           _color_grading_LUT_texture_image_height;
        /// 保存当前对象使用的纹理图像。
        RHIFormat _color_grading_LUT_texture_image_format;
    };

    /// 封装 StorageBuffer 类型相关的数据和操作。
    struct StorageBuffer
    {
        // limits
        /// 保存当前对象使用的缓冲区。
        uint32_t _min_uniform_buffer_offset_alignment{ 256 };
        /// 保存当前对象使用的缓冲区。
        uint32_t _min_storage_buffer_offset_alignment{ 256 };
        /// 保存当前对象使用的缓冲区。
        uint32_t _max_storage_buffer_range{ 1 << 27 };
        /// 保存当前对象使用的_non_coherent_atom_size 数据。
        uint32_t _non_coherent_atom_size{ 256 };

        /// 引用当前流程使用的全局。
        RHIBuffer* _global_upload_ringbuffer;
        /// 引用当前流程使用的全局内存。
        RHIDeviceMemory* _global_upload_ringbuffer_memory;
        /// 引用当前流程使用的全局内存。
        void* _global_upload_ringbuffer_memory_pointer;
        /// 保存当前流程维护的全局集合。
        std::vector<uint32_t> _global_upload_ringbuffers_begin;
        /// 保存当前流程维护的全局集合。
        std::vector<uint32_t> _global_upload_ringbuffers_end;
        /// 保存当前流程维护的全局集合。
        std::vector<uint32_t> _global_upload_ringbuffers_size;

        /// 引用当前流程使用的全局描述符缓冲区。
        RHIBuffer* _global_null_descriptor_storage_buffer;
        /// 引用当前流程使用的全局描述符缓冲区内存。
        RHIDeviceMemory* _global_null_descriptor_storage_buffer_memory;

        // axis
        /// 引用当前流程使用的缓冲区。
        RHIBuffer* _axis_inefficient_storage_buffer;
        /// 引用当前流程使用的缓冲区内存。
        RHIDeviceMemory* _axis_inefficient_storage_buffer_memory;
        /// 引用当前流程使用的缓冲区内存。
        void* _axis_inefficient_storage_buffer_memory_pointer;
    };

    /// 封装 GlobalRenderResource 类型相关的数据和操作。
    struct GlobalRenderResource
    {
        /// 保存当前对象使用的资源。
        IBLResource          _ibl_resource;
        /// 保存当前对象使用的资源。
        ColorGradingResource _color_grading_resource;
        /// 保存当前对象使用的缓冲区。
        StorageBuffer        _storage_buffer;
    };

    /// 封装 RenderResource 类型相关的数据和操作。
    class RenderResource : public RenderResourceBase
    {
    public:
        /// 清理当前对象。
        void clear() override final;

        /// 上传全局渲染资源。
        virtual void uploadGlobalRenderResource(std::shared_ptr<RHI> rhi,
            LevelResourceDesc    level_resource_desc) override final;

        /// 上传对象渲染资源。
        virtual void uploadGameObjectRenderResource(std::shared_ptr<RHI> rhi,
            RenderEntity         render_entity,
            RenderMeshData       mesh_data,
            RenderMaterialData   material_data) override final;

        /// 上传对象渲染资源。
        virtual void uploadGameObjectRenderResource(std::shared_ptr<RHI> rhi,
            RenderEntity         render_entity,
            RenderMeshData       mesh_data) override final;

        /// 上传对象渲染资源。
        virtual void uploadGameObjectRenderResource(std::shared_ptr<RHI> rhi,
            RenderEntity         render_entity,
            RenderMaterialData   material_data) override final;

        /// 更新帧缓冲区。
        virtual void updatePerFrameBuffer(std::shared_ptr<RenderScene>  render_scene,
            std::shared_ptr<RenderCamera> camera) override final;

        /// 返回渲染实体网格。
        VulkanMesh& getEntityMesh(RenderEntity entity);

        /// 返回渲染实体材质。
        VulkanPBRMaterial& getEntityMaterial(RenderEntity entity);

        /// 重置缓冲区。
        void resetRingBufferOffset(uint8_t current_frame_index);

        // global rendering resource, include IBL data, global storage buffer
        /// 保存当前对象使用的全局渲染资源。
        GlobalRenderResource m_global_render_resource;

        // storage buffer objects
        /// 保存当前对象使用的网格缓冲区对象。
        MeshPerframeStorageBufferObject                 m_mesh_perframe_storage_buffer_object;
        /// 保存当前对象使用的网格光源阴影缓冲区对象。
        MeshPointLightShadowPerframeStorageBufferObject m_mesh_point_light_shadow_perframe_storage_buffer_object;
        MeshDirectionalLightShadowPerframeStorageBufferObject
                                                       /// 保存当前对象使用的网格光源阴影缓冲区对象。
                                                       m_mesh_directional_light_shadow_perframe_storage_buffer_object;
        /// 保存当前对象使用的缓冲区对象。
        AxisStorageBufferObject                        m_axis_storage_buffer_object;
        /// 保存当前对象使用的网格缓冲区对象。
        MeshInefficientPickPerframeStorageBufferObject m_mesh_inefficient_pick_perframe_storage_buffer_object;
        /// 保存当前对象使用的缓冲区对象。
        ParticleBillboardPerframeStorageBufferObject   m_particlebillboard_perframe_storage_buffer_object;
        /// 保存当前对象使用的粒子缓冲区对象。
        ParticleCollisionPerframeStorageBufferObject   m_particle_collision_perframe_storage_buffer_object;

        // cached mesh and material
        /// 保存当前流程维护的m_vulkan_meshes 数据集合。
        std::map<size_t, VulkanMesh>        m_vulkan_meshes;
        /// 保存当前流程维护的m_vulkan_pbr_materials 数据集合。
        std::map<size_t, VulkanPBRMaterial> m_vulkan_pbr_materials;

        // descriptor set layout in main camera pass will be used when uploading resource
        /// 引用当前流程使用的网格描述符布局。
        RHIDescriptorSetLayout* const* m_mesh_descriptor_set_layout {nullptr};
        /// 引用当前流程使用的材质描述符布局。
        RHIDescriptorSetLayout* const* m_material_descriptor_set_layout {nullptr};

    private:
        /// 创建映射表缓冲区。
        void createAndMapStorageBuffer(std::shared_ptr<RHI> rhi);
        /// 创建iblsamplers 数据。
        void createIBLSamplers(std::shared_ptr<RHI> rhi);
        /// 创建ibltextures 数据。
        void createIBLTextures(std::shared_ptr<RHI>                        rhi,
                               std::array<std::shared_ptr<TextureData>, 6> irradiance_maps,
                               std::array<std::shared_ptr<TextureData>, 6> specular_maps);

        /// 返回网格。
        VulkanMesh& getOrCreateVulkanMesh(std::shared_ptr<RHI> rhi, RenderEntity entity, RenderMeshData mesh_data);
        VulkanPBRMaterial&
        /// 返回材质。
        getOrCreateVulkanMaterial(std::shared_ptr<RHI> rhi, RenderEntity entity, RenderMaterialData material_data);

        /// 更新网格。
        void updateMeshData(std::shared_ptr<RHI>                          rhi,
                            bool                                          enable_vertex_blending,
                            uint32_t                                      index_buffer_size,
                            void*                                         index_buffer_data,
                            uint32_t                                      vertex_buffer_size,
                            /// 封装 MeshVertexDataDefinition 类型相关的数据和操作。
                            struct MeshVertexDataDefinition const*        vertex_buffer_data,
                            uint32_t                                      joint_binding_buffer_size,
                            /// 封装 MeshVertexBindingDataDefinition 类型相关的数据和操作。
                            struct MeshVertexBindingDataDefinition const* joint_binding_buffer_data,
                            VulkanMesh&                                   now_mesh);
        /// 更新顶点缓冲区。
        void updateVertexBuffer(std::shared_ptr<RHI>                          rhi,
                                bool                                          enable_vertex_blending,
                                uint32_t                                      vertex_buffer_size,
                                /// 封装 MeshVertexDataDefinition 类型相关的数据和操作。
                                struct MeshVertexDataDefinition const*        vertex_buffer_data,
                                uint32_t                                      joint_binding_buffer_size,
                                /// 封装 MeshVertexBindingDataDefinition 类型相关的数据和操作。
                                struct MeshVertexBindingDataDefinition const* joint_binding_buffer_data,
                                uint32_t                                      index_buffer_size,
                                uint16_t*                                     index_buffer_data,
                                VulkanMesh&                                   now_mesh);
        /// 更新索引缓冲区。
        void updateIndexBuffer(std::shared_ptr<RHI> rhi,
                               uint32_t             index_buffer_size,
                               void*                index_buffer_data,
                               VulkanMesh&          now_mesh);
        /// 更新纹理图像。
        void updateTextureImageData(std::shared_ptr<RHI> rhi, const TextureDataToUpdate& texture_data);
    };
} // namespace Piccolo
