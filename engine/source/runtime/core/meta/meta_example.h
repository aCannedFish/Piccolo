#pragma once

#include "runtime/core/meta/reflection/reflection.h"

namespace Piccolo
{
    REFLECTION_TYPE(BaseTest)
    /// 封装 BaseTest 类型相关的数据和操作。
    CLASS(BaseTest, Fields)
    {
        REFLECTION_BODY(BaseTest);

    public:
        /// 保存整数字段。
        int               m_int;
        /// 持有整数字段向量的引用或句柄。
        std::vector<int*> m_int_vector;
    };

    REFLECTION_TYPE(Test1)
    /// 封装 Test1 类型相关的数据和操作。
    CLASS(Test1 : public BaseTest, WhiteListFields)
    {
        REFLECTION_BODY(Test1);

    public:
        META(Enable)
        /// 保存字符字段。
        char m_char;
    };

    REFLECTION_TYPE(Test2)
    /// 封装 Test2 类型相关的数据和操作。
    CLASS(Test2 : public BaseTest, , Fields)
    {
        REFLECTION_BODY(Test2);

    public:
        /// 保存数组集合。
        std::vector<Reflection::ReflectionPtr<BaseTest>> m_test_base_array;
    };
} // namespace Piccolo
