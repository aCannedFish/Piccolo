#pragma once
#include "runtime/core/meta/json.h"
#include "runtime/core/meta/reflection/reflection.h"

#include <cassert>

namespace Piccolo
{
    template<typename...>
    inline constexpr bool always_false = false;

    // Converts reflected resources to JSON. Optional pointers use JSON null when empty.
    /// 在 JSON 与 C++ 对象之间执行序列化和反序列化。
    class Serializer
    {
    public:
        template<typename T>
        /// 把普通指针写为带类型标记的 JSON；空指针写为 JSON null。
        static Json writePointer(T* instance)
        {
            if (instance == nullptr)
            {
                return Json();
            }
            return Json::object {{"$typeName", Json {"*"}}, {"$context", Serializer::write(*instance)}};
        }

        template<typename T>
        /// 根据 JSON 类型标记分配普通对象或反射对象，并返回指针引用。
        static T*& readPointer(const Json& json_context, T*& instance)
        {
            assert(instance == nullptr);
            if (json_context.is_null())
            {
                return instance;
            }
            std::string type_name = json_context["$typeName"].string_value();
            assert(!type_name.empty());
            if ('*' == type_name[0])
            {
                instance = new T;
                read(json_context["$context"], *instance);
            }
            else
            {
                instance = static_cast<T*>(
                    Reflection::TypeMeta::newFromNameAndJson(type_name, json_context["$context"]).m_instance);
            }
            return instance;
        }

        template<typename T>
        /// 使用 ReflectionPtr 保存的运行时类型名称序列化派生对象。
        static Json write(const Reflection::ReflectionPtr<T>& instance)
        {
            T*          instance_ptr = static_cast<T*>(instance.operator->());
            if (instance_ptr == nullptr)
            {
                return Json();
            }
            std::string type_name    = instance.getTypeName();
            return Json::object {{"$typeName", Json(type_name)},
                                  {"$context", Reflection::TypeMeta::writeByName(type_name, instance_ptr)}};
        }

        template<typename T>
        /// 读取运行时类型名称，并把构造出的派生对象写入 ReflectionPtr。
        static T*& read(const Json& json_context, Reflection::ReflectionPtr<T>& instance)
        {
            std::string type_name = json_context["$typeName"].string_value();
            instance.setTypeName(type_name);
            return readPointer(json_context, instance.getPtrReference());
        }

        template<typename T>
        /// 为普通类型选择特化的写入函数；未提供特化时在编译期报错。
        static Json write(const T& instance)
        {

            if constexpr (std::is_pointer<T>::value)
            {
                return writePointer((T)instance);
            }
            else
            {
                static_assert(always_false<T>, "Serializer::write<T> has not been implemented yet!");
                return Json();
            }
        }

        template<typename T>
        /// 为普通类型选择特化的读取函数；未提供特化时在编译期报错。
        static T& read(const Json& json_context, T& instance)
        {
            if constexpr (std::is_pointer<T>::value)
            {
                return readPointer(json_context, instance);
            }
            else
            {
                static_assert(always_false<T>, "Serializer::read<T> has not been implemented yet!");
                return instance;
            }
        }
    };

    // implementation of base types
    template<>
    /// 写入当前对象。
    Json Serializer::write(const char& instance);
    template<>
    /// 读取当前对象。
    char& Serializer::read(const Json& json_context, char& instance);

    template<>
    /// 写入当前对象。
    Json Serializer::write(const int& instance);
    template<>
    /// 读取当前对象。
    int& Serializer::read(const Json& json_context, int& instance);

    template<>
    /// 写入当前对象。
    Json Serializer::write(const unsigned int& instance);
    template<>
    /// 读取当前对象。
    unsigned int& Serializer::read(const Json& json_context, unsigned int& instance);

    template<>
    /// 写入当前对象。
    Json Serializer::write(const float& instance);
    template<>
    /// 读取当前对象。
    float& Serializer::read(const Json& json_context, float& instance);

    template<>
    /// 写入当前对象。
    Json Serializer::write(const double& instance);
    template<>
    /// 读取当前对象。
    double& Serializer::read(const Json& json_context, double& instance);

    template<>
    /// 写入当前对象。
    Json Serializer::write(const bool& instance);
    template<>
    /// 读取当前对象。
    bool& Serializer::read(const Json& json_context, bool& instance);

    template<>
    /// 写入当前对象。
    Json Serializer::write(const std::string& instance);
    template<>
    /// 读取当前对象。
    std::string& Serializer::read(const Json& json_context, std::string& instance);

    // template<>
    // Json Serializer::write(const Reflection::object& instance);
    // template<>
    // Reflection::object& Serializer::read(const Json& json_context, Reflection::object& instance);

    ////////////////////////////////////
    ////sample of generation coder
    ////////////////////////////////////
    // class test_class
    //{
    // public:
    //     int a;
    //     unsigned int b;
    //     std::vector<int> c;
    // };
    // class ss;
    // class jkj;
    // template<>
    // Json Serializer::write(const ss& instance);
    // template<>
    // Json Serializer::write(const jkj& instance);

    /*REFLECTION_TYPE(jkj)
    CLASS(jkj,Fields)
    {
        REFLECTION_BODY(jkj);
        int jl;
    };

    REFLECTION_TYPE(ss)
    CLASS(ss:public jkj,WhiteListFields)
    {
        REFLECTION_BODY(ss);
        int jl;
    };*/

    ////////////////////////////////////
    ////template of generation coder
    ////////////////////////////////////
    // template<>
    // Json Serializer::write(const test_class& instance);
    // template<>
    // test_class& Serializer::read(const Json& json_context, test_class& instance);

    //
    ////////////////////////////////////
} // namespace Piccolo
