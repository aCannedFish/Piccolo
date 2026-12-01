#pragma once
namespace Piccolo
{
    namespace Reflection
    {
        /// 封装 TypeMetaRegister 类型相关的数据和操作。
        class TypeMetaRegister
        {
        public:
            /// 调用生成代码，把全部反射类型注册到运行时表中。
            static void metaRegister();
            /// 清空运行时反射注册表。
            static void metaUnregister();
        };
    } // namespace Reflection
} // namespace Piccolo