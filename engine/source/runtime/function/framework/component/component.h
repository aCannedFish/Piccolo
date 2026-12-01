#pragma once
#include "runtime/core/meta/reflection/reflection.h"

namespace Piccolo
{
    /// 封装 GObject 类型相关的数据和操作。
    class GObject;
    // Component
    REFLECTION_TYPE(Component)
    /// 封装 Component 类型相关的数据和操作。
    CLASS(Component, WhiteListFields)
    {
        REFLECTION_BODY(Component)
    protected:
        /// 引用当前流程使用的对象。
        std::weak_ptr<GObject> m_parent_object;
        /// 记录m_is_dirty 数据是否成立或启用。
        bool                   m_is_dirty {false};
        /// 记录m_is_scale_dirty 数据是否成立或启用。
        bool                   m_is_scale_dirty {false};

    public:
        /// 构造 Component 实例所需的状态。
        Component() = default;
        /// 释放 Component 实例所需的状态。
        virtual ~Component() {}

        // Instantiating the component after definition loaded
        /// 执行 postLoadResource 对应的处理流程。
        virtual void postLoadResource(std::weak_ptr<GObject> parent_object) { m_parent_object = parent_object; }

        /// 更新当前对象。
        virtual void tick(float delta_time) {};

        /// 检查dirty 数据。
        bool isDirty() const { return m_is_dirty; }

        /// 设置dirty_flag 数据。
        void setDirtyFlag(bool is_dirty) { m_is_dirty = is_dirty; }

        /// 记录编辑器是否成立或启用。
        bool m_tick_in_editor_mode {false};
    };

} // namespace Piccolo
