#pragma once

#include "runtime/function/particle/particle_common.h"
#include "runtime/function/particle/particle_manager.h"
#include "runtime/function/render/render_pass.h"
#include "runtime/function/render/render_resource.h"

namespace Piccolo
{
    /// 保存粒子渲染 Pass所需的配置与运行数据。
    struct ParticlePassInitInfo : RenderPassInitInfo
    {
        /// 引用当前流程使用的粒子管理器。
        std::shared_ptr<ParticleManager> m_particle_manager;
    };

    /// 封装 ParticleEmitterBufferBatch 类型相关的数据和操作。
    class ParticleEmitterBufferBatch
    {
    public:
        /// 引用当前流程使用的nullptr 数据。
        RHIBuffer* m_position_render_buffer = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIBuffer* m_position_device_buffer = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIBuffer* m_position_host_buffer = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIBuffer* m_counter_device_buffer = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIBuffer* m_counter_host_buffer = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIBuffer* m_indirect_dispatch_argument_buffer = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIBuffer* m_alive_list_buffer = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIBuffer* m_alive_list_next_buffer = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIBuffer* m_dead_list_buffer = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIBuffer* m_particle_component_res_buffer = nullptr;

        /// 引用当前流程使用的nullptr 数据。
        RHIDeviceMemory* m_counter_host_memory = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIDeviceMemory* m_position_host_memory = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIDeviceMemory* m_position_device_memory = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIDeviceMemory* m_counter_device_memory = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIDeviceMemory* m_indirect_dispatch_argument_memory = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIDeviceMemory* m_alive_list_memory = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIDeviceMemory* m_alive_list_next_memory = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIDeviceMemory* m_dead_list_memory = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIDeviceMemory* m_particle_component_res_memory = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIDeviceMemory* m_position_render_memory = nullptr;

        /// 引用当前流程使用的m_emitter_desc_mapped 数据。
        void* m_emitter_desc_mapped {nullptr};

        /// 保存当前对象使用的m_emitter_desc 数据。
        ParticleEmitterDesc m_emitter_desc;

        /// 保存当前对象使用的粒子。
        uint32_t m_num_particle {0};
        /// 执行 freeUpBatch 对应的处理流程。
        void     freeUpBatch(std::shared_ptr<RHI> rhi);
    };

    /// 实现粒子渲染 Pass所需的资源绑定、管线配置与绘制命令。
    class ParticlePass : public RenderPass
    {
    public:
        /// 初始化当前对象。
        void initialize(const RenderPassInitInfo* init_info) override final;

        /// 准备渲染 Pass。
        void preparePassData(std::shared_ptr<RenderResourceBase> render_resource) override final;

        /// 绘制当前对象。
        void draw() override final;

        /// 模拟当前对象。
        void simulate();

        /// 复制法线图像。
        void copyNormalAndDepthImage();

        /// 设置法线图像。
        void setDepthAndNormalImage(RHIImage* depth_image, RHIImage* normal_image);

        /// 配置粒子渲染 Pass。
        void setupParticlePass();

        /// 设置渲染命令缓冲区。
        void setRenderCommandBufferHandle(RHICommandBuffer* command_buffer);

        /// 设置渲染渲染 Pass。
        void setRenderPassHandle(RHIRenderPass* render_pass);

        /// 更新帧缓冲。
        void updateAfterFramebufferRecreate();

        /// 设置emitter_count 数据。
        void setEmitterCount(int count);

        /// 创建emitter 数据。
        void createEmitter(int id, const ParticleEmitterDesc& desc);

        /// 初始化emitters 数据。
        void initializeEmitters();

        /// 设置tick_indices 数据。
        void setTickIndices(const std::vector<ParticleEmitterID>& tick_indices);

        /// 设置变换。
        void setTransformIndices(const std::vector<ParticleEmitterTransformDesc>& transform_indices);

    private:
        /// 更新缓冲区。
        void updateUniformBuffer();

        /// 更新变换。
        void updateEmitterTransform();

        /// 配置attachments 数据。
        void setupAttachments();

        /// 配置描述符布局。
        void setupDescriptorSetLayout();

        /// 准备缓冲区。
        void prepareUniformBuffer();

        /// 配置pipelines 数据。
        void setupPipelines();

        /// 分配描述符。
        void allocateDescriptorSet();

        /// 更新描述符。
        void updateDescriptorSet();

        /// 配置粒子描述符。
        void setupParticleDescriptorSet();

        /// 引用当前流程使用的nullptr 数据。
        RHIPipeline* m_kickoff_pipeline = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIPipeline* m_emit_pipeline = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIPipeline* m_simulate_pipeline = nullptr;

        /// 引用当前流程使用的nullptr 数据。
        RHICommandBuffer* m_compute_command_buffer = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHICommandBuffer* m_render_command_buffer = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHICommandBuffer* m_copy_command_buffer = nullptr;

        /// 引用当前流程使用的nullptr 数据。
        RHIBuffer* m_scene_uniform_buffer = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIBuffer* m_compute_uniform_buffer = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIBuffer* m_particle_billboard_uniform_buffer = nullptr;

        /// 保存当前对象使用的m_viewport_params 数据。
        RHIViewport m_viewport_params;

        /// 引用当前流程使用的nullptr 数据。
        RHIFence* m_fence = nullptr;

