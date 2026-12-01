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
        /// 保存顶点。
        uint32_t           vertex_count {0};
        /// 保存位置集合。
        std::vector<float> positions;
        /// 保存法线集合。
        std::vector<float> normals;
        /// 保存切线集合。
        std::vector<float> tangents;
        /// 保存纹理坐标集合。
        std::vector<float> uvs;
    };

    /// 封装 RawIndexBuffer 类型相关的数据和操作。
    struct RawIndexBuffer
    {
        /// 保存类型。
        PrimitiveType         primitive_type {PrimitiveType::triangle};
        /// 保存数量。
        uint32_t              primitive_count {0};
        /// 保存索引集合。
        std::vector<uint32_t> indices;
    };

    /// 封装 MaterialTexture 类型相关的数据和操作。
    struct MaterialTexture
    {
        /// 保存基础色颜色。
        std::string base_color;
        /// 保存金属度粗糙度。
        std::string metallic_roughness;
        /// 保存法线。
        std::string normal;
    };

    /// 保存网格所需的配置与运行数据。
    struct StaticMeshData
    {
        /// 保存顶点缓冲区。
        RawVertexBuffer vertex_buffer;
        /// 保存索引缓冲区。
        RawIndexBuffer  index_buffer;
        /// 保存材质纹理。
        MaterialTexture material_texture;
    };
} // namespace Piccolo
