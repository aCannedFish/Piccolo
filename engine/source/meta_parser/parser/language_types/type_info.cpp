#include "common/precompiled.h"

#include "type_info.h"

/// 构造 TypeInfo 实例所需的状态。
TypeInfo::TypeInfo(const Cursor& cursor, const Namespace& current_namespace) :
    m_meta_data(cursor), m_enabled(m_meta_data.getFlag(NativeProperty::Enable)), m_root_cursor(cursor),
    m_namespace(current_namespace)
{}

const MetaInfo& TypeInfo::getMetaData(void) const { return m_meta_data; }

/// 返回文件。
std::string TypeInfo::getSourceFile(void) const { return m_root_cursor.getSourceFile(); }

/// 返回current_namespace 数据。
Namespace TypeInfo::getCurrentNamespace() const { return m_namespace; }

/// 返回curosr 数据。
Cursor& TypeInfo::getCurosr() { return m_root_cursor; }
