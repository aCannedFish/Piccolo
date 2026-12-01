#pragma once

#include "runtime/function/framework/object/object_id_allocator.h"

#include "runtime/function/render/light.h"
#include "runtime/function/render/render_common.h"
#include "runtime/function/render/render_entity.h"
#include "runtime/function/render/render_guid_allocator.h"
#include "runtime/function/render/render_object.h"

#include <optional>
#include <vector>

namespace Piccolo
{
    /// 封装 RenderResource 类型相关的数据和操作。
    class RenderResource;
    /// 封装 RenderCamera 类型相关的数据和操作。
    class RenderCamera;

    /// 封装 RenderScene 类型相关的数据和操作。
    class RenderScene
    {
    public:
        // light
        /// 保存当前对象使用的光源。
        AmbientLight      m_ambient_light;
        /// 保存当前对象使用的光源。
        PDirectionalLight m_directional_light;
        /// 保存当前对象使用的光源列表。
        PointLightList    m_point_light_list;

        // render entities
        /// 保存当前流程维护的渲染集合。
        std::vector<RenderEntity> m_render_entities;

        // axis, for editor
        /// 保存当前对象使用的渲染。
        std::optional<RenderEntity> m_render_axis;

        // visible objects (updated per frame)
        /// 保存当前流程维护的光源网格集合。
        std::vector<RenderMeshNode> m_directional_light_visible_mesh_nodes;
        /// 保存当前流程维护的网格集合。
        std::vector<RenderMeshNode> m_point_lights_visible_mesh_nodes;
        /// 保存当前流程维护的相机网格集合。
        std::vector<RenderMeshNode> m_main_camera_visible_mesh_nodes;
        /// 保存当前对象使用的节点。
        RenderAxisNode              m_axis_node;

        // clear
        /// 清理当前对象。
        void clear();

        // update visible objects in each frame
        /// 更新visible_objects 数据。
        void updateVisibleObjects(std::shared_ptr<RenderResource> render_resource,
                                  std::shared_ptr<RenderCamera>   camera);

        // set visible nodes ptr in render pass
        /// 设置visible_nodes_reference 数据。
        void setVisibleNodesReference();

        /// 返回实例。
        GuidAllocator<GameObjectPartId>&   getInstanceIdAllocator();
        /// 返回网格资产。
        GuidAllocator<MeshSourceDesc>&     getMeshAssetIdAllocator();
        /// 返回材质。
        GuidAllocator<MaterialSourceDesc>& getMaterialAssetdAllocator();

        /// 添加实例映射表。
        void      addInstanceIdToMap(uint32_t instance_id, GObjectID go_id);
        /// 返回网格。
        GObjectID getGObjectIDByMeshID(uint32_t mesh_id) const;
        /// 删除渲染实体。
        void      deleteEntityByGObjectID(GObjectID go_id);

        /// 清理关卡。
        void clearForLevelReloading();

    private:
        /// 保存当前对象使用的实例。
        GuidAllocator<GameObjectPartId>   m_instance_id_allocator;
        /// 保存当前对象使用的网格资产。
        GuidAllocator<MeshSourceDesc>     m_mesh_asset_id_allocator;
        /// 保存当前对象使用的材质资产。
        GuidAllocator<MaterialSourceDesc> m_material_asset_id_allocator;

        /// 保存当前流程维护的网格对象映射表集合。
        std::unordered_map<uint32_t, GObjectID> m_mesh_object_id_map;

        /// 更新光源。
        void updateVisibleObjectsDirectionalLight(std::shared_ptr<RenderResource> render_resource,
                                                  std::shared_ptr<RenderCamera>   camera);
        /// 更新光源。
        void updateVisibleObjectsPointLight(std::shared_ptr<RenderResource> render_resource);
        /// 更新相机。
        void updateVisibleObjectsMainCamera(std::shared_ptr<RenderResource> render_resource,
                                            std::shared_ptr<RenderCamera>   camera);
        /// 更新visible_objects_axis 数据。
        void updateVisibleObjectsAxis(std::shared_ptr<RenderResource> render_resource);
        /// 更新粒子。
        void updateVisibleObjectsParticle(std::shared_ptr<RenderResource> render_resource);
    };
} // namespace Piccolo
