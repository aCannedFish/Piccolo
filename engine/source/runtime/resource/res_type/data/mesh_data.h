#pragma once
#include "runtime/core/meta/reflection/reflection.h"

#include <string>
#include <vector>
namespace Piccolo
{

    REFLECTION_TYPE(Vertex)
    /// 封装 Vertex 类型相关的数据和操作。
    CLASS(Vertex, Fields)
    {
        REFLECTION_BODY(Vertex);

    public:
        /// 保存位置 X 分量。
        float px;
        /// 保存位置 Y 分量。
        float py;
        /// 保存位置 Z 分量。
        float pz;
        /// 保存法线 X 分量。
        float nx;
        /// 保存法线 Y 分量。
        float ny;
        /// 保存法线 Z 分量。
        float nz;
        /// 保存切线 X 分量。
        float tx;
        /// 保存切线 Y 分量。
        float ty;
        /// 保存切线 Z 分量。
        float tz;
        /// 保存纹理 U 坐标。
        float u;
        /// 保存纹理 V 坐标。
        float v;
    };

    REFLECTION_TYPE(SkeletonBinding)
    /// 封装 SkeletonBinding 类型相关的数据和操作。
    CLASS(SkeletonBinding, Fields)
    {
        REFLECTION_BODY(SkeletonBinding);

    public:
        /// 保存第一关节索引。
        int   index0;
        /// 保存第二关节索引。
        int   index1;
        /// 保存第三关节索引。
        int   index2;
        /// 保存第四关节索引。
        int   index3;
        /// 保存第一关节权重。
        float weight0;
        /// 保存第二关节权重。
        float weight1;
        /// 保存第三关节权重。
        float weight2;
        /// 保存第四关节权重。
        float weight3;
    };
    REFLECTION_TYPE(MeshData)
    /// 保存网格所需的配置与运行数据。
    CLASS(MeshData, Fields)
    {
        REFLECTION_BODY(MeshData);

    public:
        /// 保存顶点缓冲区集合。
        std::vector<Vertex>          vertex_buffer;
        /// 保存索引缓冲区集合。
        std::vector<int>             index_buffer;
        /// 保存蒙皮绑定集合。
        std::vector<SkeletonBinding> bind;
    };

} // namespace Piccolo