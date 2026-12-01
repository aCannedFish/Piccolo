#pragma once

#include "runtime/function/render/interface/rhi.h"
#include "debug_draw_pipeline.h"
#include "debug_draw_buffer.h"
#include "runtime/function/render/render_resource.h"
#include "debug_draw_context.h"
#include "debug_draw_font.h"


namespace Piccolo
{
    /// 管理的生命周期、缓存与访问入口。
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
        /// 执行 destory 对应的处理流程。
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
        /// 执行 swapDataToRender 对应的处理流程。
        void swapDataToRender();
        /// 绘制对象。
        void drawDebugObject(uint32_t current_swapchain_image_index);
        /// 准备缓冲区。
        void prepareDrawBuffer();
        /// 绘制point_line_triangle_box 数据。
        void drawPointLineTriangleBox(uint32_t current_swapchain_image_index);
        /// 绘制帧对象。
        void drawWireFrameObject(uint32_t current_swapchain_image_index);
        
        /// 保存当前对象使用的m_mutex 数据。
        std::mutex m_mutex;
        /// 引用当前流程使用的nullptr 数据。
        std::shared_ptr<RHI> m_rhi = nullptr;
        DebugDrawPipeline* m_debug_draw_pipeline[DebugDrawPipelineType::_debug_draw_pipeline_type_count] = {};
        
        /// 引用当前流程使用的nullptr 数据。
        DebugDrawAllocator* m_buffer_allocator = nullptr;

        /// 保存当前对象使用的上下文。
        DebugDrawContext m_debug_draw_context;

        /// 保存当前对象使用的渲染。
        DebugDrawGroup m_debug_draw_group_for_render;

        /// 引用当前流程使用的nullptr 数据。
        DebugDrawFont* m_font = nullptr;

        /// 保存当前对象使用的m_proj_view_matrix 数据。
        Matrix4x4 m_proj_view_matrix;
        
        /// 保存当前对象使用的m_point_start_offset 数据。
        size_t m_point_start_offset;
        /// 保存当前对象使用的m_point_end_offset 数据。
        size_t m_point_end_offset;
        /// 保存当前对象使用的m_line_start_offset 数据。
        size_t m_line_start_offset;
        /// 保存当前对象使用的m_line_end_offset 数据。
        size_t m_line_end_offset;
        /// 保存当前对象使用的m_triangle_start_offset 数据。
        size_t m_triangle_start_offset;
        /// 保存当前对象使用的m_triangle_end_offset 数据。
        size_t m_triangle_end_offset;
        /// 保存当前对象使用的m_no_depth_test_point_start_offset 数据。
        size_t m_no_depth_test_point_start_offset;
        /// 保存当前对象使用的m_no_depth_test_point_end_offset 数据。
        size_t m_no_depth_test_point_end_offset;
        /// 保存当前对象使用的m_no_depth_test_line_start_offset 数据。
        size_t m_no_depth_test_line_start_offset;
        /// 保存当前对象使用的m_no_depth_test_line_end_offset 数据。
        size_t m_no_depth_test_line_end_offset;
        /// 保存当前对象使用的m_no_depth_test_triangle_start_offset 数据。
        size_t m_no_depth_test_triangle_start_offset;
        /// 保存当前对象使用的m_no_depth_test_triangle_end_offset 数据。
        size_t m_no_depth_test_triangle_end_offset;
        /// 保存当前对象使用的m_text_start_offset 数据。
        size_t m_text_start_offset;
        /// 保存当前对象使用的m_text_end_offset 数据。
        size_t m_text_end_offset;
    };

}
