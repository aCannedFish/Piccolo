#pragma once

#include "runtime/function/render/interface/rhi.h"
#include "debug_draw_pipeline.h"
#include "debug_draw_buffer.h"
#include "runtime/function/render/render_resource.h"
#include "debug_draw_context.h"
#include "debug_draw_font.h"


namespace Piccolo
{
    /// 管理调试绘制上下文、GPU 管线和各交换链图像的 framebuffer。
    class DebugDrawManager
    {
    public:
        /// 构造 DebugDrawManager 实例所需的状态。
        DebugDrawManager() {};
        /// 初始化当前对象。
        void initialize();
        /// 配置pipelines 数据。
        void setupPipelines();
        /// 准备渲染 Pass。
        void preparePassData(std::shared_ptr<RenderResourceBase> render_resource);
        /// 销毁该对象持有的运行时资源。
        void destory();
        /// 清理当前对象。
        void clear();
        /// 更新当前对象。
        void tick(float delta_time);
        /// 更新交换链。
        void updateAfterRecreateSwapchain();
        /// 尝试处理get_or_create_debug_draw_group 数据。
        DebugDrawGroup* tryGetOrCreateDebugDrawGroup(const std::string& name);
        
        /// 绘制当前对象。
        void draw(uint32_t current_swapchain_image_index);
        /// 释放 DebugDrawManager 实例所需的状态。
        ~DebugDrawManager() { destory(); }

    private:
        /// 交换渲染。
        void swapDataToRender();
        /// 绘制对象。
        void drawDebugObject(uint32_t current_swapchain_image_index);
        /// 准备缓冲区。
        void prepareDrawBuffer();
        /// 绘制point_line_triangle_box 数据。
        void drawPointLineTriangleBox(uint32_t current_swapchain_image_index);
        /// 绘制帧对象。
        void drawWireFrameObject(uint32_t current_swapchain_image_index);
        
        /// 保存互斥量。
        std::mutex m_mutex;
        /// 持有RHI 后端的引用或句柄。
        std::shared_ptr<RHI> m_rhi = nullptr;
        /// 引用当前流程使用的调试状态绘制参数管线。
        DebugDrawPipeline* m_debug_draw_pipeline[DebugDrawPipelineType::_debug_draw_pipeline_type_count] = {};
        
        /// 持有缓冲区分配器的引用或句柄。
        DebugDrawAllocator* m_buffer_allocator = nullptr;

        /// 保存上下文。
        DebugDrawContext m_debug_draw_context;

        /// 保存渲染。
        DebugDrawGroup m_debug_draw_group_for_render;

        /// 持有字体的引用或句柄。
        DebugDrawFont* m_font = nullptr;

        /// 保存图像视图。
        Matrix4x4 m_proj_view_matrix;
        
        /// 保存起始位置偏移集合。
        size_t m_point_start_offset;
        /// 保存偏移集合。
        size_t m_point_end_offset;
        /// 保存行号起始位置偏移集合。
        size_t m_line_start_offset;
        /// 保存行号偏移集合。
        size_t m_line_end_offset;
        /// 保存三角形起始位置偏移集合。
        size_t m_triangle_start_offset;
        /// 保存三角形偏移集合。
        size_t m_triangle_end_offset;
        /// 保存起始位置偏移集合。
        size_t m_no_depth_test_point_start_offset;
        /// 保存偏移集合。
        size_t m_no_depth_test_point_end_offset;
        /// 保存行号起始位置偏移集合。
        size_t m_no_depth_test_line_start_offset;
        /// 保存行号偏移集合。
        size_t m_no_depth_test_line_end_offset;
        /// 保存三角形起始位置偏移集合。
        size_t m_no_depth_test_triangle_start_offset;
        /// 保存三角形偏移集合。
        size_t m_no_depth_test_triangle_end_offset;
        /// 保存文本起始位置偏移集合。
        size_t m_text_start_offset;
        /// 保存文本偏移集合。
        size_t m_text_end_offset;
    };

}
