#pragma once

#include "runtime/core/math/vector3.h"
#include "runtime/resource/res_type/components/rigid_body.h"
#include "runtime/resource/res_type/data/basic_shape.h"

namespace Piccolo
{
    /// 封装 PhysicsScene 类型相关的数据和操作。
    class PhysicsScene;
    /// 列出渲染 Pass可使用的离散取值。
    enum SweepPass
    {
        SWEEP_PASS_UP,
        SWEEP_PASS_SIDE,
        SWEEP_PASS_DOWN,
        SWEEP_PASS_SENSOR
    };

    // 向 Motor 返回碰撞修正后的位移结果和支撑状态。
    /// 定义角色运动控制器需要提供的位移和接触状态接口。
    class Controller
    {
    public:
        /// 释放 Controller 实例所需的状态。
        virtual ~Controller() = default;

        /// 移动当前对象。
        virtual Vector3 move(const Vector3& current_position, const Vector3& displacement) = 0;
        /// 检查grounded 数据。
        virtual bool    isGrounded() const                                                 = 0;
        /// 返回上一次移动是否碰到天花板。
        virtual bool    hitCeiling() const                                                 = 0;
    };

    // 分别扫描竖直和水平位移，并使用竖直胶囊处理碰撞。
    /// 使用胶囊体 sweep、墙面滑动和台阶查询计算角色最终位置。
    class CharacterController : public Controller
    {
    public:
        /// 构造 CharacterController 实例所需的状态。
        CharacterController(const Capsule& capsule);
        /// 释放 CharacterController 实例所需的状态。
        ~CharacterController() = default;

        /// 移动当前对象。
        Vector3 move(const Vector3& current_position, const Vector3& displacement) override;

        // 显式场景重载允许测试在没有加载 World 的情况下复用控制器。
        /// 移动当前对象。
        Vector3 move(PhysicsScene& scene, const Vector3& current_position, const Vector3& displacement);
        /// 检查grounded 数据。
        bool    isGrounded() const override;
        /// 返回上一次向上移动是否碰到天花板。
        bool    hitCeiling() const override;

    private:
        /// 保存角色胶囊的半高与半径配置。
        Capsule        m_capsule;
        /// 保存用于物理查询的胶囊刚体形状及局部偏移。
        RigidBodyShape m_rigidbody_shape;
        /// 记录m_is_grounded 数据是否成立或启用。
        bool           m_is_grounded {false};
        /// 记录m_hit_ceiling 数据是否成立或启用。
        bool           m_hit_ceiling {false};
    };
} // namespace Piccolo
