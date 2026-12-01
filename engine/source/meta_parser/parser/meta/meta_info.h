#pragma once

#include "cursor/cursor.h"

/// 保存元数据所需的配置与运行数据。
class MetaInfo
{
public:
    /// 构造 MetaInfo 实例所需的状态。
    MetaInfo(const Cursor& cursor);

    /// 返回property 数据。
    std::string getProperty(const std::string& key) const;

    /// 返回flag 数据。
    bool getFlag(const std::string& key) const;

private:
    typedef std::pair<std::string, std::string> Property;

    /// 保存当前流程维护的m_properties 数据集合。
    std::unordered_map<std::string, std::string> m_properties;

private:
    /// 提取properties 数据。
    std::vector<Property> extractProperties(const Cursor& cursor) const;
};