#pragma once

#include "runtime/resource/res_type/components/motor.h"

#include "runtime/function/animation/locomotion_motion.h"
#include "runtime/function/controller/character_controller.h"
#include "runtime/function/framework/component/component.h"

namespace Piccolo
{
    /// 列出状态可使用的离散取值。
    enum class MotorState : unsigned char
    {
        moving,
        jumping
    };

    /// 列出状态可使用的离散取值。
    enum class JumpState : unsigned char
    {
        idle,
        rising,
        falling
    };

    // Converts input into desired motion and updates jump state from controller contacts.
    REFLECTION_TYPE(MotorComponent)
    /// 封装 MotorComponent 类型相关的数据和操作。
    CLASS(MotorComponent : public Component, WhiteListFields,WhiteListMethods)
    {
        REFLECTION_BODY(MotorComponent)
    public:
        /// 构造 MotorComponent 实例所需的状态。
        MotorComponent() = default;

        /// 执行 postLoadResource 对应的处理流程。
        void postLoadResource(std::weak_ptr<GObject> parent_object) override;

        /// 释放 MotorComponent 实例所需的状态。
        ~MotorComponent() override;

        /// 更新当前对象。
        void tick(float delta_time) override;
        /// 更新player_motor 数据。
        void tickPlayerMotor(float delta_time);

        // Resolve the selected authoring mode into a nonnegative launch speed.
        /// 计算jump_initial_speed 数据。
        static float calculateJumpInitialSpeed(const MotorComponentRes& resource, float gravity);

        /// 返回位置。
        const Vector3& getTargetPosition() const { return m_target_position; }

        /// 返回speed_ratio 数据。
        float getSpeedRatio() const { return m_move_speed_ratio; }
        /// 返回is_moving 数据。
        bool  getIsMoving() const { return m_is_moving; }
        /// 返回locomotion_motion 数据。
        const LocomotionMotion& getLocomotionMotion() const { return m_motion; }
        /// 检查jumping 数据。
        bool isJumping() const
        {
            return m_jump_state != JumpState::idle;
        }

        META(Enable)
        /// 返回off_stuck_dead 数据。
        void getOffStuckDead();

    private:
        /// 执行 calculatedDesiredHorizontalMoveSpeed 对应的处理流程。
        void calculatedDesiredHorizontalMoveSpeed(unsigned int command, float delta_time);
        /// 执行 calculatedDesiredVerticalMoveSpeed 对应的处理流程。
        void calculatedDesiredVerticalMoveSpeed(unsigned int command, float delta_time);
        /// 执行 calculatedDesiredMoveDirection 对应的处理流程。
        void calculatedDesiredMoveDirection(unsigned int command, const Quaternion& object_rotation);
        /// 计算desired_displacement 数据。
        void calculateDesiredDisplacement(float delta_time);
        /// 计算位置。
        void calculateTargetPosition(const Vector3&& current_position);

        META(Enable)
        /// 保存当前对象使用的m_motor_res 数据。
        MotorComponentRes m_motor_res;

        /// 保存当前对象使用的m_move_speed_ratio 数据。
        float m_move_speed_ratio {0.f};
        /// 保存当前对象使用的m_vertical_move_speed 数据。
        float m_vertical_move_speed {0.f};
        /// 保存当前对象使用的m_jump_horizontal_speed_ratio 数据。
        float m_jump_horizontal_speed_ratio {0.f};

        /// 保存当前对象使用的m_desired_displacement 数据。
        Vector3 m_desired_displacement;
        /// 保存当前对象使用的方向。
        Vector3 m_desired_horizontal_move_direction;
        /// 保存当前对象使用的m_jump_initial_velocity 数据。
        Vector3 m_jump_initial_velocity;
        /// 保存当前对象使用的位置。
        Vector3 m_target_position;

        /// 保存当前对象使用的m_motion 数据。
        LocomotionMotion m_motion;

        /// 保存当前对象使用的状态。
        MotorState m_motor_state {MotorState::moving};
        /// 保存当前对象使用的状态。
        JumpState  m_jump_state {JumpState::idle};

        /// 保存当前对象使用的控制器类型。
        ControllerType m_controller_type {ControllerType::none};
        /// 引用当前流程使用的控制器。
        Controller*    m_controller {nullptr};

        META(Enable)
        /// 记录m_is_moving 数据是否成立或启用。
        bool m_is_moving {false};
    };
} // namespace Piccolo
