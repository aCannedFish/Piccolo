#pragma once

#include "runtime/function/render/interface/rhi.h"
#include "runtime/core/math/math_headers.h"

#include <array>

namespace Piccolo
{

    static const float k_debug_draw_infinity_life_time = -2.f;
    static const float k_debug_draw_one_frame = 0.0f;

    /// 列出类型可使用的离散取值。
    enum DebugDrawTimeType : uint8_t
    {
        _debugDrawTimeType_infinity,
        _debugDrawTimeType_one_frame,
        _debugDrawTimeType_common
    };

    /// 列出类型可使用的离散取值。
    enum DebugDrawPrimitiveType : uint8_t
    {
        _debug_draw_primitive_type_point = 0,
        _debug_draw_primitive_type_line,
        _debug_draw_primitive_type_triangle,
        _debug_draw_primitive_type_quad,
        _debug_draw_primitive_type_draw_box,
        _debug_draw_primitive_type_cylinder,
        _debug_draw_primitive_type_sphere,
        _debug_draw_primitive_type_capsule,
        _debug_draw_primitive_type_text,
        k_debug_draw_primitive_type_count
    };
    /// 列出FillMode 数据可使用的离散取值。
    enum FillMode : uint8_t
    {
        _FillMode_wireframe = 0,
        _FillMode_solid = 1,
        k_FillMode_count,
    };

    /// 封装 DebugDrawVertex 类型相关的数据和操作。
    struct DebugDrawVertex
    {
        /// 保存当前对象使用的pos 数据。
        Vector3 pos;
        /// 保存当前对象使用的color 数据。
        Vector4 color;
        /// 保存当前对象使用的texcoord 数据。
        Vector2 texcoord;
        /// 构造 DebugDrawVertex 实例所需的状态。
        DebugDrawVertex() { pos = Vector3(-1.0f, -1.0f, -1.0f); color = Vector4(-1.0f, -1.0f, -1.0f, -1.0f); texcoord = Vector2(-1.0f, -1.0f); }

        /// 返回binding_descriptions 数据。
        static std::array<RHIVertexInputBindingDescription, 1> getBindingDescriptions()
        {
            std::array<RHIVertexInputBindingDescription, 1>binding_descriptions;
            binding_descriptions[0].binding = 0;
            binding_descriptions[0].stride = sizeof(DebugDrawVertex);
            binding_descriptions[0].inputRate = RHI_VERTEX_INPUT_RATE_VERTEX;

            return binding_descriptions;
        }

        /// 返回attribute_descriptions 数据。
        static std::array<RHIVertexInputAttributeDescription, 3> getAttributeDescriptions()
        {
            std::array<RHIVertexInputAttributeDescription, 3> attribute_descriptions{};

            // position
            attribute_descriptions[0].binding = 0;
            attribute_descriptions[0].location = 0;
            attribute_descriptions[0].format = RHI_FORMAT_R32G32B32_SFLOAT;
            attribute_descriptions[0].offset = offsetof(DebugDrawVertex, pos);

            // color
            attribute_descriptions[1].binding = 0;
            attribute_descriptions[1].location = 1;
            attribute_descriptions[1].format = RHI_FORMAT_R32G32B32A32_SFLOAT;
            attribute_descriptions[1].offset = offsetof(DebugDrawVertex, color);

            // texcoord
            attribute_descriptions[2].binding = 0;
            attribute_descriptions[2].location = 2;
            attribute_descriptions[2].format = RHI_FORMAT_R32G32_SFLOAT;
            attribute_descriptions[2].offset = offsetof(DebugDrawVertex, texcoord);

            return attribute_descriptions;
        }
    };

    /// 封装 DebugDrawPrimitive 类型相关的数据和操作。
    class DebugDrawPrimitive
    {
    public:
        /// 保存当前对象使用的类型。
        DebugDrawTimeType m_time_type{ _debugDrawTimeType_infinity };
        /// 保存当前对象使用的m_life_time 数据。
        float m_life_time{ 0.f };
        /// 保存当前对象使用的m_fill_mode 数据。
        FillMode m_fill_mode{ _FillMode_wireframe };
        /// 记录false 数据是否成立或启用。
        bool m_no_depth_test = false;
    
    public:
        /// 检查time_out 数据。
        bool isTimeOut(float delta_time);
        /// 设置time 数据。
        void setTime(float in_life_time);
    
    private:
        bool m_rendered = false;// for one frame object
    };

    /// 封装 DebugDrawPoint 类型相关的数据和操作。
    class DebugDrawPoint : public DebugDrawPrimitive
    {
    public:
        /// 保存当前对象使用的顶点。
        DebugDrawVertex m_vertex;
        /// 保存当前对象使用的类型。
        static const DebugDrawPrimitiveType k_type_enum_value = _debug_draw_primitive_type_point;
    };

