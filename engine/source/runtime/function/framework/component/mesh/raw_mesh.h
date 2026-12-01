#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace Piccolo
{
    /// 列出类型可使用的离散取值。
    enum class PrimitiveType
    {
        point,
        line,
        triangle,
        quad
    };

    /// 封装 RawVertexBuffer 类型相关的数据和操作。
    struct RawVertexBuffer
    {
        /// 保存当前对象使用的顶点。
        uint32_t           vertex_count {0};
        /// 保存当前流程维护的positions 数据集合。
        std::vector<float> positions;
        /// 保存当前流程维护的normals 数据集合。
        std::vector<float> normals;
        /// 保存当前流程维护的tangents 数据集合。
        std::vector<float> tangents;
        /// 保存当前流程维护的uvs 数据集合。
        std::vector<float> uvs;
    };

    /// 封装 RawIndexBuffer 类型相关的数据和操作。
    struct RawIndexBuffer
    {
        /// 保存当前对象使用的类型。
        PrimitiveType         primitive_type {PrimitiveType::triangle};
        /// 保存当前对象使用的primitive_count 数据。
        uint32_t              primitive_count {0};
        /// 保存当前流程维护的indices 数据集合。
        std::vector<uint32_t> indices;
    };

    /// 封装 MaterialTexture 类型相关的数据和操作。
    struct MaterialTexture
    {
        /// 保存当前对象使用的base_color 数据。
        std::string base_color;
        /// 保存当前对象使用的metallic_roughness 数据。
        std::string metallic_roughness;
        /// 保存当前对象使用的法线。
        std::string normal;
    };

    /// 保存网格所需的配置与运行数据。
    struct StaticMeshData
    {
        /// 保存当前对象使用的顶点缓冲区。
        RawVertexBuffer vertex_buffer;
        /// 保存当前对象使用的索引缓冲区。
        RawIndexBuffer  index_buffer;
        /// 保存当前对象使用的材质纹理。
        MaterialTexture material_texture;
    };
} // namespace Piccolo
