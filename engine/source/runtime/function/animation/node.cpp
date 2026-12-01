#include "runtime/function/animation/node.h"

#include "runtime/core/math/math.h"

namespace Piccolo
{
    //-----------------------------------------------------------------------
    /// 构造 Node 实例所需的状态。
    Node::Node(const std::string name) { m_name = name; }
    /// 释放 Node 实例所需的状态。
    Node::~Node()
    {
        // clear();
    }
    //-----------------------------------------------------------------------
    /// 清理当前对象。
    void Node::clear() {}
    //-----------------------------------------------------------------------
    /// 返回parent 数据。
    Node* Node::getParent(void) const { return m_parent; }

    //-----------------------------------------------------------------------
    /// 设置parent 数据。
    void Node::setParent(Node* parent)
    {
        m_parent = parent;
        setDirty();
    }
    //-----------------------------------------------------------------------
    /// 更新当前对象。
    void Node::update()
    {
        // Update transforms from parent
        updateDerivedTransform();
        m_is_dirty = false;
    }
    //-----------------------------------------------------------------------
    /// 更新变换。
    void Node::updateDerivedTransform(void)
    {
        if (m_parent)
        {
            // Update orientation
            const Quaternion& parentOrientation = m_parent->_getDerivedOrientation();
            {
                // Combine orientation with that of parent
                m_derived_orientation = parentOrientation * m_orientation;
                m_derived_orientation.normalise();
            }

            // Update scale
            const Vector3& parentScale = m_parent->_getDerivedScale();
            {
                // Scale own position by parent scale, NB just combine
                // as equivalent axes, no shearing
                m_derived_scale = parentScale * m_scale;
            }

            // Change position vector based on parent's orientation & scale
            m_derived_position = parentOrientation * (parentScale * m_position);

            // Add altered position vector to parents
            m_derived_position = m_derived_position + m_parent->_getDerivedPosition();
        }
        else
        {
            // Root node, no parent
            m_derived_orientation = m_orientation;
            m_derived_position    = m_position;
            m_derived_scale       = m_scale;
        }
    }

    //-----------------------------------------------------------------------
    /// 返回orientation 数据。
    const Quaternion& Node::getOrientation() const { return m_orientation; }

    //-----------------------------------------------------------------------
    /// 设置orientation 数据。
    void Node::setOrientation(const Quaternion& q)
    {
        // ASSERT(!q.isNaN() && "Invalid orientation supplied as parameter");
        if (q.isNaN())
        {
            // LOG_ERROR(__FUNCTION__, "Invalid orientation supplied as parameter");
            m_orientation = Quaternion::IDENTITY;
        }
        else
        {
            m_orientation = q;
            m_orientation.normalise();
        }
        setDirty();
    }
    //-----------------------------------------------------------------------
    /// 重置orientation 数据。
    void Node::resetOrientation(void)
    {
        m_orientation = Quaternion::IDENTITY;
        setDirty();
    }

    //-----------------------------------------------------------------------
    /// 设置位置。
    void Node::setPosition(const Vector3& pos)
    {
        if (pos.isNaN())
        {
            // LOG_ERROR
        }
        m_position = pos;
        setDirty();
    }

    //-----------------------------------------------------------------------
    /// 返回位置。
    const Vector3& Node::getPosition(void) const { return m_position; }
    //-----------------------------------------------------------------------
    /// 执行 translate 对应的处理流程。
    void Node::translate(const Vector3& d, TransformSpace relativeTo)
    {
        switch (relativeTo)
        {
            case TransformSpace::LOCAL:
                // position is relative to parent so transform downwards
                m_position = m_position + m_orientation * d;
                break;
            case TransformSpace::OBJECT:
                // position is relative to parent so transform upwards
                if (m_parent)
                {
                    m_position =
                        m_position + (m_parent->_getDerivedOrientation().inverse() * d) / m_parent->_getDerivedScale();
                }
                else
                {
                    m_position = m_position + d;
                }
                break;
            case TransformSpace::AREN:
                m_position = m_position + d;
                break;
        }
        setDirty();
    }

