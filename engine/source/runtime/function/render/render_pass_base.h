#pragma once

#include "runtime/function/render/interface/rhi.h"

namespace Piccolo
{
    /// 封装 RHI 类型相关的数据和操作。
    class RHI;
    /// 封装 RenderResourceBase 类型相关的数据和操作。
    class RenderResourceBase;
    /// 封装 WindowUI 类型相关的数据和操作。
    class WindowUI;

    /// 保存渲染渲染 Pass所需的配置与运行数据。
    struct RenderPassInitInfo
    {};

    /// 保存渲染渲染 Pass所需的配置与运行数据。
    struct RenderPassCommonInfo
    {
        /// 引用当前流程使用的rhi 数据。
        std::shared_ptr<RHI>                rhi;
        /// 引用当前流程使用的渲染资源。
        std::shared_ptr<RenderResourceBase> render_resource;
    };

    /// 封装 RenderPassBase 类型相关的数据和操作。
    class RenderPassBase
    {
    public:
        /// 初始化当前对象。
        virtual void initialize(const RenderPassInitInfo* init_info) = 0;
        /// 执行 postInitialize 对应的处理流程。
        virtual void postInitialize();
        /// 设置common_info 数据。
        virtual void setCommonInfo(RenderPassCommonInfo common_info);
        /// 准备渲染 Pass。
        virtual void preparePassData(std::shared_ptr<RenderResourceBase> render_resource);
        /// 初始化uirender_backend 数据。
        virtual void initializeUIRenderBackend(WindowUI* window_ui);

    protected:
        /// 引用当前流程使用的m_rhi 数据。
        std::shared_ptr<RHI>                m_rhi;
        /// 引用当前流程使用的渲染资源。
        std::shared_ptr<RenderResourceBase> m_render_resource;
    };
} // namespace Piccolo
