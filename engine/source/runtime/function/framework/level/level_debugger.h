#pragma once
#include "runtime/function/framework/level/level.h"
#include "runtime/function/framework/object/object.h"

namespace Piccolo
{
    /// 封装 LevelDebugger 类型相关的数据和操作。
    class LevelDebugger
    {
    public:
        /// 更新当前对象。
        void tick(std::shared_ptr<Level> level) const;

        // show all bones in a level
        /// 显示all_bones 数据。
        void showAllBones(std::shared_ptr<Level> level) const;
        // show all bones of a object
        /// 显示bones 数据。
        void showBones(std::shared_ptr<Level> level, GObjectID go_id) const;
        // show all bones' name in a level
        /// 显示all_bones_name 数据。
        void showAllBonesName(std::shared_ptr<Level> level) const;
        // show all bones' name of a object
        /// 显示bones_name 数据。
        void showBonesName(std::shared_ptr<Level> level, GObjectID go_id) const;
        // show all bindingBox in a level
        /// 显示包围盒。
        void showAllBoundingBox(std::shared_ptr<Level> level) const;
        // show boundingBox of a object
        /// 显示包围盒。
        void showBoundingBox(std::shared_ptr<Level> level, GObjectID go_id) const;
        // show camera info
        /// 显示相机。
        void showCameraInfo(std::shared_ptr<Level> level) const;

    private:
        /// 绘制bones 数据。
        void drawBones(std::shared_ptr<GObject> object) const;
        /// 绘制bones_name 数据。
        void drawBonesName(std::shared_ptr<GObject> object) const;
        /// 绘制bounding_box 数据。
        void drawBoundingBox(std::shared_ptr<GObject> object) const;
        /// 绘制相机。
        void drawCameraInfo(std::shared_ptr<GObject> object) const;
    };
} // namespace Piccolo