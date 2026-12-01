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
        /// 销毁该对象持有的运行时资源。
        void destory();
        /// 更新当前对象。
        void tick();
        /// 清理当前对象。
        void clear();
        /// 清理缓冲区。
        void clearBuffer();
        
        /// 缓存vertexs 数据。
        size_t cacheVertexs(const std::vector<DebugDrawVertex>& vertexs);
        /// 缓存对象。
        void cacheUniformObject(Matrix4x4 proj_view_matrix);
        /// 缓存对象。
        size_t cacheUniformDynamicObject(const std::vector<std::pair<Matrix4x4,Vector4> >& model_colors);

        /// 返回顶点。
        size_t getVertexCacheOffset() const;
        /// 返回uniform_dynamic_cache_offset 数据。
        size_t getUniformDynamicCacheOffset() const;
        /// 返回当前调试绘制缓冲使用的线性分配器。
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
        /// 持有RHI 后端的引用或句柄。
        std::shared_ptr<RHI> m_rhi;
        /// 封装 UniformBufferObject 类型相关的数据和操作。
        struct UniformBufferObject
        {
            /// 保存图像视图。
            Matrix4x4 proj_view_matrix;
        };

        /// 封装 alignas 类型相关的数据和操作。
        struct alignas(256) UniformBufferDynamicObject
        {
            /// 保存模型矩阵。
            Matrix4x4 model_matrix;
            /// 保存颜色。
            Vector4 color;
        };

        /// 封装 Resource 类型相关的数据和操作。
        struct Resource
        {
            /// 持有缓冲区的引用或句柄。
            RHIBuffer* buffer = nullptr;
            /// 持有内存的引用或句柄。
            RHIDeviceMemory* memory = nullptr;
        };
        /// 封装 Descriptor 类型相关的数据和操作。
        struct Descriptor
        {
            /// 持有布局的引用或句柄。
            RHIDescriptorSetLayout* layout = nullptr;
            /// 持有描述符的引用或句柄。
            std::vector<RHIDescriptorSet*> descriptor_set;
        };

        //descriptor
        /// 保存描述符。
        Descriptor m_descriptor;

        //changeable resource
        /// 保存顶点资源。
        Resource m_vertex_resource;
        /// 保存顶点集合。
        std::vector<DebugDrawVertex>m_vertex_cache;

        /// 保存资源。
        Resource m_uniform_resource;
        /// 保存缓冲区对象。
        UniformBufferObject m_uniform_buffer_object;

        /// 保存资源。
        Resource m_uniform_dynamic_resource;
        /// 保存缓冲区对象集合。
        std::vector<UniformBufferDynamicObject> m_uniform_buffer_dynamic_object_cache;

        //static mesh resource
        /// 保存资源。
        Resource m_sphere_resource;
        /// 保存资源。
        Resource m_cylinder_resource;
        /// 保存资源。
        Resource m_capsule_resource;

        //font resource
        /// 持有字体的引用或句柄。
        DebugDrawFont* m_font = nullptr;

        //resource deleter
        static const uint32_t k_deferred_delete_resource_frame_count = 5;//the count means after count-1 frame will be delete
        /// 保存当前对象使用的帧。
        uint32_t m_current_frame = 0;
        /// 保存当前对象使用的队列。
        std::queue<Resource> m_deffer_delete_queue[k_deferred_delete_resource_frame_count];

    private:
        /// 配置描述符。
        void setupDescriptorSet();
        /// 准备描述符。
        void prepareDescriptorSet();
        /// 更新描述符。
        void updateDescriptorSet();
        /// 刷新pending_delete 数据。
        void flushPendingDelete();
        /// 卸载网格缓冲区。
        void unloadMeshBuffer();
        /// 加载网格缓冲区。
        void loadSphereMeshBuffer();
        /// 加载网格缓冲区。
        void loadCylinderMeshBuffer();
        /// 加载网格缓冲区。
        void loadCapsuleMeshBuffer();

        /// 保存当前对象使用的采样数量。
        const int m_circle_sample_count = 10;
    };
}