#pragma once
#include "generator/generator.h"
namespace Generator
{
    /// 封装 SerializerGenerator 类型相关的数据和操作。
    class SerializerGenerator : public GeneratorInterface
    {
    public:
        /// 构造 SerializerGenerator 实例所需的状态。
        SerializerGenerator() = delete;
        /// 构造 SerializerGenerator 实例所需的状态。
        SerializerGenerator(std::string source_directory, std::function<std::string(std::string)> get_include_function);

        /// 生成当前对象。
        virtual int generate(std::string path, SchemaMoudle schema) override;

        /// 执行 finish 对应的处理流程。
        virtual void finish() override;

        /// 释放 SerializerGenerator 实例所需的状态。
        virtual ~SerializerGenerator() override;

    protected:
        /// 准备status 数据。
        virtual void prepareStatus(std::string path) override;

        /// 处理文件。
        virtual std::string processFileName(std::string path) override;

    private:
        /// 保存当前对象使用的m_class_defines 数据。
        Mustache::data m_class_defines {Mustache::data::type::list};
        /// 保存当前对象使用的m_include_headfiles 数据。
        Mustache::data m_include_headfiles {Mustache::data::type::list};
    };
} // namespace Generator
