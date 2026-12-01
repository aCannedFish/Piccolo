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
        /// 保存名称。
        std::string              m_name;

        // all level urls for this world
        /// 保存关卡集合。
        std::vector<std::string> m_level_urls;

        // the default level for this world, which should be first loading level
        /// 保存关卡。
        std::string m_default_level_url;
    };
} // namespace Piccolo