    //-----------------------------------------------------------------------
    /// 旋转当前对象。
    void Node::rotate(const Quaternion& q, TransformSpace relativeTo)
    {
        // Normalize Quaternionernion to avoid drift
        Quaternion qnorm = q;
        qnorm.normalise();

        switch (relativeTo)
        {
            case TransformSpace::AREN:
                // Rotations are normally relative to local axes, transform up
                m_orientation = qnorm * m_orientation;
                break;
            case TransformSpace::OBJECT:
                // Rotations are normally relative to local axes, transform up
                m_orientation = m_orientation * _getDerivedOrientation().inverse() * qnorm * _getDerivedOrientation();
                break;
            case TransformSpace::LOCAL:
                // Note the order of the mult, i.e. q comes after
                m_orientation = m_orientation * qnorm;
                break;
        }
        setDirty();
    }

    //-----------------------------------------------------------------------
    //-----------------------------------------------------------------------
    /// 返回derived_orientation 数据。
    const Quaternion& Node::_getDerivedOrientation(void) const { return m_derived_orientation; }
    //-----------------------------------------------------------------------
    /// 返回位置。
    const Vector3& Node::_getDerivedPosition(void) const { return m_derived_position; }
    //-----------------------------------------------------------------------
    /// 返回derived_scale 数据。
    const Vector3& Node::_getDerivedScale(void) const { return m_derived_scale; }

    /// 返回inverse_tpose 数据。
    const Matrix4x4& Node::_getInverseTpose(void) const { return m_inverse_Tpose; }

    //-----------------------------------------------------------------------
    /// 设置scale 数据。
    void Node::setScale(const Vector3& inScale)
    {
        if (inScale.isNaN())
        {
            // LOG_ERROR
        }
        m_scale = inScale;
        setDirty();
    }
    //-----------------------------------------------------------------------
    /// 返回scale 数据。
    const Vector3& Node::getScale(void) const { return m_scale; }
    //-----------------------------------------------------------------------
    /// 执行 scale 对应的处理流程。
    void Node::scale(const Vector3& inScale)
    {
        m_scale = m_scale * inScale;
        setDirty();
    }
    //-----------------------------------------------------------------------
    /// 返回name 数据。
    const std::string& Node::getName(void) const { return m_name; }
    //-----------------------------------------------------------------------
    /// 设置as_initial_pose 数据。
    void Node::setAsInitialPose(void)
    {
        m_initial_position    = m_position;
        m_initial_orientation = m_orientation;
        m_initial_scale       = m_scale;
    }
    //-----------------------------------------------------------------------
    /// 重置to_initial_pose 数据。
    void Node::resetToInitialPose(void)
    {
        // m_position = {};// m_initial_position;
        // m_orientation = { {},0,0,0,1 };// m_initial_orientation;
        // m_scale = { {},1,1,1 };//m_initial_scale;
        m_position    = m_initial_position;
        m_orientation = m_initial_orientation;
        m_scale       = m_initial_scale;
        setDirty();
    }
    //-----------------------------------------------------------------------
    /// 返回位置。
    const Vector3& Node::getInitialPosition(void) const { return m_initial_position; }
    //-----------------------------------------------------------------------
    /// 返回initial_orientation 数据。
    const Quaternion& Node::getInitialOrientation(void) const { return m_initial_orientation; }
    //-----------------------------------------------------------------------
    /// 返回initial_scale 数据。
    const Vector3& Node::getInitialScale(void) const { return m_initial_scale; }
    //-----------------------------------------------------------------------
    /// 设置dirty 数据。
    void Node::setDirty() { m_is_dirty = true; }

    /// 检查dirty 数据。
    bool Node::isDirty() const { return m_is_dirty; }
    //---------------------------------------------------------------------
    /// 构造 Bone 实例所需的状态。
    Bone::Bone() : Node(std::string()) {}

    /// 初始化当前对象。
    void Bone::initialize(std::shared_ptr<RawBone> definition, Bone* parent_bone)
    {
        m_definition = definition;

        if (definition)
        {
            m_name = definition->name;
            setOrientation(definition->binding_pose.m_rotation);
            setPosition(definition->binding_pose.m_position);
            setScale(definition->binding_pose.m_scale);
            m_inverse_Tpose = definition->tpose_matrix;
            setAsInitialPose();
        }
        m_parent = parent_bone;
    }

    //---------------------------------------------------------------------
    /// 返回id 数据。
    size_t Bone::getID(void) const
    {
        if (m_definition)
        {
            return m_definition->index;
        }
        return std::numeric_limits<size_t>().max();
    }
} // namespace Piccolo