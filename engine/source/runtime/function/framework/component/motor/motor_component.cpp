#include "runtime/function/framework/component/motor/motor_component.h"

#include "runtime/core/base/macro.h"

#include "runtime/function/character/character.h"
#include "runtime/function/controller/character_controller.h"
#include "runtime/function/framework/component/animation/animation_component.h"
#include "runtime/function/framework/component/camera/camera_component.h"
#include "runtime/function/framework/component/transform/transform_component.h"
#include "runtime/function/framework/level/level.h"
#include "runtime/function/framework/object/object.h"
#include "runtime/function/framework/world/world_manager.h"
#include "runtime/function/global/global_context.h"
#include "runtime/function/input/input_system.h"
#include "runtime/function/physics/physics_scene.h"

namespace Piccolo
{
    /// 执行 postLoadResource 对应的处理流程。
    void MotorComponent::postLoadResource(std::weak_ptr<GObject> parent_object)
    {
        m_parent_object = parent_object;

        if (m_motor_res.m_controller_config.getTypeName() == "PhysicsControllerConfig")
        {
            m_controller_type = ControllerType::physics;
            PhysicsControllerConfig* controller_config =
                static_cast<PhysicsControllerConfig*>(m_motor_res.m_controller_config);
            m_controller = new CharacterController(controller_config->m_capsule_shape);
        }
        else if (m_motor_res.m_controller_config != nullptr)
        {
            m_controller_type = ControllerType::invalid;
            LOG_ERROR("invalid controller type, not able to move");
        }

        const TransformComponent* transform_component = parent_object.lock()->tryGetComponentConst(TransformComponent);

        m_target_position = transform_component->getPosition();
    }

    /// 返回off_stuck_dead 数据。
    void MotorComponent::getOffStuckDead() { LOG_INFO("Some get off stuck dead logic"); }
    /// 释放 MotorComponent 实例所需的状态。
    MotorComponent::~MotorComponent()
    {
        if (m_controller_type == ControllerType::physics)
        {
            delete m_controller;
            m_controller = nullptr;
        }
    }

    /// 更新当前对象。
    void MotorComponent::tick(float delta_time) { tickPlayerMotor(delta_time); }

    /// 更新player_motor 数据。
    void MotorComponent::tickPlayerMotor(float delta_time)
    {
        m_motion = {};
        m_motion.airborne = isJumping();
        if (!m_parent_object.lock())
            return;

        std::shared_ptr<Level> current_level = g_runtime_global_context.m_world_manager->getCurrentActiveLevel().lock();
        std::shared_ptr<Character> current_character = current_level->getCurrentActiveCharacter().lock();
        if (current_character == nullptr)
            return;

        if (current_character->getObjectID() != m_parent_object.lock()->getID())
            return;

        TransformComponent* transform_component =
            m_parent_object.lock()->tryGetComponent<TransformComponent>("TransformComponent");

        Radian turn_angle_yaw = g_runtime_global_context.m_input_system->m_cursor_delta_yaw;

        unsigned int command = g_runtime_global_context.m_input_system->getGameCommand();

        if (command >= (unsigned int)GameCommand::invalid)
            return;

        const bool was_airborne = isJumping();
        const Vector3 start = transform_component->getPosition();
        calculatedDesiredHorizontalMoveSpeed(command, delta_time);
        calculatedDesiredVerticalMoveSpeed(command, delta_time);
        calculatedDesiredMoveDirection(command, transform_component->getRotation());
        calculateDesiredDisplacement(delta_time);
        calculateTargetPosition(transform_component->getPosition());

        Vector3 horizontal_delta = m_target_position - start;
        horizontal_delta.z = 0.f;
        m_motion.horizontal_displacement = horizontal_delta;
        m_motion.horizontal_distance = horizontal_delta.length();
        if (delta_time > 0.f && m_motor_res.m_move_speed > 0.f)
        {
            m_motion.horizontal_speed = m_motion.horizontal_distance / delta_time;
            m_motion.speed_ratio = m_motion.horizontal_speed / m_motor_res.m_move_speed;
        }
        m_motion.airborne = isJumping();
        m_motion.just_landed = was_airborne && !m_motion.airborne;
        transform_component->setPosition(m_target_position);
    }

    /// 执行 calculatedDesiredHorizontalMoveSpeed 对应的处理流程。
    void MotorComponent::calculatedDesiredHorizontalMoveSpeed(unsigned int command, float delta_time)
    {
        bool has_move_command = ((unsigned int)GameCommand::forward | (unsigned int)GameCommand::backward |
                                 (unsigned int)GameCommand::left | (unsigned int)GameCommand::right) &
                                command;
        has_move_command &= ((unsigned int)GameCommand::free_carema & command) == 0;
        m_motion.wants_move = has_move_command;
        bool has_sprint_command = (unsigned int)GameCommand::sprint & command;

        bool  is_acceleration    = false;
        float final_acceleration = m_motor_res.m_move_acceleration;
        float min_speed_ratio    = 0.f;
        float max_speed_ratio    = 0.f;
        if (has_move_command)
        {
            is_acceleration = true;
            max_speed_ratio = m_motor_res.m_max_move_speed_ratio;
            if (m_move_speed_ratio >= m_motor_res.m_max_move_speed_ratio)
            {
                final_acceleration = m_motor_res.m_sprint_acceleration;
                is_acceleration    = has_sprint_command;
                min_speed_ratio    = m_motor_res.m_max_move_speed_ratio;
                max_speed_ratio    = m_motor_res.m_max_sprint_speed_ratio;
            }
        }
        else
        {
            is_acceleration = false;
            min_speed_ratio = 0.f;
            max_speed_ratio = m_motor_res.m_max_sprint_speed_ratio;
        }

        m_move_speed_ratio += (is_acceleration ? 1.0f : -1.0f) * final_acceleration * delta_time;
        m_move_speed_ratio = std::clamp(m_move_speed_ratio, min_speed_ratio, max_speed_ratio);
    }

