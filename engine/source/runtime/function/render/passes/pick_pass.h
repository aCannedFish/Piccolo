#pragma once

#include "runtime/core/math/vector2.h"
#include "runtime/function/render/render_pass.h"

namespace Piccolo
{
    /// 封装 RenderResourceBase 类型相关的数据和操作。
    class RenderResourceBase;

    /// 保存渲染 Pass所需的配置与运行数据。
    struct PickPassInitInfo : RenderPassInitInfo
    {
        /// 引用当前流程使用的网格布局。
        RHIDescriptorSetLayout* per_mesh_layout;
    };

    /// 实现渲染 Pass所需的资源绑定、管线配置与绘制命令。
    class PickPass : public RenderPass
    {
    public:
        /// 初始化当前对象。
        void initialize(const RenderPassInitInfo* init_info) override final;
        /// 执行 postInitialize 对应的处理流程。
        void postInitialize() override final;
        /// 准备渲染 Pass。
        void preparePassData(std::shared_ptr<RenderResourceBase> render_resource) override final;
        /// 绘制当前对象。
        void draw() override final;

        /// 执行 pick 对应的处理流程。
        uint32_t pick(const Vector2& picked_uv);
        /// 重新创建帧缓冲。
        void     recreateFramebuffer();

        /// 保存当前对象使用的网格缓冲区对象。
        MeshInefficientPickPerframeStorageBufferObject _mesh_inefficient_pick_perframe_storage_buffer_object;

    private:
        /// 配置attachments 数据。
        void setupAttachments();
        /// 配置渲染渲染 Pass。
        void setupRenderPass();
        /// 配置帧缓冲。
        void setupFramebuffer();
        /// 配置描述符布局。
        void setupDescriptorSetLayout();
        /// 配置pipelines 数据。
        void setupPipelines();
        /// 配置描述符。
        void setupDescriptorSet();

    private:
        /// 引用当前流程使用的nullptr 数据。
        RHIImage*        _object_id_image = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIDeviceMemory* _object_id_image_memory = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIImageView*      _object_id_image_view = nullptr;

        /// 引用当前流程使用的nullptr 数据。
        RHIDescriptorSetLayout* _per_mesh_layout = nullptr;
    };
} // namespace Piccolo
