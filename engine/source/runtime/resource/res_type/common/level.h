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
        /// 保存当前对象使用的m_gravity 数据。
        Vector3     m_gravity {0.f, 0.f, -9.8f};
        /// 保存当前对象使用的m_character_name 数据。
        std::string m_character_name;

        /// 保存当前流程维护的m_objects 数据集合。
        std::vector<ObjectInstanceRes> m_objects;
    };
} // namespace Piccolo