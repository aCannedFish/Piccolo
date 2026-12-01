#pragma once
#include "runtime/core/meta/reflection/reflection.h"
#include <string>
#include <vector>
namespace Piccolo
{
    REFLECTION_TYPE(WorldRes)
    /// 保存世界所需的配置与运行数据。
    CLASS(WorldRes, Fields)
    {
        REFLECTION_BODY(WorldRes);

    public:
        // world name
        /// 保存当前对象使用的m_name 数据。
        std::string              m_name;

        // all level urls for this world
        /// 保存当前流程维护的关卡集合。
        std::vector<std::string> m_level_urls;

        // the default level for this world, which should be first loading level
        /// 保存当前对象使用的关卡。
        std::string m_default_level_url;
    };
} // namespace Piccolo
