#pragma once
#include "runtime/core/meta/json.h"

#include <functional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace Piccolo
{

#if defined(__REFLECTION_PARSER__)
#define META(...) __attribute__((annotate(#__VA_ARGS__)))
#define CLASS(class_name, ...) class __attribute__((annotate(#__VA_ARGS__))) class_name
#define STRUCT(struct_name, ...) struct __attribute__((annotate(#__VA_ARGS__))) struct_name
//#define CLASS(class_name,...) class __attribute__((annotate(#__VA_ARGS__))) class_name:public Reflection::object
#else
#define META(...)
#define CLASS(class_name, ...) class class_name
#define STRUCT(struct_name, ...) struct struct_name
//#define CLASS(class_name,...) class class_name:public Reflection::object
#endif // __REFLECTION_PARSER__

#define REFLECTION_BODY(class_name) \
    friend class Reflection::TypeFieldReflectionOparator::Type##class_name##Operator; \
    friend class Serializer;
    // public: virtual std::string getTypeName() override {return #class_name;}

#define REFLECTION_TYPE(class_name) \
    namespace Reflection \
    { \
        namespace TypeFieldReflectionOparator \
        { \
            class Type##class_name##Operator; \
        } \
    };

#define REGISTER_FIELD_TO_MAP(name, value) TypeMetaRegisterinterface::registerToFieldMap(name, value);
#define REGISTER_Method_TO_MAP(name, value) TypeMetaRegisterinterface::registerToMethodMap(name, value);
#define REGISTER_BASE_CLASS_TO_MAP(name, value) TypeMetaRegisterinterface::registerToClassMap(name, value);
#define REGISTER_ARRAY_TO_MAP(name, value) TypeMetaRegisterinterface::registerToArrayMap(name, value);
#define UNREGISTER_ALL TypeMetaRegisterinterface::unregisterAll();

#define PICCOLO_REFLECTION_NEW(name, ...) Reflection::ReflectionPtr(#name, new name(__VA_ARGS__));
#define PICCOLO_REFLECTION_DELETE(value) \
    if (value) \
    { \
        delete value.operator->(); \
        value.getPtrReference() = nullptr; \
    }
#define PICCOLO_REFLECTION_DEEP_COPY(type, dst_ptr, src_ptr) \
    *static_cast<type*>(dst_ptr) = *static_cast<type*>(src_ptr.getPtr());

#define TypeMetaDef(class_name, ptr) \
    Piccolo::Reflection::ReflectionInstance(Piccolo::Reflection::TypeMeta::newMetaFromName(#class_name), \
                                            (class_name*)ptr)

#define TypeMetaDefPtr(class_name, ptr) \
    new Piccolo::Reflection::ReflectionInstance(Piccolo::Reflection::TypeMeta::newMetaFromName(#class_name), \
                                                (class_name*)ptr)

    template<typename T, typename U, typename = void>
    /// 编译期判断 T 是否能通过 static_cast 安全转换为 U。
    struct is_safely_castable : std::false_type
    {};

    template<typename T, typename U>
    /// 当 static_cast 表达式有效时，将转换能力标记为 true。
    struct is_safely_castable<T, U, std::void_t<decltype(static_cast<U>(std::declval<T>()))>> : std::true_type
    {};

    namespace Reflection
    {
        /// 保存反射类型名称、字段和方法，并提供按名称访问入口。
        class TypeMeta;
        /// 封装反射字段的读取、写入和字段类型查询。
        class FieldAccessor;
        /// 封装反射方法的名称和调用入口。
        class MethodAccessor;
        /// 封装反射数组的元素访问、修改和长度查询。
        class ArrayAccessor;
        /// 关联一份类型元数据和对应的对象实例指针。
        class ReflectionInstance;
    } // namespace Reflection
    typedef std::function<void(void*, void*)>      SetFuncion;
    typedef std::function<void*(void*)>            GetFuncion;
    typedef std::function<const char*()>           GetNameFuncion;
    typedef std::function<void(int, void*, void*)> SetArrayFunc;
    typedef std::function<void*(int, void*)>       GetArrayFunc;
    typedef std::function<int(void*)>              GetSizeFunc;
    typedef std::function<bool()>                  GetBoolFunc;
    typedef std::function<void(void*)>             InvokeFunction;

    typedef std::function<void*(const Json&)>                           ConstructorWithJson;
    typedef std::function<Json(void*)>                                  WriteJsonByName;
    typedef std::function<int(Reflection::ReflectionInstance*&, void*)> GetBaseClassReflectionInstanceListFunc;

    typedef std::tuple<SetFuncion, GetFuncion, GetNameFuncion, GetNameFuncion, GetNameFuncion, GetBoolFunc>
                                                       FieldFunctionTuple;
    typedef std::tuple<GetNameFuncion, InvokeFunction> MethodFunctionTuple;
    typedef std::tuple<GetBaseClassReflectionInstanceListFunc, ConstructorWithJson, WriteJsonByName> ClassFunctionTuple;
    typedef std::tuple<SetArrayFunc, GetArrayFunc, GetSizeFunc, GetNameFuncion, GetNameFuncion>      ArrayFunctionTuple;

    namespace Reflection
    {
        /// 维护生成代码注册的类型、字段、方法和数组访问函数表。
        class TypeMetaRegisterinterface
        {
        public:
            /// 注册一种反射类型的构造、基类枚举和 JSON 写入函数。
            static void registerToClassMap(const char* name, ClassFunctionTuple* value);
            /// 注册字段访问函数，并以“类型::字段”名称建立索引。
            static void registerToFieldMap(const char* name, FieldFunctionTuple* value);

            /// 注册方法名称和无参数调用函数。
            static void registerToMethodMap(const char* name, MethodFunctionTuple* value);
            /// 注册数组元素的读写、长度和类型查询函数。
            static void registerToArrayMap(const char* name, ArrayFunctionTuple* value);

            /// 清空全部反射注册表，在引擎关闭时释放全局状态。
            static void unregisterAll();
        };
        /// 保存反射类型名称、字段和方法，并提供按名称访问入口。
        class TypeMeta
        {
            friend class FieldAccessor;
            friend class ArrayAccessor;
            friend class TypeMetaRegisterinterface;

        public:
            /// 构造 TypeMeta 实例所需的状态。
            TypeMeta();

            // static void Register();

            /// 根据类型名称查找注册信息，并返回对应的类型元数据。
            static TypeMeta newMetaFromName(std::string type_name);

            /// 根据数组类型名称创建访问器；返回值表示该数组类型是否已注册。
            static bool               newArrayAccessorFromName(std::string array_type_name, ArrayAccessor& accessor);
            /// 根据运行时类型名称构造实例，并用 JSON 填充字段。
            static ReflectionInstance newFromNameAndJson(std::string type_name, const Json& json_context);
            /// 按运行时类型名称调用生成的序列化函数，把实例写成 JSON。
            static Json               writeByName(std::string type_name, void* instance);

            /// 返回当前元数据对应的运行时类型名称。
            std::string getTypeName();

            /// 分配并返回字段访问器数组，返回值为字段数量。
            int getFieldsList(FieldAccessor*& out_list);
            /// 分配并返回方法访问器数组，返回值为方法数量。
            int getMethodsList(MethodAccessor*& out_list);

            /// 枚举实例的直接基类，并返回带类型信息的基类实例数组。
            int getBaseClassReflectionInstanceList(ReflectionInstance*& out_list, void* instance);

            /// 按字段名称查找访问器；查找失败时返回无效访问器。
            FieldAccessor getFieldByName(const char* name);
            /// 按方法名称查找访问器；查找失败时返回无效访问器。
            MethodAccessor getMethodByName(const char* name);

            /// 检查类型名称是否在反射注册表中存在。
            bool isValid() { return m_is_valid; }

            /// 执行该类型定义的运算，并返回运算结果。
            TypeMeta& operator=(const TypeMeta& dest);

        private:
            /// 构造 TypeMeta 实例所需的状态。
            TypeMeta(std::string type_name);

        private:
            /// 保存该类型直接声明的字段访问器。
            std::vector<FieldAccessor, std::allocator<FieldAccessor>>   m_fields;
            /// 保存该类型直接声明的方法访问器。
            std::vector<MethodAccessor, std::allocator<MethodAccessor>> m_methods;
            /// 保存注册表使用的完整类型名称。
            std::string                                                 m_type_name;

            /// 标记类型查询是否成功。
            bool m_is_valid;
        };

        /// 封装反射字段的读取、写入和字段类型查询。
        class FieldAccessor
        {
            friend class TypeMeta;

        public:
            /// 构造 FieldAccessor 实例所需的状态。
            FieldAccessor();

            /// 返回指定实例中该字段的地址。
            void* get(void* instance);
            /// 把 value 指向的值写入指定实例的字段。
            void  set(void* instance, void* value);

            /// 返回声明该字段的类型元数据。
            TypeMeta getOwnerTypeMeta();

            /**
             * param: TypeMeta out_type
             *        a reference of TypeMeta
             *
             * return: bool value
             *        true: it's a reflection type
             *        false: it's not a reflection type
             */
            /// 查询字段自身的类型元数据；原子类型没有反射信息时返回 false。
            bool        getTypeMeta(TypeMeta& field_type);
            /// 返回字段在源码中声明的名称。
            const char* getFieldName() const;
            /// 返回字段的完整 C++ 类型名称。
            const char* getFieldTypeName();
            /// 检查字段类型是否注册为可反射数组。
            bool        isArrayType();

            /// 执行该类型定义的运算，并返回运算结果。
            FieldAccessor& operator=(const FieldAccessor& dest);

        private:
            /// 构造 FieldAccessor 实例所需的状态。
            FieldAccessor(FieldFunctionTuple* functions);

        private:
            /// 指向生成代码提供的字段读写函数表。
            FieldFunctionTuple* m_functions;
            /// 缓存字段名称，避免重复解析函数表。
            const char*         m_field_name;
            /// 缓存字段类型名称。
            const char*         m_field_type_name;
        };
        /// 封装反射方法的名称和调用入口。
        class MethodAccessor
        {
            friend class TypeMeta;

        public:
            /// 构造 MethodAccessor 实例所需的状态。
            MethodAccessor();

            /// 在指定实例上调用该无参数反射方法。
            void invoke(void* instance);

            /// 返回方法在源码中声明的名称。
            const char* getMethodName() const;

            /// 执行该类型定义的运算，并返回运算结果。
            MethodAccessor& operator=(const MethodAccessor& dest);

        private:
            /// 构造 MethodAccessor 实例所需的状态。
            MethodAccessor(MethodFunctionTuple* functions);

        private:
            /// 指向生成代码提供的方法名称和调用函数。
            MethodFunctionTuple* m_functions;
            /// 缓存方法名称。
            const char*          m_method_name;
        };
        /**
         *  Function reflection is not implemented, so use this as an std::vector accessor
         */
        /// 封装反射数组的元素访问、修改和长度查询。
        class ArrayAccessor
        {
            friend class TypeMeta;

        public:
            /// 构造 ArrayAccessor 实例所需的状态。
            ArrayAccessor();
            /// 返回完整数组类型名称。
            const char* getArrayTypeName();
            /// 返回数组元素的 C++ 类型名称。
            const char* getElementTypeName();
            /// 把 element_value 写入指定数组实例的 index 位置。
            void        set(int index, void* instance, void* element_value);

            /// 返回指定数组实例中 index 位置的元素地址。
            void* get(int index, void* instance);
            /// 返回指定数组实例当前包含的元素数量。
            int   getSize(void* instance);

            /// 执行该类型定义的运算，并返回运算结果。
            ArrayAccessor& operator=(ArrayAccessor& dest);

        private:
            /// 构造 ArrayAccessor 实例所需的状态。
            ArrayAccessor(ArrayFunctionTuple* array_func);

        private:
            /// 引用当前流程使用的m_func 数据。
            ArrayFunctionTuple* m_func;
            /// 引用当前流程使用的数组类型。
            const char*         m_array_type_name;
            /// 引用当前流程使用的类型。
            const char*         m_element_type_name;
        };

        /// 关联一份类型元数据和对应的对象实例指针。
        class ReflectionInstance
        {
        public:
            /// 构造 ReflectionInstance 实例所需的状态。
            ReflectionInstance(TypeMeta meta, void* instance) : m_meta(meta), m_instance(instance) {}
            /// 构造 ReflectionInstance 实例所需的状态。
            ReflectionInstance() : m_meta(), m_instance(nullptr) {}

            /// 执行该类型定义的运算，并返回运算结果。
            ReflectionInstance& operator=(ReflectionInstance& dest);

            /// 执行该类型定义的运算，并返回运算结果。
            ReflectionInstance& operator=(ReflectionInstance&& dest);

        public:
            /// 保存当前对象使用的元数据。
            TypeMeta m_meta;
            /// 引用当前流程使用的实例。
            void*    m_instance;
        };

        template<typename T>
        /// 保存带运行时类型名称的反射对象指针。
        class ReflectionPtr
        {
            template<typename U>
            friend class ReflectionPtr;

        public:
            /// 构造 ReflectionPtr 实例所需的状态。
            ReflectionPtr(std::string type_name, T* instance) : m_type_name(type_name), m_instance(instance) {}
            /// 构造 ReflectionPtr 实例所需的状态。
            ReflectionPtr() : m_type_name(), m_instance(nullptr) {}

            /// 构造 ReflectionPtr 实例所需的状态。
            ReflectionPtr(const ReflectionPtr& dest) : m_type_name(dest.m_type_name), m_instance(dest.m_instance) {}

            template<typename U /*, typename = typename std::enable_if<std::is_safely_castable<T*, U*>::value>::type */>
            /// 执行该类型定义的运算，并返回运算结果。
            ReflectionPtr<T>& operator=(const ReflectionPtr<U>& dest)
            {
                if (this == static_cast<void*>(&dest))
                {
                    return *this;
                }
                m_type_name = dest.m_type_name;
                m_instance  = static_cast<T*>(dest.m_instance);
                return *this;
            }

            template<typename U /*, typename = typename std::enable_if<std::is_safely_castable<T*, U*>::value>::type*/>
            /// 执行该类型定义的运算，并返回运算结果。
            ReflectionPtr<T>& operator=(ReflectionPtr<U>&& dest)
            {
                if (this == static_cast<void*>(&dest))
                {
                    return *this;
                }
                m_type_name = dest.m_type_name;
                m_instance  = static_cast<T*>(dest.m_instance);
                return *this;
            }

            /// 执行该类型定义的运算，并返回运算结果。
            ReflectionPtr<T>& operator=(const ReflectionPtr<T>& dest)
            {
                if (this == &dest)
                {
                    return *this;
                }
                m_type_name = dest.m_type_name;
                m_instance  = dest.m_instance;
                return *this;
            }

            /// 执行该类型定义的运算，并返回运算结果。
            ReflectionPtr<T>& operator=(ReflectionPtr<T>&& dest)
            {
                if (this == &dest)
                {
                    return *this;
                }
                m_type_name = dest.m_type_name;
                m_instance  = dest.m_instance;
                return *this;
            }

            /// 返回类型。
            std::string getTypeName() const { return m_type_name; }

            /// 设置类型。
            void setTypeName(std::string name) { m_type_name = name; }

            /// 执行该类型定义的运算，并返回运算结果。
            bool operator==(const T* ptr) const { return (m_instance == ptr); }

            /// 执行该类型定义的运算，并返回运算结果。
            bool operator!=(const T* ptr) const { return (m_instance != ptr); }

            /// 执行该类型定义的运算，并返回运算结果。
            bool operator==(const ReflectionPtr<T>& rhs_ptr) const { return (m_instance == rhs_ptr.m_instance); }

            /// 执行该类型定义的运算，并返回运算结果。
            bool operator!=(const ReflectionPtr<T>& rhs_ptr) const { return (m_instance != rhs_ptr.m_instance); }

            template<
                typename T1 /*, typename = typename std::enable_if<std::is_safely_castable<T*, T1*>::value>::type*/>
            /// 执行该类型定义的运算，并返回运算结果。
            explicit operator T1*()
            {
                return static_cast<T1*>(m_instance);
            }

            template<
                typename T1 /*, typename = typename std::enable_if<std::is_safely_castable<T*, T1*>::value>::type*/>
            /// 执行该类型定义的运算，并返回运算结果。
            operator ReflectionPtr<T1>()
            {
                return ReflectionPtr<T1>(m_type_name, (T1*)(m_instance));
            }

            template<
                typename T1 /*, typename = typename std::enable_if<std::is_safely_castable<T*, T1*>::value>::type*/>
            explicit operator const T1*() const
            {
                return static_cast<T1*>(m_instance);
            }

            template<
                typename T1 /*, typename = typename std::enable_if<std::is_safely_castable<T*, T1*>::value>::type*/>
            operator const ReflectionPtr<T1>() const
            {
                return ReflectionPtr<T1>(m_type_name, (T1*)(m_instance));
            }

            /// 执行该类型定义的运算，并返回运算结果。
            T* operator->() { return m_instance; }

            /// 执行该类型定义的运算，并返回运算结果。
            T* operator->() const { return m_instance; }

            /// 执行该类型定义的运算，并返回运算结果。
            T& operator*() { return *(m_instance); }

            /// 返回内部对象指针，调用方不取得所有权。
            T* getPtr() { return m_instance; }

            /// 返回内部对象指针，调用方不取得所有权。
            T* getPtr() const { return m_instance; }

            /// 执行该类型定义的运算，并返回运算结果。
            const T& operator*() const { return *(static_cast<const T*>(m_instance)); }

            /// 返回内部指针的引用，供反序列化流程替换对象地址。
            T*& getPtrReference() { return m_instance; }

            /// 执行该类型定义的运算，并返回运算结果。
            operator bool() const { return (m_instance != nullptr); }

        private:
            /// 保存当前对象使用的类型。
            std::string m_type_name {""};
            typedef T   m_type;
            /// 引用当前流程使用的实例。
            T*          m_instance {nullptr};
        };

    } // namespace Reflection

} // namespace Piccolo
