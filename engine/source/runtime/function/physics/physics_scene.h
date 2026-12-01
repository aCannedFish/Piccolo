#pragma once

#include "runtime/core/math/axis_aligned.h"

#include "runtime/function/physics/physics_config.h"

namespace JPH
{
    /// 组织物理系统的初始化、逐帧更新与清理流程。
    class PhysicsSystem;
    /// 组织系统的初始化、逐帧更新与清理流程。
    class JobSystem;
    /// 封装 TempAllocator 类型相关的数据和操作。
    class TempAllocator;
    /// 封装 BroadPhaseLayerInterface 类型相关的数据和操作。
    class BroadPhaseLayerInterface;
#ifdef ENABLE_PHYSICS_DEBUG_RENDERER
    /// 封装 DebugRenderer 类型相关的数据和操作。
    class DebugRenderer;
#endif
} // namespace JPH

namespace Piccolo
{
    /// 保存对象的平移、旋转和缩放，并生成对应的变换矩阵。
    class Transform;
    /// 保存组件所需的配置与运行数据。
    class RigidBodyComponentRes;
    /// 封装 RigidBodyShape 类型相关的数据和操作。
    class RigidBodyShape;

    /// 保存当前对象使用的xffffffff 数据。
    static constexpr uint32_t s_invalid_rigidbody_id = 0xffffffff;

    /// 描述一次射线或形状扫描命中的世界位置、法线、距离和刚体 ID。
    struct PhysicsHitInfo
    {
        /// 碰撞表面上的世界空间命中位置。
        Vector3  hit_position;
        // Normal points outward from the hit body, toward the query shape or ray.
        /// 从被命中刚体指向查询形状的世界空间外法线。
        Vector3  hit_normal;
        /// 从查询起点沿扫描方向到命中位置的距离。
        float    hit_distance {0.f};
        /// Jolt 刚体的索引与序列号；无效值表示没有刚体。
        uint32_t body_id {s_invalid_rigidbody_id};
    };

    /// 管理一个关卡的 Jolt 物理世界，并提供刚体和场景查询接口。
    class PhysicsScene
    {
        /// 聚合 PhysicsScene 独占的 Jolt 系统、任务系统和临时分配器。
        struct JoltPhysics
        {
            /// 持有 Jolt 物理世界，负责刚体、碰撞和模拟更新。
            JPH::PhysicsSystem*            m_jolt_physics_system {nullptr};
            /// 持有 Jolt 工作线程池。
            JPH::JobSystem*                m_jolt_job_system {nullptr};
            /// 持有每次物理更新使用的临时内存分配器。
            JPH::TempAllocator*            m_temp_allocator {nullptr};
            /// 把对象层映射到宽相位层。
            JPH::BroadPhaseLayerInterface* m_jolt_broad_phase_layer_interface {nullptr};

            /// 保存当前对象使用的m_collision_steps 数据。
            int m_collision_steps {1};
            /// 保存当前对象使用的m_integration_substeps 数据。
            int m_integration_substeps {1};
        };

    public:
        /// 构造 PhysicsScene 实例所需的状态。
        PhysicsScene(const Vector3& gravity);
        /// 释放 PhysicsScene 实例所需的状态。
        virtual ~PhysicsScene();

        /// 返回该物理场景使用的世界重力。
        const Vector3& getGravity() const { return m_config.m_gravity; }

        /// 根据组件资源创建静态刚体及复合碰撞形状，并返回刚体 ID。
        uint32_t createRigidBody(const Transform& global_transform, const RigidBodyComponentRes& rigidbody_actor_res);
        /// 把刚体加入延迟删除队列，下一次物理更新时统一移除。
        void     removeRigidBody(uint32_t body_id);

        /// 把对象的最新世界变换同步到指定 Jolt 刚体。
        void updateRigidBodyGlobalTransform(uint32_t body_id, const Transform& global_transform);

        /// 推进物理模拟，并处理等待删除的刚体。
        void tick(float delta_time);

        /// cast a ray and find the hits
        /// @ray_origin: origin of ray
        /// @ray_direction: ray direction
        /// @ray_length: ray length, anything beyond this length will not be reported as a hit
        /// @out_hits: the found hits, sorted by distance
        /// @return: true if any hits found, else false
        /// 沿射线收集全部命中，结果按距离从近到远排列。
        bool raycast(Vector3                      ray_origin,
                     Vector3                      ray_direction,
                     float                        ray_length,
                     std::vector<PhysicsHitInfo>& out_hits);

        /// cast a shape and find the hits
        /// @shape: the casted rigidbody shape
        /// @shape_transform: the initial global transform of the casted shape
        /// @sweep_direction: sweep direction
        /// @sweep_length: sweep length, anything beyond this length will not be reported as a hit
        /// @out_hits: the found hits, sorted by distance
        /// @return: true if any hits found, else false
        /// 沿指定方向扫描刚体形状，结果按距离从近到远排列。
        bool sweep(const RigidBodyShape&        shape,
                   const Matrix4x4&             shape_transform,
                   Vector3                      sweep_direction,
                   float                        sweep_length,
                   std::vector<PhysicsHitInfo>& out_hits);

        /// overlap test
        /// @shape: rigidbody shape
        /// @return: true if overlapped with any rigidbodies
        /// 检查给定形状在指定世界变换下是否与任意刚体重叠。
        bool isOverlap(const RigidBodyShape& shape, const Matrix4x4& global_transform);

        /// 返回指定刚体中每个子形状的世界空间轴对齐包围盒。
        void getShapeBoundingBoxes(uint32_t body_id, std::vector<AxisAlignedBox>& out_bounding_boxes) const;

#ifdef ENABLE_PHYSICS_DEBUG_RENDERER
        /// 绘制物理场景。
        void drawPhysicsScene(JPH::DebugRenderer* debug_renderer);
#endif

    protected:
        // 每个 PhysicsScene 独占一套 Jolt 世界和任务资源。
        /// 保存 Jolt 物理世界、任务系统、分配器和宽相位层映射。
        JoltPhysics m_physics;

        /// 保存重力、容量和物理更新频率配置。
        PhysicsConfig m_config;

        /// 保存等待下一次 tick 安全移除的刚体 ID。
        std::vector<uint32_t> m_pending_remove_bodies;
    };
} // namespace Piccolo
