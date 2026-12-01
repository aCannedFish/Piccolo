#include "runtime/function/render/render_pass_base.h"

#include "runtime/core/base/macro.h"

namespace Piccolo
{
    /// 执行 postInitialize 对应的处理流程。
    void RenderPassBase::postInitialize() {}
    /// 设置common_info 数据。
    void RenderPassBase::setCommonInfo(RenderPassCommonInfo common_info)
    {
        m_rhi             = common_info.rhi;
        m_render_resource = common_info.render_resource;
    }
    /// 准备渲染 Pass。
    void RenderPassBase::preparePassData(std::shared_ptr<RenderResourceBase> render_resource) {}
    /// 初始化uirender_backend 数据。
    void RenderPassBase::initializeUIRenderBackend(WindowUI* window_ui) {}
} // namespace Piccolo
