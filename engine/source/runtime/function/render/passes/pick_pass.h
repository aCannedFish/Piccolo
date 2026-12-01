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
        /// 持有网格布局的引用或句柄。
        RHIDescriptorSetLayout* per_mesh_layout;
    };

    /// 实现渲染 Pass所需的资源绑定、管线配置与绘制命令。
    class PickPass : public RenderPass
    {
    public:
        /// 初始化当前对象。
        void initialize(const RenderPassInitInfo* init_info) override final;
        /// 依赖 Pass 初始化完成后，补充需要延后绑定的资源。
        void postInitialize() override final;
        /// 准备渲染 Pass。
        void preparePassData(std::shared_ptr<RenderResourceBase> render_resource) override final;
        /// 绘制当前对象。
        void draw() override final;

        /// 读取拾取附件中指定 UV 的实例 ID。
        uint32_t pick(const Vector2& picked_uv);
        /// 重新创建帧缓冲。
        void     recreateFramebuffer();

        /// 保存网格缓冲区对象。
        MeshInefficientPickPerframeStorageBufferObject _mesh_inefficient_pick_perframe_storage_buffer_object;

    private:
        /// 配置attachments 数据。
        void setupAttachments();
        /// 配置RenderPass。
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
        /// 持有对象ID图像的引用或句柄。
        RHIImage*        _object_id_image = nullptr;
        /// 持有对象ID图像内存的引用或句柄。
        RHIDeviceMemory* _object_id_image_memory = nullptr;
        /// 持有对象ID图像图像视图的引用或句柄。
        RHIImageView*      _object_id_image_view = nullptr;

        /// 持有网格布局的引用或句柄。
        RHIDescriptorSetLayout* _per_mesh_layout = nullptr;
    };
} // namespace Piccolo
