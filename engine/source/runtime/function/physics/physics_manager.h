#pragma once

#include "runtime/core/math/vector3.h"

#include <memory>
#include <vector>

#ifdef ENABLE_PHYSICS_DEBUG_RENDERER
/// 封装 Renderer 类型相关的数据和操作。
class Renderer;
/// 封装 Font 类型相关的数据和操作。
class Font;

namespace JPH
{
    /// 封装 DebugRenderer 类型相关的数据和操作。
    class DebugRenderer;
}
#endif

namespace Piccolo
{
    /// 封装 PhysicsScene 类型相关的数据和操作。
    class PhysicsScene;

    /// 管理物理的生命周期、缓存与访问入口。
    class PhysicsManager
    {
    public:
        /// 初始化当前对象。
        void initialize();
        /// 清理当前对象。
        void clear();

        /// 创建物理场景。
        std::weak_ptr<PhysicsScene> createPhysicsScene(const Vector3& gravity);
        /// 删除物理场景。
        void                        deletePhysicsScene(std::weak_ptr<PhysicsScene> physics_scene);

#ifdef ENABLE_PHYSICS_DEBUG_RENDERER
        /// 把当前物理场景提交给 Jolt 调试渲染器。
        void renderPhysicsWorld(float delta_time);
#endif

    protected:
        /// 持有物理场景的引用或句柄。
        std::vector<std::shared_ptr<PhysicsScene>> m_scenes;

#ifdef ENABLE_PHYSICS_DEBUG_RENDERER
        /// 持有调试渲染器的引用或句柄。
        Renderer* m_renderer {nullptr};
        /// 持有字体的引用或句柄。
        Font*     m_font {nullptr};

        /// 持有调试状态的引用或句柄。
        JPH::DebugRenderer* m_debug_renderer {nullptr};
#endif
    };
} // namespace Piccolo
