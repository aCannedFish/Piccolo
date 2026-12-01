#pragma once
#include "precompiled.h"

/// 封装 Class 类型相关的数据和操作。
class Class;
/// 封装 Global 类型相关的数据和操作。
class Global;
/// 封装 Function 类型相关的数据和操作。
class Function;
/// 封装 Enum 类型相关的数据和操作。
class Enum;

/// 封装 SchemaMoudle 类型相关的数据和操作。
struct SchemaMoudle
{
    /// 保存当前对象使用的name 数据。
    std::string name;

    /// 引用当前流程使用的classes 数据。
    std::vector<std::shared_ptr<Class>> classes;
};