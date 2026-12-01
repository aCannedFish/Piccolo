#pragma once

#include "runtime/core/math/matrix4.h"
#include "runtime/function/framework/object/object_id_allocator.h"

#include <string>
#include <vector>

namespace Piccolo
{
    REFLECTION_TYPE(GameObjectMeshDesc)
    /// 保存对象网格所需的配置与运行数据。
    STRUCT(GameObjectMeshDesc, Fields)
    {
        REFLECTION_BODY(GameObjectMeshDesc)
        /// 保存当前对象使用的网格文件。
        std::string m_mesh_file;
    };

    REFLECTION_TYPE(SkeletonBindingDesc)
    /// 保存骨架所需的配置与运行数据。
    STRUCT(SkeletonBindingDesc, Fields)
    {
        REFLECTION_BODY(SkeletonBindingDesc)
        /// 保存当前对象使用的骨架文件。
        std::string m_skeleton_binding_file;
    };

    REFLECTION_TYPE(SkeletonAnimationResultTransform)
    /// 封装 SkeletonAnimationResultTransform 类型相关的数据和操作。
    STRUCT(SkeletonAnimationResultTransform, WhiteListFields)
    {
        REFLECTION_BODY(SkeletonAnimationResultTransform)
        /// 保存当前对象使用的m_matrix 数据。
        Matrix4x4 m_matrix;
    };

    REFLECTION_TYPE(SkeletonAnimationResult)
    /// 封装 SkeletonAnimationResult 类型相关的数据和操作。
    STRUCT(SkeletonAnimationResult, Fields)
    {
        REFLECTION_BODY(SkeletonAnimationResult)
        /// 保存当前流程维护的m_transforms 数据集合。
        std::vector<SkeletonAnimationResultTransform> m_transforms;
    };

    REFLECTION_TYPE(GameObjectMaterialDesc)
    /// 保存对象材质所需的配置与运行数据。
    STRUCT(GameObjectMaterialDesc, Fields)
    {
        REFLECTION_BODY(GameObjectMaterialDesc)
        /// 保存当前对象使用的纹理文件。
        std::string m_base_color_texture_file;
        /// 保存当前对象使用的纹理文件。
        std::string m_metallic_roughness_texture_file;
        /// 保存当前对象使用的法线纹理文件。
        std::string m_normal_texture_file;
        /// 保存当前对象使用的纹理文件。
        std::string m_occlusion_texture_file;
        /// 保存当前对象使用的纹理文件。
        std::string m_emissive_texture_file;
        /// 记录纹理是否成立或启用。
        bool        m_with_texture {false};
    };

    REFLECTION_TYPE(GameObjectTransformDesc)
    /// 保存对象变换所需的配置与运行数据。
    STRUCT(GameObjectTransformDesc, WhiteListFields)
    {
        REFLECTION_BODY(GameObjectTransformDesc)
        /// 保存当前对象使用的变换。
        Matrix4x4 m_transform_matrix {Matrix4x4::IDENTITY};
    };

    REFLECTION_TYPE(GameObjectPartDesc)
    /// 保存对象所需的配置与运行数据。
    STRUCT(GameObjectPartDesc, Fields)
    {
        REFLECTION_BODY(GameObjectPartDesc)
        /// 保存当前对象使用的网格。
        GameObjectMeshDesc      m_mesh_desc;
        /// 保存当前对象使用的材质。
        GameObjectMaterialDesc  m_material_desc;
        /// 保存当前对象使用的变换。
        GameObjectTransformDesc m_transform_desc;
        /// 记录动画是否成立或启用。
        bool                    m_with_animation {false};
        /// 保存当前对象使用的骨架。
        SkeletonBindingDesc     m_skeleton_binding_desc;
        /// 保存当前对象使用的骨架动画结果。
        SkeletonAnimationResult m_skeleton_animation_result;
    };

    constexpr size_t k_invalid_part_id = std::numeric_limits<size_t>::max();

    /// 封装 GameObjectPartId 类型相关的数据和操作。
    struct GameObjectPartId
    {
        /// 保存当前对象使用的m_go_id 数据。
        GObjectID m_go_id {k_invalid_gobject_id};
        /// 保存当前对象使用的m_part_id 数据。
        size_t    m_part_id {k_invalid_part_id};

        /// 执行该类型定义的运算，并返回运算结果。
        bool   operator==(const GameObjectPartId& rhs) const { return m_go_id == rhs.m_go_id && m_part_id == rhs.m_part_id; }
        /// 返回数值。
        size_t getHashValue() const { return m_go_id ^ (m_part_id << 1); }
        /// 检查valid 数据。
        bool   isValid() const { return m_go_id != k_invalid_gobject_id && m_part_id != k_invalid_part_id; }
    };

    /// 保存对象所需的配置与运行数据。
    class GameObjectDesc
    {
    public:
        /// 构造 GameObjectDesc 实例所需的状态。
        GameObjectDesc() : m_go_id(0) {}
        /// 构造 GameObjectDesc 实例所需的状态。
        GameObjectDesc(size_t go_id, const std::vector<GameObjectPartDesc>& parts) :
            m_go_id(go_id), m_object_parts(parts)
        {}

        GObjectID                              getId() const { return m_go_id; }
        /// 返回对象。
        const std::vector<GameObjectPartDesc>& getObjectParts() const { return m_object_parts; }

    private:
        /// 保存当前对象使用的m_go_id 数据。
        GObjectID                       m_go_id {k_invalid_gobject_id};
        /// 保存当前流程维护的对象集合。
        std::vector<GameObjectPartDesc> m_object_parts;
    };
} // namespace Piccolo

template<>
/// 封装 std 类型相关的数据和操作。
struct std::hash<Piccolo::GameObjectPartId>
{
    /// 执行该类型定义的运算，并返回运算结果。
    size_t operator()(const Piccolo::GameObjectPartId& rhs) const noexcept { return rhs.getHashValue(); }
};
