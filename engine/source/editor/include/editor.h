#pragma once

#include "runtime/core/math/vector2.h"

#include <memory>

namespace Piccolo
{
    /// 封装 EditorUI 类型相关的数据和操作。
    class EditorUI;
    /// 封装 PiccoloEngine 类型相关的数据和操作。
    class PiccoloEngine;

    /// 封装 PiccoloEditor 类型相关的数据和操作。
    class PiccoloEditor 
    {
        friend class EditorUI;

    public:
        /// 构造 PiccoloEditor 实例所需的状态。
        PiccoloEditor();
        /// 释放 PiccoloEditor 实例所需的状态。
        virtual ~PiccoloEditor();

        /// 初始化当前对象。
        void initialize(PiccoloEngine* engine_runtime);
        /// 清理当前对象。
        void clear();

        /// 进入主循环，持续更新逻辑和渲染，直到收到退出请求。
        void run();

    protected:
        /// 持有编辑器界面的引用或句柄。
        std::shared_ptr<EditorUI> m_editor_ui;
        /// 持有 PiccoloEngine 运行时实例，不负责其释放。
        PiccoloEngine* m_engine_runtime{ nullptr };
    };
} // namespace Piccolo