    /// 封装 DebugDrawLine 类型相关的数据和操作。
    class DebugDrawLine : public DebugDrawPrimitive
    {
    public:
        DebugDrawVertex m_vertex[2];
        /// 保存当前对象使用的类型。
        static const DebugDrawPrimitiveType k_type_enum_value = _debug_draw_primitive_type_line;
    };

    /// 封装 DebugDrawTriangle 类型相关的数据和操作。
    class DebugDrawTriangle : public DebugDrawPrimitive
    {
    public:
        DebugDrawVertex m_vertex[3];
        /// 保存当前对象使用的类型。
        static const DebugDrawPrimitiveType k_type_enum_value = _debug_draw_primitive_type_triangle;
    };

    /// 封装 DebugDrawQuad 类型相关的数据和操作。
    class DebugDrawQuad : public DebugDrawPrimitive
    {
    public:
        DebugDrawVertex m_vertex[4];

        /// 保存当前对象使用的类型。
        static const DebugDrawPrimitiveType k_type_enum_value = _debug_draw_primitive_type_quad;
    };

    /// 封装 DebugDrawBox 类型相关的数据和操作。
    class DebugDrawBox : public DebugDrawPrimitive
    {
    public:
        /// 保存当前对象使用的中心点。
        Vector3 m_center_point;
        /// 保存当前对象使用的半尺寸。
        Vector3 m_half_extents;
        /// 保存当前对象使用的m_color 数据。
        Vector4 m_color;
        /// 保存当前对象使用的m_rotate 数据。
        Vector4 m_rotate;

        /// 保存当前对象使用的类型。
        static const DebugDrawPrimitiveType k_type_enum_value = _debug_draw_primitive_type_draw_box;
    };

    /// 封装 DebugDrawCylinder 类型相关的数据和操作。
    class DebugDrawCylinder : public DebugDrawPrimitive
    {
    public:
        /// 保存当前对象使用的中心点。
        Vector3 m_center;
        /// 保存当前对象使用的m_rotate 数据。
        Vector4 m_rotate;
        /// 保存当前对象使用的m_radius 数据。
        float   m_radius{ 0.f };
        /// 保存当前对象使用的m_height 数据。
        float   m_height{ 0.f };
        /// 保存当前对象使用的m_color 数据。
        Vector4 m_color;

        /// 保存当前对象使用的类型。
        static const DebugDrawPrimitiveType k_type_enum_value = _debug_draw_primitive_type_cylinder;
    };
    /// 封装 DebugDrawSphere 类型相关的数据和操作。
    class DebugDrawSphere : public DebugDrawPrimitive
    {
    public:
        /// 保存当前对象使用的中心点。
        Vector3 m_center;
        /// 保存当前对象使用的m_radius 数据。
        float   m_radius{ 0.f };
        /// 保存当前对象使用的m_color 数据。
        Vector4 m_color;

        /// 保存当前对象使用的类型。
        static const DebugDrawPrimitiveType k_type_enum_value = _debug_draw_primitive_type_sphere;
    };

    /// 封装 DebugDrawCapsule 类型相关的数据和操作。
    class DebugDrawCapsule : public DebugDrawPrimitive
    {
    public:
        /// 保存当前对象使用的中心点。
        Vector3 m_center;
        /// 保存当前对象使用的旋转。
        Vector4 m_rotation;
        /// 保存当前对象使用的m_scale 数据。
        Vector3 m_scale;
        /// 保存当前对象使用的m_radius 数据。
        float   m_radius{ 0.f };
        /// 保存当前对象使用的m_height 数据。
        float   m_height{ 0.f };
        /// 保存当前对象使用的m_color 数据。
        Vector4 m_color;

        /// 保存当前对象使用的类型。
        static const DebugDrawPrimitiveType k_type_enum_value = _debug_draw_primitive_type_capsule;
    };

    /// 封装 DebugDrawText 类型相关的数据和操作。
    class DebugDrawText : public DebugDrawPrimitive
    {
    public:
        /// 保存当前对象使用的m_content 数据。
        std::string m_content;
        /// 保存当前对象使用的m_color 数据。
        Vector4     m_color;
        /// 保存当前对象使用的m_coordinate 数据。
        Vector3     m_coordinate;
        /// 保存当前对象使用的m_size 数据。
        int         m_size;
        /// 记录m_is_screen_text 数据是否成立或启用。
        bool        m_is_screen_text;

        /// 保存当前对象使用的类型。
        static const DebugDrawPrimitiveType k_type_enum_value = _debug_draw_primitive_type_text;
    };
}