        /// 引用当前流程使用的nullptr 数据。
        RHIImage*        m_src_depth_image = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIImage*        m_dst_normal_image = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIImage*        m_src_normal_image = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIImage*        m_dst_depth_image = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIImageView*    m_src_depth_image_view = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIImageView*    m_src_normal_image_view = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIDeviceMemory* m_dst_normal_image_memory = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIDeviceMemory* m_dst_depth_image_memory = nullptr;

        /*
         * particle rendering
         */
        /// 引用当前流程使用的nullptr 数据。
        RHIImage*       m_particle_billboard_texture_image = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIImageView*   m_particle_billboard_texture_image_view = nullptr;
        /// 保存当前对象使用的粒子纹理。
        VmaAllocation m_particle_billboard_texture_vma_allocation;

        /// 引用当前流程使用的nullptr 数据。
        RHIImage*       m_piccolo_logo_texture_image = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIImageView*   m_piccolo_logo_texture_image_view = nullptr;
        /// 保存当前对象使用的纹理。
        VmaAllocation m_piccolo_logo_texture_vma_allocation;

        /// 引用当前流程使用的nullptr 数据。
        RHIRenderPass* m_render_pass = nullptr;

        /// 保存当前对象使用的缓冲区对象。
        ParticleBillboardPerframeStorageBufferObject m_particlebillboard_perframe_storage_buffer_object;
        /// 保存当前对象使用的粒子缓冲区对象。
        ParticleCollisionPerframeStorageBufferObject m_particle_collision_perframe_storage_buffer_object;

        /// 引用当前流程使用的粒子缓冲区。
        void* m_particle_compute_buffer_mapped {nullptr};
        /// 引用当前流程使用的粒子缓冲区。
        void* m_particle_billboard_uniform_buffer_mapped {nullptr};
        /// 引用当前流程使用的场景缓冲区。
        void* m_scene_uniform_buffer_mapped {nullptr};

        /// 封装 uvec4 类型相关的数据和操作。
        struct uvec4
        {
            /// 保存X 轴分量。
            uint32_t x;
            /// 保存Y 轴分量。
            uint32_t y;
            /// 保存Z 轴分量。
            uint32_t z;
            /// 保存四元数的实部分量。
            uint32_t w;
        };

        /// 封装 computeUniformBufferObject 类型相关的数据和操作。
        struct computeUniformBufferObject
        {
            /// 保存当前对象使用的emit_gap 数据。
            int     emit_gap;
            /// 保存当前对象使用的xemit_count 数据。
            int     xemit_count;
            /// 保存当前对象使用的max_life 数据。
            float   max_life;
            /// 保存当前对象使用的time_step 数据。
            float   time_step;
            Vector4 pack; // randomness 3 | frame index 1
            /// 保存当前对象使用的gravity 数据。
            Vector3 gravity;
            /// 保存当前对象使用的padding 数据。
            float   padding;
            uvec4   viewport; // x, y, width, height
            Vector4 extent;   // width, height, near, far
        /// 保存当前对象使用的m_ubo 数据。
        } m_ubo;

        /// 封装 Particle 类型相关的数据和操作。
        struct Particle
        {
            /// 保存当前对象使用的pos 数据。
            Vector3 pos;
            /// 保存当前对象使用的life 数据。
            float   life;
            /// 保存当前对象使用的vel 数据。
            Vector3 vel;
            /// 保存当前对象使用的size_x 数据。
            float   size_x;
            /// 保存当前对象使用的acc 数据。
            Vector3 acc;
            /// 保存当前对象使用的size_y 数据。
            float   size_y;
            /// 保存当前对象使用的color 数据。
            Vector4 color;
        };

        // indirect dispath parameter offset
        static const uint32_t s_argument_offset_emit     = 0;
        static const uint32_t s_argument_offset_simulate = s_argument_offset_emit + sizeof(uvec4);
        /// 封装 IndirectArgumemt 类型相关的数据和操作。
        struct IndirectArgumemt
        {
            /// 保存当前对象使用的emit_argument 数据。
            uvec4 emit_argument;
            /// 保存当前对象使用的simulate_argument 数据。
            uvec4 simulate_argument;
            /// 保存当前对象使用的alive_flap_bit 数据。
            int   alive_flap_bit;
        };

        /// 封装 ParticleCounter 类型相关的数据和操作。
        struct ParticleCounter
        {
            /// 保存当前对象使用的dead_count 数据。
            int dead_count;
            /// 保存当前对象使用的alive_count 数据。
            int alive_count;
            /// 保存当前对象使用的alive_count_after_sim 数据。
            int alive_count_after_sim;
            /// 保存当前对象使用的emit_count 数据。
            int emit_count;
        };

        /// 保存当前流程维护的缓冲区集合。
        std::vector<ParticleEmitterBufferBatch> m_emitter_buffer_batches;
        /// 引用当前流程使用的粒子管理器。
        std::shared_ptr<ParticleManager>        m_particle_manager;

        /// 保存当前对象使用的随机数引擎。
        DefaultRNG m_random_engine;

        /// 保存当前对象使用的m_emitter_count 数据。
        int m_emitter_count;

        /// 记录粒子是否成立或启用。
        static constexpr bool s_verbose_particle_alive_info {false};

        /// 保存当前流程维护的m_emitter_tick_indices 数据集合。
        std::vector<ParticleEmitterID> m_emitter_tick_indices;

        /// 保存当前流程维护的变换集合。
        std::vector<ParticleEmitterTransformDesc> m_emitter_transform_indices;
    };
} // namespace Piccolo
