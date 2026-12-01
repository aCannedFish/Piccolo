#pragma once

#include "debug_draw_primitive.h"
#include "debug_draw_font.h"
#include <mutex>
#include <list>

namespace Piccolo
{
    /// 封装 DebugDrawGroup 类型相关的数据和操作。
    class DebugDrawGroup
    {
    private:
        /// 保存当前对象使用的m_mutex 数据。
        std::mutex m_mutex;

        /// 保存当前对象使用的m_name 数据。
        std::string m_name;

        /// 保存当前对象使用的m_points 数据。
        std::list<DebugDrawPoint>    m_points;
        /// 保存当前对象使用的m_lines 数据。
        std::list<DebugDrawLine>     m_lines;
        /// 保存当前对象使用的m_triangles 数据。
        std::list<DebugDrawTriangle> m_triangles;
        /// 保存当前对象使用的m_quads 数据。
        std::list<DebugDrawQuad>     m_quads;
        /// 保存当前对象使用的m_boxes 数据。
        std::list<DebugDrawBox>      m_boxes;
        /// 保存当前对象使用的m_cylinders 数据。
        std::list<DebugDrawCylinder> m_cylinders;
        /// 保存当前对象使用的m_spheres 数据。
        std::list<DebugDrawSphere>   m_spheres;
        /// 保存当前对象使用的m_capsules 数据。
        std::list<DebugDrawCapsule>  m_capsules;
        /// 保存当前对象使用的m_texts 数据。
        std::list<DebugDrawText>     m_texts;

    public:
        /// 释放 DebugDrawGroup 实例所需的状态。
        virtual ~DebugDrawGroup();
        /// 初始化当前对象。
        void initialize();
        /// 清理当前对象。
        void clear();
        /// 清理data 数据。
        void clearData();
        /// 设置name 数据。
        void setName(const std::string& name);
        /// 返回name 数据。
        const std::string& getName() const;
        
        /// 添加point 数据。
        void addPoint(const Vector3& position, 
                      const Vector4& color, 
                      const float    life_time = k_debug_draw_one_frame, 
                      const bool     no_depth_test = true);

        /// 添加line 数据。
        void addLine(const Vector3& point0,
                     const Vector3& point1,
                     const Vector4& color0,
                     const Vector4& color1,
                     const float    life_time = k_debug_draw_one_frame,
                     const bool     no_depth_test = true);

        /// 添加triangle 数据。
        void addTriangle(const Vector3& point0,
                         const Vector3& point1,
                         const Vector3& point2,
                         const Vector4& color0,
                         const Vector4& color1,
                         const Vector4& color2,
                         const float    life_time = k_debug_draw_one_frame,
                         const bool     no_depth_test = true,
                         const FillMode fillmod = _FillMode_wireframe);

        /// 添加quad 数据。
        void addQuad(const Vector3& point0,
                     const Vector3& point1,
                     const Vector3& point2,
                     const Vector3& point3,
                     const Vector4& color0,
                     const Vector4& color1,
                     const Vector4& color2,
                     const Vector4& color3,
                     const float    life_time = k_debug_draw_one_frame,
                     const bool     no_depth_test = true,
                     const FillMode fillmode = _FillMode_wireframe);

        /// 添加box 数据。
        void addBox(const Vector3& center_point,
                    const Vector3& half_extends,
                    const Vector4& rotate,
                    const Vector4& color,
                    const float    life_time = k_debug_draw_one_frame,
                    const bool     no_depth_test = true);

        /// 添加sphere 数据。
        void addSphere(const Vector3& center, 
                       const float    radius,
                       const Vector4& color, 
                       const float    life_time, 
                       const bool     no_depth_test = true);

        /// 添加cylinder 数据。
        void addCylinder(const Vector3& center,
                         const float    radius,
                         const float    height,
                         const Vector4& rotate,
                         const Vector4& color,
                         const float    life_time = k_debug_draw_one_frame, 
                         const bool     no_depth_test = true);

        /// 添加capsule 数据。
        void addCapsule(const Vector3& center,
                        const Vector4& rotation,
                        const Vector3& scale,
                        const float    radius,
                        const float    height,
                        const Vector4& color,
                        const float    life_time = k_debug_draw_one_frame,
                        const bool     no_depth_test = true);

        /// 添加text 数据。
        void addText(const std::string& content,
                     const Vector4&     color,
                     const Vector3&     coordinate,
                     const int          size,
                     const bool         is_screen_text,
                     const float        life_time = k_debug_draw_one_frame);

        /// 移除dead_primitives 数据。
        void removeDeadPrimitives(float delta_time);
        /// 合并from 数据。
        void mergeFrom(DebugDrawGroup* group);

        /// 返回point_count 数据。
        size_t getPointCount(bool no_depth_test) const;
        /// 返回line_count 数据。
        size_t getLineCount(bool no_depth_test) const;
        /// 返回triangle_count 数据。
        size_t getTriangleCount(bool no_depth_test) const;
        /// 返回uniform_dynamic_data_count 数据。
        size_t getUniformDynamicDataCount() const;

        /// 写入point_data 数据。
        void writePointData(std::vector<DebugDrawVertex>& vertexs, bool no_depth_test);
        /// 写入line_data 数据。
        void writeLineData(std::vector<DebugDrawVertex>& vertexs, bool no_depth_test);
        /// 写入triangle_data 数据。
        void writeTriangleData(std::vector<DebugDrawVertex>& vertexs, bool no_depth_test);
        /// 写入uniform_dynamic_data_to_cache 数据。
        void writeUniformDynamicDataToCache(std::vector<std::pair<Matrix4x4, Vector4> >& datas);
        /// 写入text_data 数据。
        void writeTextData(std::vector<DebugDrawVertex>& vertexs, DebugDrawFont* font, Matrix4x4 m_proj_view_matrix);

        /// 返回sphere_count 数据。
        size_t getSphereCount(bool no_depth_test) const;
        /// 返回cylinder_count 数据。
        size_t getCylinderCount(bool no_depth_test) const;
        /// 返回capsule_count 数据。
        size_t getCapsuleCount(bool no_depth_test) const;
        /// 返回text_character_count 数据。
        size_t getTextCharacterCount() const;

    };
}