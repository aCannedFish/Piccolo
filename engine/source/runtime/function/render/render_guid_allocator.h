#pragma once

#include <unordered_map>

namespace Piccolo
{
    static const size_t s_invalid_guid = 0;

    template<typename T>
    /// 封装 GuidAllocator 类型相关的数据和操作。
    class GuidAllocator
    {
    public:
        /// 检查valid_guid 数据。
        static bool isValidGuid(size_t guid) { return guid != s_invalid_guid; }

        /// 执行 allocGuid 对应的处理流程。
        size_t allocGuid(const T& t)
        {
            auto find_it = m_elements_guid_map.find(t);
            if (find_it != m_elements_guid_map.end())
            {
                return find_it->second;
            }

            for (size_t i = 0; i < m_guid_elements_map.size() + 1; i++)
            {
                size_t guid = i + 1;
                if (m_guid_elements_map.find(guid) == m_guid_elements_map.end())
                {
                    m_guid_elements_map.insert(std::make_pair(guid, t));
                    m_elements_guid_map.insert(std::make_pair(t, guid));
                    return guid;
                }
            }

            return s_invalid_guid;
        }

        /// 返回guid_related_element 数据。
        bool getGuidRelatedElement(size_t guid, T& t)
        {
            auto find_it = m_guid_elements_map.find(guid);
            if (find_it != m_guid_elements_map.end())
            {
                t = find_it->second;
                return true;
            }
            return false;
        }

        /// 返回element_guid 数据。
        bool getElementGuid(const T& t, size_t& guid)
        {
            auto find_it = m_elements_guid_map.find(t);
            if (find_it != m_elements_guid_map.end())
            {
                guid = find_it->second;
                return true;
            }
            return false;
        }

        /// 检查是否存在element 数据。
        bool hasElement(const T& t) { return m_elements_guid_map.find(t) != m_elements_guid_map.end(); }

        /// 执行 freeGuid 对应的处理流程。
        void freeGuid(size_t guid)
        {
            auto find_it = m_guid_elements_map.find(guid);
            if (find_it != m_guid_elements_map.end())
            {
                const auto& ele = find_it->second;
                m_elements_guid_map.erase(ele);
                m_guid_elements_map.erase(guid);
            }
        }

        /// 执行 freeElement 对应的处理流程。
        void freeElement(const T& t)
        {
            auto find_it = m_elements_guid_map.find(t);
            if (find_it != m_elements_guid_map.end())
            {
                const auto& guid = find_it->second;
                m_elements_guid_map.erase(t);
                m_guid_elements_map.erase(guid);
            }
        }

        /// 返回allocated_guids 数据。
        std::vector<size_t> getAllocatedGuids() const
        {
            std::vector<size_t> allocated_guids;
            for (const auto& ele : m_guid_elements_map)
            {
                allocated_guids.push_back(ele.first);
            }
            return allocated_guids;
        }

        /// 清理当前对象。
        void clear()
        {
            m_elements_guid_map.clear();
            m_guid_elements_map.clear();
        }

    private:
        /// 保存当前流程维护的映射表集合。
        std::unordered_map<T, size_t> m_elements_guid_map;
        /// 保存当前流程维护的映射表集合。
        std::unordered_map<size_t, T> m_guid_elements_map;
    };

} // namespace Piccolo
