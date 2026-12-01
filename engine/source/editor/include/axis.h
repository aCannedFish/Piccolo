#pragma once

#include "runtime/function/render/render_entity.h"
#include "runtime/function/render/render_type.h"

namespace Piccolo
{
    /// 封装 EditorTranslationAxis 类型相关的数据和操作。
    class EditorTranslationAxis : public RenderEntity
    {
    public:
        /// 构造 EditorTranslationAxis 实例所需的状态。
        EditorTranslationAxis();
        /// 保存当前对象使用的网格。
        RenderMeshData m_mesh_data;
    };

    /// 封装 EditorRotationAxis 类型相关的数据和操作。
    class EditorRotationAxis : public RenderEntity
    {
    public:
        /// 构造 EditorRotationAxis 实例所需的状态。
        EditorRotationAxis();
        /// 保存当前对象使用的网格。
        RenderMeshData m_mesh_data;
    };

    /// 封装 EditorScaleAxis 类型相关的数据和操作。
    class EditorScaleAxis : public RenderEntity
    {
    public:
        /// 构造 EditorScaleAxis 实例所需的状态。
        EditorScaleAxis();
        /// 保存当前对象使用的网格。
        RenderMeshData m_mesh_data;
    };
} // namespace Piccolo
