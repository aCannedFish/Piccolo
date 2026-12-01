#pragma once
#include "generator/generator.h"
namespace Generator
{
    /// 封装 ReflectionGenerator 类型相关的数据和操作。
    class ReflectionGenerator : public GeneratorInterface
    {
    public:
        /// 构造 ReflectionGenerator 实例所需的状态。
        ReflectionGenerator() = delete;
        /// 构造 ReflectionGenerator 实例所需的状态。
        ReflectionGenerator(std::string source_directory, std::function<std::string(std::string)> get_include_function);
        /// 生成当前对象。
        virtual int  generate(std::string path, SchemaMoudle schema) override;
        /// 执行 finish 对应的处理流程。
        virtual void finish() override;
        /// 释放 ReflectionGenerator 实例所需的状态。
        virtual ~ReflectionGenerator() override;

    protected:
        /// 准备status 数据。
        virtual void        prepareStatus(std::string path) override;
        /// 处理文件。
        virtual std::string processFileName(std::string path) override;

    private:
        /// 保存当前流程维护的文件列表集合。
        std::vector<std::string> m_head_file_list;
        /// 保存当前流程维护的列表集合。
        std::vector<std::string> m_sourcefile_list;
    };
} // namespace Generator
