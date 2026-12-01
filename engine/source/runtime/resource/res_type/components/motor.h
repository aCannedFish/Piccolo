#pragma once

#include "runtime/core/math/vector3.h"
#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/resource/res_type/data/basic_shape.h"

namespace Piccolo
{
    /// 列出控制器类型可使用的离散取值。
    enum class ControllerType : unsigned char
    {
        none,
        physics,
        invalid
    };

    REFLECTION_TYPE(ControllerConfig)
    /// 保存控制器配置所需的配置与运行数据。
    CLASS(ControllerConfig, Fields)
    {
        REFLECTION_BODY(ControllerConfig);

    public:
        /// 释放 ControllerConfig 实例所需的状态。
        virtual ~ControllerConfig() {}
    };

    REFLECTION_TYPE(PhysicsControllerConfig)
    /// 保存物理控制器配置所需的配置与运行数据。
    CLASS(PhysicsControllerConfig : public ControllerConfig, Fields)
    {
        REFLECTION_BODY(PhysicsControllerConfig);

    public:
        /// 构造 PhysicsControllerConfig 实例所需的状态。
        PhysicsControllerConfig() {}
        /// 释放 PhysicsControllerConfig 实例所需的状态。
        ~PhysicsControllerConfig() {}
        /// 保存当前对象使用的m_capsule_shape 数据。
        Capsule m_capsule_shape;
    };

    // Editable movement parameters. Height mode keeps existing serialized assets compatible.
    REFLECTION_TYPE(MotorComponentRes)
    /// 保存组件所需的配置与运行数据。
    CLASS(MotorComponentRes, Fields)
    {
        REFLECTION_BODY(MotorComponentRes);

    public:
        /// 构造 MotorComponentRes 实例所需的状态。
        MotorComponentRes() = default;
        /// 释放 MotorComponentRes 实例所需的状态。
        ~MotorComponentRes();

        /// 保存当前对象使用的m_move_speed 数据。
        float m_move_speed { 0.f};
        /// 保存当前对象使用的m_jump_height 数据。
        float m_jump_height {0.f};
        /// 记录m_use_jump_initial_speed 数据是否成立或启用。
        bool m_use_jump_initial_speed {false};
        float m_jump_initial_speed {4.5f}; // Metres per second along the world Z axis.
        /// 保存当前对象使用的m_max_move_speed_ratio 数据。
        float m_max_move_speed_ratio { 0.f};
        /// 保存当前对象使用的m_max_sprint_speed_ratio 数据。
        float m_max_sprint_speed_ratio { 0.f};
        /// 保存当前对象使用的m_move_acceleration 数据。
        float m_move_acceleration {0.f};
        /// 保存当前对象使用的m_sprint_acceleration 数据。
        float m_sprint_acceleration { 0.f};

        /// 保存当前对象使用的控制器配置。
        Reflection::ReflectionPtr<ControllerConfig> m_controller_config;
    };
} // namespace Piccolo
