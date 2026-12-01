#pragma once
#include "runtime/core/meta/reflection/reflection.h"

#include "runtime/core/math/vector3.h"

#include "runtime/resource/res_type/common/object.h"

namespace Piccolo
{
    REFLECTION_TYPE(LevelRes)
    /// 保存关卡所需的配置与运行数据。
    CLASS(LevelRes, Fields)
    {
        REFLECTION_BODY(LevelRes);

    public:
        /// 保存重力。
        Vector3     m_gravity {0.f, 0.f, -9.8f};
        /// 保存角色名称。
        std::string m_character_name;

        /// 保存对象列表集合。
        std::vector<ObjectInstanceRes> m_objects;
    };
} // namespace Piccolo