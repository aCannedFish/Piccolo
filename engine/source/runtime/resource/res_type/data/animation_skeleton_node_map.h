#pragma once
#include "runtime/core/meta/reflection/reflection.h"

#include <string>
#include <vector>
namespace Piccolo
{

    REFLECTION_TYPE(AnimSkelMap)
    /// 封装 AnimSkelMap 类型相关的数据和操作。
    CLASS(AnimSkelMap, Fields)
    {
        REFLECTION_BODY(AnimSkelMap);

    public:
        /// 保存当前流程维护的convert 数据集合。
        std::vector<int> convert;
    };

} // namespace Piccolo