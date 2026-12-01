#pragma once
#include "runtime/core/math/transform.h"
#include "runtime/core/meta/reflection/reflection.h"

namespace Piccolo
{
    REFLECTION_TYPE(SubMeshRes)
    /// 保存网格所需的配置与运行数据。
    CLASS(SubMeshRes, Fields)
    {
        REFLECTION_BODY(SubMeshRes);

    public:
        /// 保存文件。
        std::string m_obj_file_ref;
        /// 保存变换。
        Transform   m_transform;
        /// 保存材质。
        std::string m_material;
    };

    REFLECTION_TYPE(MeshComponentRes)
    /// 保存网格组件所需的配置与运行数据。
    CLASS(MeshComponentRes, Fields)
    {
        REFLECTION_BODY(MeshComponentRes);

    public:
        /// 保存子资源网格集合。
        std::vector<SubMeshRes> m_sub_meshes;
    };
} // namespace Piccolo