    /// 计算jump_initial_speed 数据。
    float MotorComponent::calculateJumpInitialSpeed(const MotorComponentRes& resource, float gravity)
    {
        if (resource.m_use_jump_initial_speed)
        {
            return std::max(resource.m_jump_initial_speed, 0.f);
        }
        return Math::sqrt(2.f * std::max(gravity, 0.f) * std::max(resource.m_jump_height, 0.f));
    }

    /// 执行 calculatedDesiredVerticalMoveSpeed 对应的处理流程。
    void MotorComponent::calculatedDesiredVerticalMoveSpeed(unsigned int command, float delta_time)
    {
        std::shared_ptr<PhysicsScene> physics_scene =
            g_runtime_global_context.m_world_manager->getCurrentActivePhysicsScene().lock();
        ASSERT(physics_scene);

        const float gravity = physics_scene->getGravity().length();

        if (m_jump_state == JumpState::idle)
        {
            // Read reflected parameters at takeoff so editor changes affect the next jump.
            const float jump_speed = calculateJumpInitialSpeed(m_motor_res, gravity);
            if (jump_speed > 0.f && ((unsigned int)GameCommand::jump & command))
            {
                m_jump_state                  = JumpState::rising;
                m_vertical_move_speed         = jump_speed;
                m_jump_horizontal_speed_ratio = m_move_speed_ratio;
            }
            else
            {
                m_vertical_move_speed = 0.f;
            }
        }
        else if (m_jump_state == JumpState::rising || m_jump_state == JumpState::falling)
        {
            m_vertical_move_speed -= gravity * delta_time;
            if (m_vertical_move_speed <= 0.f)
            {
                m_jump_state = JumpState::falling;
            }
        }
    }

    /// 执行 calculatedDesiredMoveDirection 对应的处理流程。
    void MotorComponent::calculatedDesiredMoveDirection(unsigned int command, const Quaternion& object_rotation)
    {
        if (m_jump_state == JumpState::idle)
        {
            Vector3 forward_dir = object_rotation * Vector3::NEGATIVE_UNIT_Y;
            Vector3 left_dir    = object_rotation * Vector3::UNIT_X;

            if (command > 0)
            {
                m_desired_horizontal_move_direction = Vector3::ZERO;
            }

            if ((unsigned int)GameCommand::forward & command)
            {
                m_desired_horizontal_move_direction += forward_dir;
            }

            if ((unsigned int)GameCommand::backward & command)
            {
                m_desired_horizontal_move_direction -= forward_dir;
            }

            if ((unsigned int)GameCommand::left & command)
            {
                m_desired_horizontal_move_direction += left_dir;
            }

            if ((unsigned int)GameCommand::right & command)
            {
                m_desired_horizontal_move_direction -= left_dir;
            }

            m_desired_horizontal_move_direction.normalise();
        }
    }

    /// 计算desired_displacement 数据。
    void MotorComponent::calculateDesiredDisplacement(float delta_time)
    {
        float horizontal_speed_ratio =
            m_jump_state == JumpState::idle ? m_move_speed_ratio : m_jump_horizontal_speed_ratio;
        m_desired_displacement =
            m_desired_horizontal_move_direction * m_motor_res.m_move_speed * horizontal_speed_ratio * delta_time +
            Vector3::UNIT_Z * m_vertical_move_speed * delta_time;
    }

    /// 计算位置。
    void MotorComponent::calculateTargetPosition(const Vector3&& current_position)
    {
        Vector3 final_position;

        switch (m_controller_type)
        {
            case ControllerType::none:
                final_position = current_position + m_desired_displacement;
                break;
            case ControllerType::physics:
                final_position = m_controller->move(current_position, m_desired_displacement);
                break;
            default:
                final_position = current_position;
                break;
        }

        // The physical controller reports support at the actual platform height.
        if (m_controller_type == ControllerType::physics)
        {
            if (m_controller->isGrounded())
            {
                m_jump_state = JumpState::idle;
                m_vertical_move_speed = 0.f;
            }
            else if (m_jump_state == JumpState::idle || m_controller->hitCeiling())
            {
                m_jump_state = JumpState::falling;
                m_vertical_move_speed = 0.f;
                m_jump_horizontal_speed_ratio = m_move_speed_ratio;
            }
        }
        else if (m_jump_state == JumpState::falling && final_position.z <= 0.f)
        {
            // Characters without a physics controller retain the original ground plane.
            final_position.z = 0.f;
            m_jump_state = JumpState::idle;
            m_vertical_move_speed = 0.f;
        }

        m_is_moving       = (final_position - current_position).squaredLength() > 0.f;
        m_target_position = final_position;
    }

} // namespace Piccolo
