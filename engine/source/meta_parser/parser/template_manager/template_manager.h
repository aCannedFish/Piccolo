#pragma once
#include "common/precompiled.h"
/// 缓存 Mustache 模板文本，并按模板名提供渲染入口。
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

    /// 使用指定 Mustache 模板和数据生成源码文本。
    std::string renderByTemplate(std::string template_name, Mustache::data& template_data);

private:
    /// 构造 TemplateManager 实例所需的状态。
    TemplateManager() {}
    /// 构造 TemplateManager 实例所需的状态。
    TemplateManager(const TemplateManager&);
    /// 执行该类型定义的运算，并返回运算结果。
    TemplateManager&                             operator=(const TemplateManager&);
    /// 保存资源池集合。
    std::unordered_map<std::string, std::string> m_template_pool;
};
