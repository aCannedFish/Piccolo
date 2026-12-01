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
        /// 持有粒子管理器的引用或句柄。
        std::shared_ptr<ParticleManager> m_particle_manager;
    };

    /// 封装 ParticleEmitterBufferBatch 类型相关的数据和操作。
    class ParticleEmitterBufferBatch
    {
    public:
        /// 持有位置渲染缓冲区的引用或句柄。
        RHIBuffer* m_position_render_buffer = nullptr;
        /// 持有位置设备缓冲区的引用或句柄。
        RHIBuffer* m_position_device_buffer = nullptr;
        /// 持有位置缓冲区的引用或句柄。
        RHIBuffer* m_position_host_buffer = nullptr;
        /// 持有设备缓冲区的引用或句柄。
        RHIBuffer* m_counter_device_buffer = nullptr;
        /// 持有缓冲区的引用或句柄。
        RHIBuffer* m_counter_host_buffer = nullptr;
        /// 持有参数缓冲区的引用或句柄。
        RHIBuffer* m_indirect_dispatch_argument_buffer = nullptr;
        /// 持有存活粒子列表缓冲区的引用或句柄。
        RHIBuffer* m_alive_list_buffer = nullptr;
        /// 持有存活粒子列表下一个值缓冲区的引用或句柄。
        RHIBuffer* m_alive_list_next_buffer = nullptr;
        /// 持有死亡粒子列表缓冲区的引用或句柄。
        RHIBuffer* m_dead_list_buffer = nullptr;
        /// 持有粒子组件缓冲区的引用或句柄。
        RHIBuffer* m_particle_component_res_buffer = nullptr;

        /// 持有内存的引用或句柄。
        RHIDeviceMemory* m_counter_host_memory = nullptr;
        /// 持有位置内存的引用或句柄。
        RHIDeviceMemory* m_position_host_memory = nullptr;
        /// 持有位置设备内存的引用或句柄。
        RHIDeviceMemory* m_position_device_memory = nullptr;
        /// 持有设备内存的引用或句柄。
        RHIDeviceMemory* m_counter_device_memory = nullptr;
        /// 持有参数内存的引用或句柄。
        RHIDeviceMemory* m_indirect_dispatch_argument_memory = nullptr;
        /// 持有存活粒子列表内存的引用或句柄。
        RHIDeviceMemory* m_alive_list_memory = nullptr;
        /// 持有存活粒子列表下一个值内存的引用或句柄。
        RHIDeviceMemory* m_alive_list_next_memory = nullptr;
        /// 持有死亡粒子列表内存的引用或句柄。
        RHIDeviceMemory* m_dead_list_memory = nullptr;
        /// 持有粒子组件内存的引用或句柄。
        RHIDeviceMemory* m_particle_component_res_memory = nullptr;
        /// 持有位置渲染内存的引用或句柄。
        RHIDeviceMemory* m_position_render_memory = nullptr;

        /// 持有发射器的引用或句柄。
        void* m_emitter_desc_mapped {nullptr};

        /// 保存发射器。
        ParticleEmitterDesc m_emitter_desc;

        /// 保存粒子。
        uint32_t m_num_particle {0};
        /// 释放up_batch 数据。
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

        /// 设置RenderPass。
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

        /// 持有管线的引用或句柄。
        RHIPipeline* m_kickoff_pipeline = nullptr;
        /// 持有发射管线的引用或句柄。
        RHIPipeline* m_emit_pipeline = nullptr;
        /// 持有管线的引用或句柄。
        RHIPipeline* m_simulate_pipeline = nullptr;

        /// 持有计算管线命令缓冲区的引用或句柄。
        RHICommandBuffer* m_compute_command_buffer = nullptr;
        /// 持有渲染命令缓冲区的引用或句柄。
        RHICommandBuffer* m_render_command_buffer = nullptr;
        /// 持有命令缓冲区的引用或句柄。
        RHICommandBuffer* m_copy_command_buffer = nullptr;

        /// 持有场景uniform 数据缓冲区的引用或句柄。
        RHIBuffer* m_scene_uniform_buffer = nullptr;
        /// 持有计算管线uniform 数据缓冲区的引用或句柄。
        RHIBuffer* m_compute_uniform_buffer = nullptr;
        /// 持有粒子uniform 数据缓冲区的引用或句柄。
        RHIBuffer* m_particle_billboard_uniform_buffer = nullptr;

        /// 保存视口。
        RHIViewport m_viewport_params;

        /// 持有栅栏的引用或句柄。
        RHIFence* m_fence = nullptr;

        /// 持有图像的引用或句柄。
        RHIImage*        m_src_depth_image = nullptr;
        /// 持有目标法线图像的引用或句柄。
        RHIImage*        m_dst_normal_image = nullptr;
        /// 持有法线图像的引用或句柄。
        RHIImage*        m_src_normal_image = nullptr;
        /// 持有目标图像的引用或句柄。
        RHIImage*        m_dst_depth_image = nullptr;
        /// 持有图像图像视图的引用或句柄。
        RHIImageView*    m_src_depth_image_view = nullptr;
        /// 持有法线图像图像视图的引用或句柄。
        RHIImageView*    m_src_normal_image_view = nullptr;
        /// 持有目标法线图像内存的引用或句柄。
        RHIDeviceMemory* m_dst_normal_image_memory = nullptr;
        /// 持有目标图像内存的引用或句柄。
        RHIDeviceMemory* m_dst_depth_image_memory = nullptr;

        /*
         * particle rendering
         */
        /// 持有粒子纹理图像的引用或句柄。
        RHIImage*       m_particle_billboard_texture_image = nullptr;
        /// 持有粒子纹理图像图像视图的引用或句柄。
        RHIImageView*   m_particle_billboard_texture_image_view = nullptr;
        /// 保存粒子纹理。
        VmaAllocation m_particle_billboard_texture_vma_allocation;

        /// 持有纹理图像的引用或句柄。
        RHIImage*       m_piccolo_logo_texture_image = nullptr;
        /// 持有纹理图像图像视图的引用或句柄。
        RHIImageView*   m_piccolo_logo_texture_image_view = nullptr;
        /// 保存纹理。
        VmaAllocation m_piccolo_logo_texture_vma_allocation;

        /// 持有RenderPass的引用或句柄。
        RHIRenderPass* m_render_pass = nullptr;

        /// 保存缓冲区对象。
        ParticleBillboardPerframeStorageBufferObject m_particlebillboard_perframe_storage_buffer_object;
        /// 保存粒子缓冲区对象。
        ParticleCollisionPerframeStorageBufferObject m_particle_collision_perframe_storage_buffer_object;

        /// 持有粒子缓冲区的引用或句柄。
        void* m_particle_compute_buffer_mapped {nullptr};
        /// 持有粒子缓冲区的引用或句柄。
        void* m_particle_billboard_uniform_buffer_mapped {nullptr};
        /// 持有场景缓冲区的引用或句柄。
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
            /// 保存发射。
            int     emit_gap;
            /// 保存数量。
            int     xemit_count;
            /// 保存最大值生命周期。
            float   max_life;
            /// 保存时间步长。
            float   time_step;
            Vector4 pack; // randomness 3 | frame index 1
            /// 保存重力。
            Vector3 gravity;
            /// 保存对齐填充。
            float   padding;
            uvec4   viewport; // x, y, width, height
            Vector4 extent;   // width, height, near, far
        /// 保存uniform 缓冲。
        } m_ubo;

        /// 封装 Particle 类型相关的数据和操作。
        struct Particle
        {
            /// 保存位置。
            Vector3 pos;
            /// 保存生命周期。
            float   life;
            /// 保存速度。
            Vector3 vel;
            /// 保存X 分量。
            float   size_x;
            /// 保存加速度。
            Vector3 acc;
            /// 保存Y 分量。
            float   size_y;
            /// 保存颜色。
            Vector4 color;
        };

        // indirect dispath parameter offset
        /// 保存当前对象使用的参数偏移发射。
        static const uint32_t s_argument_offset_emit     = 0;
        static const uint32_t s_argument_offset_simulate = s_argument_offset_emit + sizeof(uvec4);
        /// 封装 IndirectArgumemt 类型相关的数据和操作。
        struct IndirectArgumemt
        {
            /// 保存发射参数。
            uvec4 emit_argument;
            /// 保存参数。
            uvec4 simulate_argument;
            /// 保存存活粒子。
            int   alive_flap_bit;
        };

        /// 封装 ParticleCounter 类型相关的数据和操作。
        struct ParticleCounter
        {
            /// 保存死亡粒子数量。
            int dead_count;
            /// 保存存活粒子数量。
            int alive_count;
            /// 保存存活粒子数量。
            int alive_count_after_sim;
            /// 保存发射数量。
            int emit_count;
        };

        /// 保存缓冲区集合。
        std::vector<ParticleEmitterBufferBatch> m_emitter_buffer_batches;
        /// 持有粒子管理器的引用或句柄。
        std::shared_ptr<ParticleManager>        m_particle_manager;

        /// 保存随机数引擎。
        DefaultRNG m_random_engine;

        /// 保存发射器数量。
        int m_emitter_count;

        /// 标记粒子是否启用。
        static constexpr bool s_verbose_particle_alive_info {false};

        /// 保存发射器索引集合。
        std::vector<ParticleEmitterID> m_emitter_tick_indices;

        /// 保存变换集合。
        std::vector<ParticleEmitterTransformDesc> m_emitter_transform_indices;
    };
} // namespace Piccolo
