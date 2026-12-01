#pragma once

#include "runtime/function/render/render_entity.h"
#include "runtime/function/render/render_guid_allocator.h"
#include "runtime/function/render/render_swap_context.h"
#include "runtime/function/render/render_type.h"
#include "runtime/resource/res_type/data/vignette_settings.h"

#include <array>
#include <memory>
#include <optional>

namespace Piccolo
{
    /// 组织窗口系统的初始化、逐帧更新与清理流程。
    class WindowSystem;
    /// 封装 RHI 类型相关的数据和操作。
    class RHI;
    /// 封装 RenderResourceBase 类型相关的数据和操作。
    class RenderResourceBase;
    /// 封装 RenderPipelineBase 类型相关的数据和操作。
    class RenderPipelineBase;
    /// 封装 RenderScene 类型相关的数据和操作。
    class RenderScene;
    /// 封装 RenderCamera 类型相关的数据和操作。
    class RenderCamera;
    /// 封装 WindowUI 类型相关的数据和操作。
    class WindowUI;
    /// 管理的生命周期、缓存与访问入口。
    class DebugDrawManager;

    /// 保存渲染系统初始化时依赖的窗口与调试绘制管理器。
    struct RenderSystemInitInfo
    {
        /// 引用当前流程使用的窗口系统。
        std::shared_ptr<WindowSystem> window_system;
        /// 引用当前流程使用的管理器。
        std::shared_ptr<DebugDrawManager> debugdraw_manager;
    };

    /// 描述编辑器窗口中实际显示游戏画面的矩形区域。
    struct EngineContentViewport
    {
        /// 视口左上角相对窗口的 X 坐标。
        float x { 0.f};
        /// 视口左上角相对窗口的 Y 坐标。
        float y { 0.f};
        /// 视口宽度。
        float width { 0.f};
        /// 视口高度。
        float height { 0.f};
    };

    /// 连接逻辑交换数据、渲染场景、GPU 资源、相机和渲染管线。
    class RenderSystem
    {
    public:
        /// 构造 RenderSystem 实例所需的状态。
        RenderSystem() = default;
        /// 释放 RenderSystem 实例所需的状态。
        ~RenderSystem();

        /// 初始化当前对象。
        void initialize(RenderSystemInitInfo init_info);
        /// 更新当前对象。
        void tick(float delta_time);
        /// 清理当前对象。
        void clear();

        /// 交换逻辑写入缓冲与渲染读取缓冲，使本帧提交的数据可被渲染线程读取。
        void                          swapLogicRenderData();
        /// 返回逻辑与渲染之间的双缓冲交换上下文。
        RenderSwapContext&            getSwapContext();
        /// 返回渲染相机。
        std::shared_ptr<RenderCamera> getRenderCamera() const;
        /// 返回当前使用的底层 RHI 实例。
        std::shared_ptr<RHI>          getRHI() const;

        /// 设置渲染管线类型。
        void      setRenderPipelineType(RENDER_PIPELINE_TYPE pipeline_type);
        // Changes the next frame's vignette without rebuilding pipelines or framebuffers.
        /// 更新暗角参数，下一帧记录命令时生效。
        void setVignetteSettings(const VignetteSettings& settings);
        /// 把编辑器 WindowUI 连接到 UI Pass，并初始化 ImGui 渲染后端。
        void      initializeUIRenderBackend(WindowUI* window_ui);
        /// 更新编辑器内容视口，并同步相机宽高比。
        void      updateEngineContentViewport(float offset_x, float offset_y, float width, float height);
        /// 返回网格。
        uint32_t  getGuidOfPickedMesh(const Vector2& picked_uv);
        /// 返回网格。
        GObjectID getGObjectIDByMeshID(uint32_t mesh_id) const;

        /// 返回当前编辑器内容视口的坐标和尺寸。
        EngineContentViewport getEngineContentViewport() const;

        /// 创建axis 数据。
        void createAxis(std::array<RenderEntity, 3> axis_entities, std::array<RenderMeshData, 3> mesh_datas);
        /// 设置visible_axis 数据。
        void setVisibleAxis(std::optional<RenderEntity> axis);
        /// 设置selected_axis 数据。
        void setSelectedAxis(size_t selected_axis);
        /// 返回goinstance_id_allocator 数据。
        GuidAllocator<GameObjectPartId>& getGOInstanceIdAllocator();
        /// 返回网格资产。
        GuidAllocator<MeshSourceDesc>&   getMeshAssetIdAllocator();

        /// 清理关卡。
        void clearForLevelReloading();

    private:
        /// 保存当前对象使用的渲染管线类型。
        RENDER_PIPELINE_TYPE m_render_pipeline_type {RENDER_PIPELINE_TYPE::DEFERRED_PIPELINE};

        /// 保存当前对象使用的上下文。
        RenderSwapContext m_swap_context;

        /// 引用当前流程使用的m_rhi 数据。
        std::shared_ptr<RHI>                m_rhi;
        /// 引用当前流程使用的渲染相机。
        std::shared_ptr<RenderCamera>       m_render_camera;
        /// 引用当前流程使用的渲染场景。
        std::shared_ptr<RenderScene>        m_render_scene;
        /// 引用当前流程使用的渲染资源。
        std::shared_ptr<RenderResourceBase> m_render_resource;
        /// 引用当前流程使用的渲染管线。
        std::shared_ptr<RenderPipelineBase> m_render_pipeline;

        /// 消费交换缓冲中的资源、对象、相机和粒子变更，并更新渲染场景。
        void processSwapData();
    };
} // namespace Piccolo
