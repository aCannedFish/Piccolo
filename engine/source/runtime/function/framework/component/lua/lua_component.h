#pragma once
#include "sol/sol.hpp"
#include "runtime/function/framework/component/component.h"

namespace Piccolo
{
    REFLECTION_TYPE(LuaComponent)
    /// 封装 LuaComponent 类型相关的数据和操作。
    CLASS(LuaComponent : public Component, WhiteListFields)
    {
        REFLECTION_BODY(LuaComponent)

    public:
        /// 构造 LuaComponent 实例所需的状态。
        LuaComponent() = default;

        /// 资源反序列化后连接父对象，并创建组件运行时依赖。
        void postLoadResource(std::weak_ptr<GObject> parent_object) override;

        /// 更新当前对象。
        void tick(float delta_time) override;

        template<typename T>
        /// 设置当前对象。
        static void set(std::weak_ptr<GObject> game_object, const char* name, T value);

        template<typename T>
        /// 返回当前对象。
        static T get(std::weak_ptr<GObject> game_object, const char* name);

        /// 调用当前对象。
        static void invoke(std::weak_ptr<GObject> game_object, const char* name);
    protected:
        /// 保存状态。
        sol::state m_lua_state;
        META(Enable)
        /// 保存Lua。
        std::string m_lua_script;
    };
} // namespace Piccolo
