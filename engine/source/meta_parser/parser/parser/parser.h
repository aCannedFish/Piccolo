#pragma once

#include "common/precompiled.h"

#include "common/namespace.h"
#include "common/schema_module.h"

#include "cursor/cursor.h"

#include "generator/generator.h"
#include "template_manager/template_manager.h"

/// 封装 Class 类型相关的数据和操作。
class Class;

/// 使用 libclang 解析带反射标记的头文件，并驱动反射与序列化代码生成器。
class MetaParser
{
public:
    /// 初始化 clang 解析所需的全局状态。
    static void prepare(void);

    /// 构造 MetaParser 实例所需的状态。
    MetaParser(const std::string project_input_file,
               const std::string include_file_path,
               const std::string include_path,
               const std::string include_sys,
               const std::string module_name,
               bool              is_show_errors);
    /// 释放 MetaParser 实例所需的状态。
    ~MetaParser(void);
    /// 结束全部生成器并释放翻译单元和索引。
    void finish(void);
    /// 解析输入头文件、构建 SchemaModule，并调用生成器输出代码。
    int  parse(void);
    /// 根据当前模块信息生成总 include 文件和模块级输出。
    void generateFiles(void);

private:
    /// 记录构建系统生成的待解析头文件列表路径。
    std::string m_project_input_file;

    /// 保存本次解析需要处理的项目头文件路径。
    std::vector<std::string> m_work_paths;
    /// 生成代码使用的模块名称。
    std::string              m_module_name;
    /// libclang 解析标准库时使用的系统 include 路径。
    std::string              m_sys_include;
    /// 生成的统一头文件名。
    std::string              m_source_include_file_name;

    /// libclang 全局索引句柄。
    CXIndex           m_index;
    /// 当前项目头文件对应的 libclang 翻译单元。
    CXTranslationUnit m_translation_unit;

    /// 从完整类型名称映射到生成代码使用的类型标识。
    std::unordered_map<std::string, std::string>  m_type_table;
    /// 按源文件路径保存解析得到的类结构模块。
    std::unordered_map<std::string, SchemaMoudle> m_schema_modules;

    std::vector<const char*>                    arguments = {{"-x",
                                           "c++",
                                           "-std=c++17",
                                           "-D__REFLECTION_PARSER__",
                                           "-DNDEBUG",
                                           "-D__clang__",
                                           "-w",
                                           "-MG",
                                           "-M",
                                           "-ferror-limit=0",
                                           "-o clangLog.txt"}};
    /// 保存反射和序列化生成器；MetaParser 负责其生命周期。
    std::vector<Generator::GeneratorInterface*> m_generators;

    /// 记录m_is_show_errors 数据是否成立或启用。
    bool m_is_show_errors;

private:
    /// 解析项目头文件列表并创建 libclang 翻译单元。
    bool        parseProject(void);
    /// 遍历 Cursor，收集需要生成代码的类、字段和方法信息。
    void        buildClassAST(const Cursor& cursor, Namespace& current_namespace);
    /// 把类型名称转换为其声明头文件的 include 路径。
    std::string getIncludeFile(std::string name);
};
