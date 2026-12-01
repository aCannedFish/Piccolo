
#include "template_manager.h"

/// 加载templates 数据。
void TemplateManager::loadTemplates(std::string path, std::string template_name)
{
    m_template_pool.insert_or_assign(template_name,
                                     Utils::loadFile(path + "/../template/" + template_name + ".mustache"));
}

/// 执行 renderByTemplate 对应的处理流程。
std::string TemplateManager::renderByTemplate(std::string template_name, Mustache::data& template_data)
{
    if (m_template_pool.end() == m_template_pool.find(template_name))
    {
        return "";
    }
    Mustache::mustache tmpl(m_template_pool[template_name]);
    return tmpl.render(template_data);
}
