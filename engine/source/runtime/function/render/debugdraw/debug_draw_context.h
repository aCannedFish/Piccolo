#pragma once

#include "debug_draw_group.h"

namespace Piccolo
{
    /// 封装 DebugDrawContext 类型相关的数据和操作。
    class DebugDrawContext
    {
    public:
        /// 引用当前流程使用的m_debug_draw_groups 数据。
        std::vector<DebugDrawGroup*> m_debug_draw_groups;
        /// 尝试处理get_or_create_debug_draw_group 数据。
        DebugDrawGroup* tryGetOrCreateDebugDrawGroup(const std::string& name);
        /// 清理当前对象。
        void clear();
        /// 更新当前对象。
        void tick(float delta_time);
    
    private:
        /// 保存当前对象使用的m_mutex 数据。
        std::mutex m_mutex;
        /// 移除dead_primitives 数据。
        void removeDeadPrimitives(float delta_time);
    };

}