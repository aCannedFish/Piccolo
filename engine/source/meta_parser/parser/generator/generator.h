#pragma once
#include "common/schema_module.h"

#include <functional>
#include <string>
namespace Generator
{
    /// 定义 Mustache 代码生成器的公共路径处理和类数据整理流程。
    class GeneratorInterface
    {
    public:
        /// 构造 GeneratorInterface 实例所需的状态。
        GeneratorInterface(std::string                             out_path,
                           std::string                             root_path,
                           std::function<std::string(std::string)> get_include_func) :
            m_out_path(out_path),
            m_root_path(root_path), m_get_include_func(get_include_func)
        {}
        virtual int  generate(std::string path, SchemaMoudle schema) = 0;
        /// 完成模块级输出；派生生成器可在此写入汇总文件。
        virtual void finish() {};

        /// 释放 GeneratorInterface 实例所需的状态。
        virtual ~GeneratorInterface() {};

    protected:
        /// 根据输入文件更新当前输出路径、模块名称和模板上下文。
        virtual void prepareStatus(std::string path);
        /// 把类名称、基类、字段和方法组织为 Mustache 渲染数据。
        virtual void genClassRenderData(std::shared_ptr<Class> class_temp, Mustache::data& class_def);
        /// 把可编译字段的名称、类型和元数据写入模板数组。
        virtual void genClassFieldRenderData(std::shared_ptr<Class> class_temp, Mustache::data& feild_defs);
        /// 把可编译方法的名称和调用信息写入模板数组。
        virtual void genClassMethodRenderData(std::shared_ptr<Class> class_temp, Mustache::data& method_defs);

        /// 把源头文件路径转换为派生生成器对应的输出文件名。
        virtual std::string processFileName(std::string path) = 0;

        /// 生成代码的根输出目录。
        std::string                             m_out_path {"gen_src"};
        /// 源码根目录，用于计算稳定的相对 include 路径。
        std::string                             m_root_path;
        /// 根据类型名查询声明文件 include 路径的回调。
        std::function<std::string(std::string)> m_get_include_func;
    };
} // namespace Generator
