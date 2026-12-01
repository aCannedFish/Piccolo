#pragma once

#include "runtime/function/render/interface/rhi.h"
#include "debug_draw_primitive.h"
#include "debug_draw_font.h"

#include <queue>
namespace Piccolo
{
    /// 封装 DebugDrawAllocator 类型相关的数据和操作。
    class DebugDrawAllocator
    {
    public:
        /// 构造 DebugDrawAllocator 实例所需的状态。
        DebugDrawAllocator() {};
        /// 初始化当前对象。
        void initialize(DebugDrawFont* font);
        /// 执行 destory 对应的处理流程。
        void destory();
        /// 更新当前对象。
        void tick();
        /// 清理当前对象。
        void clear();
        /// 清理缓冲区。
        void clearBuffer();
        
        /// 执行 cacheVertexs 对应的处理流程。
        size_t cacheVertexs(const std::vector<DebugDrawVertex>& vertexs);
        /// 执行 cacheUniformObject 对应的处理流程。
        void cacheUniformObject(Matrix4x4 proj_view_matrix);
        /// 执行 cacheUniformDynamicObject 对应的处理流程。
        size_t cacheUniformDynamicObject(const std::vector<std::pair<Matrix4x4,Vector4> >& model_colors);

        /// 返回顶点。
        size_t getVertexCacheOffset() const;
        /// 返回uniform_dynamic_cache_offset 数据。
        size_t getUniformDynamicCacheOffset() const;
        /// 执行 allocator 对应的处理流程。
        void allocator();

        /// 返回顶点缓冲区。
        RHIBuffer* getVertexBuffer();
        /// 返回描述符。
        RHIDescriptorSet* &getDescriptorSet();

        /// 返回顶点缓冲区。
        RHIBuffer* getSphereVertexBuffer();
        /// 返回顶点缓冲区。
        RHIBuffer* getCylinderVertexBuffer();
        /// 返回顶点缓冲区。
        RHIBuffer* getCapsuleVertexBuffer();

        /// 返回顶点缓冲区。
        const size_t getSphereVertexBufferSize() const;
        /// 返回顶点缓冲区。
        const size_t getCylinderVertexBufferSize() const;
        /// 返回顶点缓冲区。
        const size_t getCapsuleVertexBufferSize() const;
        /// 返回顶点缓冲区。
        const size_t getCapsuleVertexBufferUpSize() const;
        /// 返回顶点缓冲区。
        const size_t getCapsuleVertexBufferMidSize() const;
        /// 返回顶点缓冲区。
        const size_t getCapsuleVertexBufferDownSize() const;

        /// 返回缓冲区对象。
        const size_t getSizeOfUniformBufferObject() const;
    private:
        /// 引用当前流程使用的m_rhi 数据。
        std::shared_ptr<RHI> m_rhi;
        /// 封装 UniformBufferObject 类型相关的数据和操作。
        struct UniformBufferObject
        {
            /// 保存当前对象使用的proj_view_matrix 数据。
            Matrix4x4 proj_view_matrix;
        };

        /// 封装 alignas 类型相关的数据和操作。
        struct alignas(256) UniformBufferDynamicObject
        {
            /// 保存当前对象使用的model_matrix 数据。
            Matrix4x4 model_matrix;
            /// 保存当前对象使用的color 数据。
            Vector4 color;
        };

        /// 封装 Resource 类型相关的数据和操作。
        struct Resource
        {
            /// 引用当前流程使用的nullptr 数据。
            RHIBuffer* buffer = nullptr;
            /// 引用当前流程使用的nullptr 数据。
            RHIDeviceMemory* memory = nullptr;
        };
        /// 封装 Descriptor 类型相关的数据和操作。
        struct Descriptor
        {
            /// 引用当前流程使用的nullptr 数据。
            RHIDescriptorSetLayout* layout = nullptr;
            /// 引用当前流程使用的描述符。
            std::vector<RHIDescriptorSet*> descriptor_set;
        };

        //descriptor
        /// 保存当前对象使用的描述符。
        Descriptor m_descriptor;

        //changeable resource
        /// 保存当前对象使用的顶点资源。
        Resource m_vertex_resource;
        /// 保存当前流程维护的顶点集合。
        std::vector<DebugDrawVertex>m_vertex_cache;

        /// 保存当前对象使用的资源。
        Resource m_uniform_resource;
        /// 保存当前对象使用的缓冲区对象。
        UniformBufferObject m_uniform_buffer_object;

        /// 保存当前对象使用的资源。
        Resource m_uniform_dynamic_resource;
        /// 保存当前流程维护的缓冲区对象集合。
        std::vector<UniformBufferDynamicObject> m_uniform_buffer_dynamic_object_cache;

        //static mesh resource
        /// 保存当前对象使用的资源。
        Resource m_sphere_resource;
        /// 保存当前对象使用的资源。
        Resource m_cylinder_resource;
        /// 保存当前对象使用的资源。
        Resource m_capsule_resource;

        //font resource
        /// 引用当前流程使用的nullptr 数据。
        DebugDrawFont* m_font = nullptr;

        //resource deleter
        static const uint32_t k_deferred_delete_resource_frame_count = 5;//the count means after count-1 frame will be delete
        uint32_t m_current_frame = 0;
        std::queue<Resource> m_deffer_delete_queue[k_deferred_delete_resource_frame_count];

    private:
        /// 配置描述符。
        void setupDescriptorSet();
        /// 准备描述符。
        void prepareDescriptorSet();
        /// 更新描述符。
        void updateDescriptorSet();
        /// 执行 flushPendingDelete 对应的处理流程。
        void flushPendingDelete();
        /// 卸载网格缓冲区。
        void unloadMeshBuffer();
        /// 加载网格缓冲区。
        void loadSphereMeshBuffer();
        /// 加载网格缓冲区。
        void loadCylinderMeshBuffer();
        /// 加载网格缓冲区。
        void loadCapsuleMeshBuffer();

        const int m_circle_sample_count = 10;
    };
}