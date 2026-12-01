#include "common/precompiled.h"

#include "parser/parser.h"

#include "meta_info.h"

/// 构造 MetaInfo 实例所需的状态。
MetaInfo::MetaInfo(const Cursor& cursor)
{
    for (auto& child : cursor.getChildren())
    {

        if (child.getKind() != CXCursor_AnnotateAttr)
            continue;

        for (auto& prop : extractProperties(child))
            m_properties[prop.first] = prop.second;
    }
}

/// 返回property 数据。
std::string MetaInfo::getProperty(const std::string& key) const
{
    auto search = m_properties.find(key);

    // use an empty string by default
    return search == m_properties.end() ? "" : search->second;
}

/// 返回flag 数据。
bool MetaInfo::getFlag(const std::string& key) const { return m_properties.find(key) != m_properties.end(); }

/// 提取properties 数据。
std::vector<MetaInfo::Property> MetaInfo::extractProperties(const Cursor& cursor) const
{
    std::vector<Property> ret_list;

    auto propertyList = cursor.getDisplayName();

    auto&& properties = Utils::split(propertyList, ",");

    static const std::string white_space_string = " \t\r\n";

    for (auto& property_item : properties)
    {
        auto&& item_details = Utils::split(property_item, ":");
        auto&& temp_string  = Utils::trim(item_details[0], white_space_string);
        if (temp_string.empty())
        {
            continue;
        }
        ret_list.emplace_back(temp_string,
                              item_details.size() > 1 ? Utils::trim(item_details[1], white_space_string) : "");
    }
    return ret_list;
}
