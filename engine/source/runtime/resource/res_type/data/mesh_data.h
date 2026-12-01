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
        /// 保存当前对象使用的px 数据。
        float px;
        /// 保存当前对象使用的py 数据。
        float py;
        /// 保存当前对象使用的pz 数据。
        float pz;
        /// 保存当前对象使用的nx 数据。
        float nx;
        /// 保存当前对象使用的ny 数据。
        float ny;
        /// 保存当前对象使用的nz 数据。
        float nz;
        /// 保存当前对象使用的tx 数据。
        float tx;
        /// 保存当前对象使用的ty 数据。
        float ty;
        /// 保存当前对象使用的tz 数据。
        float tz;
        /// 保存当前对象使用的u 数据。
        float u;
        /// 保存当前对象使用的v 数据。
        float v;
    };

    REFLECTION_TYPE(SkeletonBinding)
    /// 封装 SkeletonBinding 类型相关的数据和操作。
    CLASS(SkeletonBinding, Fields)
    {
        REFLECTION_BODY(SkeletonBinding);

    public:
        /// 保存当前对象使用的index0 数据。
        int   index0;
        /// 保存当前对象使用的index1 数据。
        int   index1;
        /// 保存当前对象使用的index2 数据。
        int   index2;
        /// 保存当前对象使用的index3 数据。
        int   index3;
        /// 保存当前对象使用的weight0 数据。
        float weight0;
        /// 保存当前对象使用的weight1 数据。
        float weight1;
        /// 保存当前对象使用的weight2 数据。
        float weight2;
        /// 保存当前对象使用的weight3 数据。
        float weight3;
    };
    REFLECTION_TYPE(MeshData)
    /// 保存网格所需的配置与运行数据。
    CLASS(MeshData, Fields)
    {
        REFLECTION_BODY(MeshData);

    public:
        /// 保存当前流程维护的顶点缓冲区集合。
        std::vector<Vertex>          vertex_buffer;
        /// 保存当前流程维护的索引缓冲区集合。
        std::vector<int>             index_buffer;
        /// 保存当前流程维护的bind 数据集合。
        std::vector<SkeletonBinding> bind;
    };

} // namespace Piccolo