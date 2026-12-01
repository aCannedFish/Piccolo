#pragma once

#include <memory>
#include <string>
#include <vector>

namespace Piccolo
{
    /// 封装 EditorFileNode 类型相关的数据和操作。
    class EditorFileNode;
    using EditorFileNodeArray = std::vector<std::shared_ptr<EditorFileNode>>;

    /// 封装 EditorFileNode 类型相关的数据和操作。
    struct EditorFileNode
    {
        /// 保存当前对象使用的文件。
        std::string         m_file_name;
        /// 保存当前对象使用的文件类型。
        std::string         m_file_type;
        /// 保存当前对象使用的文件。
        std::string         m_file_path;
        /// 保存当前对象使用的节点。
        int                 m_node_depth;
        /// 保存当前对象使用的m_child_nodes 数据。
        EditorFileNodeArray m_child_nodes;
        /// 构造 EditorFileNode 实例所需的状态。
        EditorFileNode() = default;
        /// 构造 EditorFileNode 实例所需的状态。
        EditorFileNode(const std::string& name, const std::string& type, const std::string& path, int depth) :
            m_file_name(name), m_file_type(type), m_file_path(path), m_node_depth(depth)
        {}
    };

    /// 封装 EditorFileService 类型相关的数据和操作。
    class EditorFileService
    {
        /// 保存当前对象使用的文件节点数组。
        EditorFileNodeArray m_file_node_array;
        /// 保存当前对象使用的节点。
        EditorFileNode      m_root_node{ "asset", "Folder", "asset", -1 };

    private:
        /// 返回节点。
        EditorFileNode* getParentNodePtr(EditorFileNode* file_node);
        /// 检查文件数组。
        bool            checkFileArray(EditorFileNode* file_node);

    public:
        /// 返回编辑器节点。
        EditorFileNode* getEditorRootNode() { return m_file_node_array.empty() ? nullptr : m_file_node_array[0].get(); }

        /// 构建随机数引擎文件。
        void buildEngineFileTree();
    };
} // namespace Piccolo
