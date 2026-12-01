#pragma once

#include "editor/include/axis.h"

#include "runtime/core/math/vector2.h"

#include "runtime/function/framework/object/object.h"
#include "runtime/function/ui/window_ui.h"

#include "editor/include/editor_file_service.h"

#include <chrono>
#include <map>
#include <vector>

namespace Piccolo
{
    /// 封装 PiccoloEditor 类型相关的数据和操作。
    class PiccoloEditor;
    /// 组织窗口系统的初始化、逐帧更新与清理流程。
    class WindowSystem;
    /// 组织渲染系统的初始化、逐帧更新与清理流程。
    class RenderSystem;

    /// 使用 ImGui 构建停靠式编辑器，并通过反射生成组件属性面板。
    class EditorUI : public WindowUI
    {
    public:
        /// 构造 EditorUI 实例所需的状态。
        EditorUI();

    private:
        /// 双击资产树节点时，根据类型创建对象实例或展开目录。
        void        onFileContentItemClicked(EditorFileNode* node);
        /// 递归把 EditorFileNode 树绘制为文件内容表格。
        void        buildEditorFileAssetsUITree(EditorFileNode* node);
        /// 绘制移动、旋转或缩放模式按钮，并切换 EditorAxisMode。
        void        drawAxisToggleButton(const char* string_id, bool check_state, int axis_mode);
        /// 递归展开类型及其基类，生成完整的反射属性树。
        void        createClassUI(Reflection::ReflectionInstance& instance);
        /// 遍历直接字段，原子类型调用控件工厂，复杂类型继续递归展开。
        void        createLeafNodeUI(Reflection::ReflectionInstance& instance);
        /// 根据当前反射递归栈生成 ImGui 控件的唯一标签前缀。
        std::string getLeafUINodeParentLabel();

        /// 依次绘制菜单、世界对象、文件、场景视口和属性窗口。
        void showEditorUI();
        /// 创建全屏 DockSpace 和编辑器主菜单。
        void showEditorMenu(bool* p_open);
        /// 显示当前关卡对象列表，并把点击结果同步到 SceneManager。
        void showEditorWorldObjectsWindow(bool* p_open);
        /// 显示资产目录树，并定期从磁盘刷新文件节点。
        void showEditorFileContentWindow(bool* p_open);
        /// 显示渲染场景、轴向工具和编辑器/游戏模式切换按钮。
        void showEditorGameWindow(bool* p_open);
        /// 为当前选中对象的全部组件创建反射属性控件。
        void showEditorDetailWindow(bool* p_open);

        /// 配置编辑器使用的 ImGui 间距、圆角和颜色主题。
        void setUIColorStyle();

    public:
        /// 初始化当前对象。
        virtual void initialize(WindowUIInitInfo init_info) override final;
        /// 在 UIPass 开始 ImGui 帧后提交全部编辑器窗口。
        virtual void preRender() override final;

    private:
        /// 按字段类型保存原子属性控件创建函数。
        std::unordered_map<std::string, std::function<void(std::string, void*)>> m_editor_ui_creator;
        /// 记录同名对象下次创建时使用的编号。
        std::unordered_map<std::string, unsigned int>                            m_new_object_index_map;
        /// 管理资产目录对应的 EditorFileNode 树。
        EditorFileService                                                        m_editor_file_service;
        /// 记录上次刷新资产树的时间，限制磁盘扫描频率。
        std::chrono::time_point<std::chrono::steady_clock>                       m_last_file_tree_update;

        /// 记录true 数据是否成立或启用。
        bool m_editor_menu_window_open       = true;
        /// 记录true 数据是否成立或启用。
        bool m_asset_window_open             = true;
        /// 记录true 数据是否成立或启用。
        bool m_game_engine_window_open       = true;
        /// 记录true 数据是否成立或启用。
        bool m_file_content_window_open      = true;
        /// 记录true 数据是否成立或启用。
        bool m_detail_window_open            = true;
        /// 记录true 数据是否成立或启用。
        bool m_scene_lights_window_open      = true;
        /// 记录true 数据是否成立或启用。
        bool m_scene_lights_data_window_open = true;
    };
} // namespace Piccolo
