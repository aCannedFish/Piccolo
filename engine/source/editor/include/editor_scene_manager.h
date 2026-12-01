#pragma once

#include "editor/include/axis.h"

#include "runtime/function/framework/object/object.h"
#include "runtime/function/render/render_object.h"

#include <memory>

namespace Piccolo
{
    /// 封装 PiccoloEditor 类型相关的数据和操作。
    class PiccoloEditor;
    /// 封装 RenderCamera 类型相关的数据和操作。
    class RenderCamera;
    /// 封装 RenderEntity 类型相关的数据和操作。
    class RenderEntity;

    /// 列出编辑器可使用的离散取值。
    enum class EditorAxisMode : int
    {
        TranslateMode = 0,
        RotateMode = 1,
        ScaleMode = 2,
        Default = 3
    };

    /// 管理编辑器场景的生命周期、缓存与访问入口。
    class EditorSceneManager
    {
    public:
        /// 初始化当前对象。
        void initialize();
        /// 更新当前对象。
        void tick(float delta_time);

    public:
        /// 更新cursor_on_axis 数据。
        size_t   updateCursorOnAxis(
            Vector2 cursor_uv,
            Vector2 game_engine_window_size);
        /// 绘制渲染实体。
        void drawSelectedEntityAxis();
        /// 返回selected_gobject 数据。
        std::weak_ptr<GObject> getSelectedGObject() const;
        /// 返回网格类型。
        RenderEntity* getAxisMeshByType(EditorAxisMode axis_mode);
        /// 处理gobject_selected 数据。
        void onGObjectSelected(GObjectID selected_gobject_id);
        /// 处理delete_selected_gobject 数据。
        void onDeleteSelectedGObject();
        /// 移动渲染实体。
        void moveEntity(float     new_mouse_pos_x,
            float     new_mouse_pos_y,
            float     last_mouse_pos_x,
            float     last_mouse_pos_y,
            Vector2   engine_window_pos,
            Vector2   engine_window_size,
            size_t    cursor_on_axis,
            Matrix4x4 model_matrix);

        /// 设置编辑器相机。
        void setEditorCamera(std::shared_ptr<RenderCamera> camera) { m_camera = camera; }
        /// 上传资源。
        void uploadAxisResource();
        /// 返回网格。
        size_t getGuidOfPickedMesh(const Vector2& picked_uv) const;

    public:
        /// 返回编辑器相机。
        std::shared_ptr<RenderCamera> getEditorCamera() { return m_camera; };

        /// 返回对象。
        GObjectID getSelectedObjectID() { return m_selected_gobject_id; };
        /// 返回对象。
        Matrix4x4 getSelectedObjectMatrix() { return m_selected_object_matrix; }
        /// 返回编辑器。
        EditorAxisMode getEditorAxisMode() { return m_axis_mode; }

        /// 设置对象。
        void setSelectedObjectID(GObjectID selected_gobject_id) { m_selected_gobject_id = selected_gobject_id; };
        /// 设置对象。
        void setSelectedObjectMatrix(Matrix4x4 new_object_matrix) { m_selected_object_matrix = new_object_matrix; }
        /// 设置编辑器。
        void setEditorAxisMode(EditorAxisMode new_axis_mode) { m_axis_mode = new_axis_mode; }
    private:
        /// 保存当前对象使用的m_translation_axis 数据。
        EditorTranslationAxis m_translation_axis;
        /// 保存当前对象使用的旋转。
        EditorRotationAxis    m_rotation_axis;
        /// 保存当前对象使用的m_scale_aixs 数据。
        EditorScaleAxis       m_scale_aixs;

        /// 保存当前对象使用的m_selected_gobject_id 数据。
        GObjectID m_selected_gobject_id{ k_invalid_gobject_id };
        /// 保存当前对象使用的对象。
        Matrix4x4 m_selected_object_matrix{ Matrix4x4::IDENTITY };

        /// 保存当前对象使用的m_axis_mode 数据。
        EditorAxisMode m_axis_mode{ EditorAxisMode::TranslateMode };
        /// 引用当前流程使用的相机。
        std::shared_ptr<RenderCamera> m_camera;

        /// 保存当前对象使用的m_selected_axis 数据。
        size_t m_selected_axis{ 3 };

        /// 记录true 数据是否成立或启用。
        bool   m_is_show_axis = true;
    };
}