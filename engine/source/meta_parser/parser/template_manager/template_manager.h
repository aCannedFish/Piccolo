#pragma once
#include "common/precompiled.h"
/// 管理的生命周期、缓存与访问入口。
class TemplateManager
{
public:
    /// 返回实例。
    static TemplateManager* getInstance()
    {
        static TemplateManager* m_pInstance;
        if (nullptr == m_pInstance)
            m_pInstance = new TemplateManager();
        return m_pInstance;
    }
    /// 加载templates 数据。
    void loadTemplates(std::string path, std::string template_name);

    /// 执行 renderByTemplate 对应的处理流程。
    std::string renderByTemplate(std::string template_name, Mustache::data& template_data);

private:
    /// 构造 TemplateManager 实例所需的状态。
    TemplateManager() {}
    /// 构造 TemplateManager 实例所需的状态。
    TemplateManager(const TemplateManager&);
    /// 执行该类型定义的运算，并返回运算结果。
    TemplateManager&                             operator=(const TemplateManager&);
    /// 保存当前流程维护的m_template_pool 数据集合。
    std::unordered_map<std::string, std::string> m_template_pool;
};
