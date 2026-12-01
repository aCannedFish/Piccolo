#pragma once

#include "runtime/core/math/math.h"
#include "runtime/core/math/transform.h"

#include "runtime/resource/res_type/data/skeleton_data.h"

namespace Piccolo
{
    /// 封装 Node 类型相关的数据和操作。
    class Node
    {
    public:
        // Enumeration denoting the spaces which a transform can be relative to.
        /// 列出变换可使用的离散取值。
        enum class TransformSpace
        {
            /// Transform is relative to the local space
            LOCAL,
            /// Transform is relative to the space of the parent pNode
            AREN,
            /// Transform is relative to object space
            OBJECT
        };
#ifdef _DEBUG
    public:
#else
    protected:
#endif
        /// 引用当前流程使用的m_parent 数据。
        Node* m_parent {nullptr};

        /// 保存当前对象使用的m_name 数据。
        std::string m_name;

        /// Stores the orientation/position/scale of the pNode relative to it's parent.
        /// 保存当前对象使用的m_orientation 数据。
        Quaternion m_orientation {Quaternion::IDENTITY};
        /// 保存当前对象使用的位置。
        Vector3    m_position {Vector3::ZERO};
        /// 保存当前对象使用的m_scale 数据。
        Vector3    m_scale {Vector3::UNIT_SCALE};

        // Cached combined orientation/position/scale.
        /// 保存当前对象使用的m_derived_orientation 数据。
        Quaternion m_derived_orientation {Quaternion::IDENTITY};
        /// 保存当前对象使用的位置。
        Vector3    m_derived_position {Vector3::ZERO};
        /// 保存当前对象使用的m_derived_scale 数据。
        Vector3    m_derived_scale {Vector3::UNIT_SCALE};

        /// The position/orientation/scale to use as a base for keyframe animation
        /// 保存当前对象使用的位置。
        Vector3    m_initial_position {Vector3::ZERO};
        /// 保存当前对象使用的m_initial_orientation 数据。
        Quaternion m_initial_orientation {Quaternion::IDENTITY};
        /// 保存当前对象使用的m_initial_scale 数据。
        Vector3    m_initial_scale {Vector3::UNIT_SCALE};

        /// 保存当前对象使用的m_inverse_Tpose 数据。
        Matrix4x4 m_inverse_Tpose;

        /// 记录m_is_dirty 数据是否成立或启用。
        bool m_is_dirty {true};

    protected:
        /// Only available internally - notification of parent.
        /// 设置parent 数据。
        virtual void setParent(Node* parent);

    public:
        /// 构造 Node 实例所需的状态。
        Node(const std::string name);
        /// 释放 Node 实例所需的状态。
        virtual ~Node();
        /// 清理当前对象。
        void               clear();
        /// 返回name 数据。
        const std::string& getName(void) const;
        /// 返回parent 数据。
        virtual Node*      getParent(void) const;

        /// 返回orientation 数据。
        virtual const Quaternion& getOrientation() const;

        /// 设置orientation 数据。
        virtual void setOrientation(const Quaternion& q);
        /// 重置orientation 数据。
        virtual void resetOrientation(void);

        /// 设置位置。
        virtual void           setPosition(const Vector3& pos);
        /// 返回位置。
        virtual const Vector3& getPosition(void) const;

        /// 设置scale 数据。
        virtual void           setScale(const Vector3& scale);
        /// 返回scale 数据。
        virtual const Vector3& getScale(void) const;

        /// 执行 scale 对应的处理流程。
        virtual void scale(const Vector3& scale);

        // Triggers the pNode to update it's combined transforms.
        /// 更新变换。
        virtual void updateDerivedTransform(void);

        /// 执行 translate 对应的处理流程。
        virtual void translate(const Vector3& d, TransformSpace relativeTo = TransformSpace::AREN);

        // Rotate the pNode around an aritrary axis using a Quarternion.
        /// 旋转当前对象。
        virtual void rotate(const Quaternion& q, TransformSpace relativeTo = TransformSpace::LOCAL);

        // Gets the orientation of the pNode as derived from all parents.
        /// 返回derived_orientation 数据。
        virtual const Quaternion& _getDerivedOrientation(void) const;
        /// 返回位置。
        virtual const Vector3&    _getDerivedPosition(void) const;
        /// 返回derived_scale 数据。
        virtual const Vector3&    _getDerivedScale(void) const;
        /// 返回inverse_tpose 数据。
        virtual const Matrix4x4&  _getInverseTpose(void) const;

        // dirty and update
        /// 检查dirty 数据。
        virtual bool isDirty() const;
        /// 设置dirty 数据。
        virtual void setDirty();
        /// 更新当前对象。
        virtual void update();

        /// 设置as_initial_pose 数据。
        virtual void setAsInitialPose(void);
        /// 重置to_initial_pose 数据。
        virtual void resetToInitialPose(void);

        /// 返回位置。
        virtual const Vector3&    getInitialPosition(void) const;
        /// 返回initial_orientation 数据。
        virtual const Quaternion& getInitialOrientation(void) const;
        /// 返回initial_scale 数据。
        virtual const Vector3&    getInitialScale(void) const;
    };

    /// 封装 Bone 类型相关的数据和操作。
    class Bone : public Node
    {
        friend class LoDSkeleton;

    protected:
        /// 引用当前流程使用的m_definition 数据。
        std::shared_ptr<RawBone> m_definition {};
        // physics simulation and actor status

    public:
        /// 构造 Bone 实例所需的状态。
        Bone();
        /// 初始化当前对象。
        void initialize(std::shared_ptr<RawBone> definition, Bone* parent_bone);

        /// 返回id 数据。
        size_t getID(void) const;
    };
} // namespace Piccolo
