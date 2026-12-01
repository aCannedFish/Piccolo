#pragma once

#include "runtime/function/framework/component/component.h"

#include "runtime/resource/res_type/components/mesh.h"

#include "runtime/function/render/render_object.h"

#include <vector>

namespace Piccolo
{
    /// 封装 RenderSwapContext 类型相关的数据和操作。
    class RenderSwapContext;

    REFLECTION_TYPE(MeshComponent)
    /// 封装 MeshComponent 类型相关的数据和操作。
    CLASS(MeshComponent : public Component, WhiteListFields)
    {
        REFLECTION_BODY(MeshComponent)
    public:
        /// 构造 MeshComponent 实例所需的状态。
        MeshComponent() {};

        /// 资源反序列化后连接父对象，并创建组件运行时依赖。
        void postLoadResource(std::weak_ptr<GObject> parent_object) override;

        /// 返回raw_meshes 数据。
        const std::vector<GameObjectPartDesc>& getRawMeshes() const { return m_raw_meshes; }

        /// 更新当前对象。
        void tick(float delta_time) override;

    private:
        META(Enable)
        /// 保存网格。
        MeshComponentRes m_mesh_res;

        /// 保存原始网格网格集合。
        std::vector<GameObjectPartDesc> m_raw_meshes;
    };
} // namespace Piccolo
