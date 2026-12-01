#include "test_checks.h"

#include "runtime/core/log/log_system.h"
#include "runtime/function/controller/character_controller.h"
#include "runtime/function/global/global_context.h"
#include "runtime/function/physics/physics_scene.h"

#include <iostream>

using namespace Piccolo;

namespace
{
    // Release the async logger before spdlog's process-wide thread pool is destroyed.
    /// 封装 TestLog 类型相关的数据和操作。
    struct TestLog
    {
        /// 构造 TestLog 实例所需的状态。
        TestLog()
        {
            g_runtime_global_context.m_logger_system = std::make_shared<LogSystem>();
        }

        /// 释放 TestLog 实例所需的状态。
        ~TestLog()
        {
            g_runtime_global_context.m_logger_system.reset();
        }
    };

    // Use real Jolt bodies to exercise query normals, distances, and contact response together.
    /// 添加box 数据。
    void addBox(PhysicsScene& scene, const Vector3& position, const Vector3& half_extents)
    {
        RigidBodyComponentRes resource;
        resource.m_inverse_mass = 0.f;
        resource.m_actor_type   = 0;
        resource.m_shapes.emplace_back();
        auto& shape                                                  = resource.m_shapes.back();
        shape.m_type                                                 = RigidBodyShapeType::box;
        shape.m_geometry                                             = PICCOLO_REFLECTION_NEW(Box);
        static_cast<Box*>(shape.m_geometry.getPtr())->m_half_extents = half_extents;
        const uint32_t body =
            scene.createRigidBody(Transform(position, Quaternion::IDENTITY, Vector3::UNIT_SCALE), resource);
        require(body != s_invalid_rigidbody_id, "Fixture body was created");
    }

    /// 验证 PlatformLanding 对应的回归场景和边界行为。
    void testPlatformLanding(PhysicsScene& scene)
    {
        CharacterController controller {Capsule()};
        const Vector3       position = controller.move(scene, Vector3(-4.f, 0.f, 4.f), Vector3(0.f, 0.f, -5.f));
        requireNear(position.z, 1.005f, "Character lands on platform top", 0.015f);
        require(controller.isGrounded(), "Platform reports ground support");
        const Vector3 jump = controller.move(scene, position, Vector3(0.f, 0.f, 0.3f));
        requireNear(jump.z, position.z + 0.3f, "Character can jump away from a support surface");
        require(!controller.isGrounded(), "Jump clears grounded state");
    }

    /// 验证 WallAndSliding 对应的回归场景和边界行为。
    void testWallAndSliding(PhysicsScene& scene)
    {
        CharacterController controller {Capsule()};
        const Vector3       blocked = controller.move(scene, Vector3(0.f, 0.f, 0.01f), Vector3(20.f, 0.f, 0.f));
        require(blocked.x > 1.15f && blocked.x < 1.21f, "Sweep blocks large displacements before the wall");
        const Vector3 slide = controller.move(scene, Vector3(0.f, 0.f, 0.01f), Vector3(3.f, 2.f, 0.f));
        require(slide.x < 1.21f, "Slide stays outside the wall");
        requireNear(slide.y, 2.f, "Slide retains tangential movement", 0.02f);
    }

    /// 验证 FallingAlongWall 对应的回归场景和边界行为。
    void testFallingAlongWall(PhysicsScene& scene)
    {
        CharacterController controller {Capsule()};
        const Vector3       position = controller.move(scene, Vector3(1.19f, 0.f, 3.f), Vector3(1.f, 0.f, -1.f));
        requireNear(position.z, 2.f, "Wall contact does not cancel downward motion", 0.01f);
        require(!controller.isGrounded(), "Wall cannot count as ground");
    }

    /// 验证 LeavingPlatform 对应的回归场景和边界行为。
    void testLeavingPlatform(PhysicsScene& scene)
    {
        CharacterController controller {Capsule()};
        const Vector3       position = controller.move(scene, Vector3(-4.f, 0.f, 1.005f), Vector3(0.f, 3.f, 0.f));
        requireNear(position.y, 3.f, "Character moves beyond the platform edge");
        require(!controller.isGrounded(), "Ground probe uses the final horizontal position");
    }

    /// 验证 Ceiling 对应的回归场景和边界行为。
    void testCeiling(PhysicsScene& scene)
    {
        CharacterController controller {Capsule()};
        const Vector3       position = controller.move(scene, Vector3(0.f, 5.f, 0.01f), Vector3(0.f, 0.f, 2.f));
        requireNear(position.z, 0.795f, "Capsule top stops below ceiling", 0.015f);
        require(controller.hitCeiling(), "Ceiling contact reaches the motor");
        require(!controller.isGrounded(), "Ceiling does not count as ground");
    }

    // Same compound boxes, spacing and capsule as the default level's Stairs and Player.
    /// 验证 Staircase 对应的回归场景和边界行为。
    void testStaircase(PhysicsScene& scene)
    {
        RigidBodyComponentRes stairs {};
        stairs.m_shapes.resize(8);
        for (int i = 0; i < 8; ++i)
        {
            auto& shape = stairs.m_shapes[i];
            shape.m_type = RigidBodyShapeType::box;
            shape.m_geometry = PICCOLO_REFLECTION_NEW(Box);
            const float half_height = 0.125f * (i + 1);
            static_cast<Box*>(shape.m_geometry.getPtr())->m_half_extents = Vector3(0.125f, 1.f, half_height);
            shape.m_local_transform.m_position = Vector3(0.875f - i * 0.25f, 0.f, half_height);
        }
        require(scene.createRigidBody(Transform(Vector3(0.f, -14.f, 0.f), Quaternion::IDENTITY, Vector3::UNIT_SCALE),
                                      stairs) != s_invalid_rigidbody_id, "Stair fixture loads");
        for (float dt : {1.f / 30.f, 1.f / 60.f, 1.f / 120.f})
        {
            for (float speed : {2.f, 4.f})
            {
                CharacterController controller {Capsule()};
                Vector3 position(1.55f, -14.f, 0.005f);
                position = controller.move(scene, position, Vector3::ZERO);
                for (int direction : {-1, 1})
                {
                    const bool ascending = direction < 0;
                    int frames = 0;
                    int lost_support = 0;
                    float max_height_change = 0.f;
                    while (ascending ? position.x > -0.86f : position.x < 1.55f)
                    {
                        const Vector3 previous = position;
                        position = controller.move(scene, previous, Vector3(direction * speed * dt, 0.f, 0.f));
                        const float dz = position.z - previous.z;
                        require(ascending ? dz > -0.008f : dz < 0.008f, "Stair height remains monotonic");
                        max_height_change = std::max(max_height_change, std::abs(dz));
                        if (!controller.isGrounded())
                        {
                            ++lost_support;
                        }
                        require(++frames < 6.f / dt, "Character traverses the stairs without sticking");
                    }
                    std::cout << (ascending ? "Up" : "Down") << " speed=" << speed << " dt=" << dt
                              << " unsupported frames=" << lost_support << " peak dz=" << max_height_change << '\n';
                    require(lost_support == 0, "Consecutive treads keep continuous ground support");
                    requireNear(position.z, ascending ? 2.005f : 0.005f, "Stair traversal reaches the correct level", 0.01f);
                }
            }
        }
    }

    /// 验证 StepLimits 对应的回归场景和边界行为。
    void testStepLimits(PhysicsScene& scene)
    {
        addBox(scene, Vector3(-7.f, -4.f, 0.25f), Vector3(0.6f, 0.6f, 0.25f));
        addBox(scene, Vector3(-7.f, -7.f, 0.125f), Vector3(0.6f, 0.6f, 0.125f));
        addBox(scene, Vector3(-7.f, -7.f, 2.23f), Vector3(2.f, 1.f, 0.05f));
        for (float y : {-4.f, -7.f})
        {
            CharacterController controller {Capsule()};
            Vector3 position(-9.f, y, 0.005f);
            for (int frame = 0; frame < 100; ++frame)
            {
                position = controller.move(scene, position, Vector3(0.04f, 0.f, 0.f));
            }
            require(position.x < -7.6f && position.z < 0.02f, "High ledges and low headroom block step-up");
        }

        CharacterController controller {Capsule()};
        Vector3 ledge(-7.f, -4.f, 0.505f);
        ledge = controller.move(scene, ledge, Vector3::ZERO);
        require(controller.isGrounded(), "Start on the tall ledge");
        ledge = controller.move(scene, ledge, Vector3(0.f, 1.5f, 0.f));
        require(!controller.isGrounded() && ledge.z > 0.49f, "A large drop starts a real fall");
    }

    /// 验证 SweepContract 对应的回归场景和边界行为。
    void testSweepContract(PhysicsScene& scene)
    {
        RigidBodyShape shape;
        shape.m_geometry                                             = PICCOLO_REFLECTION_NEW(Box);
        static_cast<Box*>(shape.m_geometry.getPtr())->m_half_extents = Vector3(0.25f, 0.25f, 0.25f);
        shape.m_type                                                 = RigidBodyShapeType::box;
        std::vector<PhysicsHitInfo> hits;
        const Transform             transform(Vector3(0.f, -5.f, 3.f), Quaternion::IDENTITY, Vector3(2.f, 2.f, 2.f));
        require(scene.sweep(shape, transform.getMatrix(), Vector3::NEGATIVE_UNIT_Z, 5.f, hits), "Sweep finds floor");
        requireNear(hits.front().hit_distance, 2.5f, "Query scale is applied once", 0.01f);
        requireNear(hits.front().hit_normal.z, 1.f, "Floor normal points upward");
        require(!scene.sweep(shape, transform.getMatrix(), Vector3::UNIT_Z, 1.f, hits), "Upward sweep misses");
        require(hits.empty(), "Miss clears previous results");
        hits.emplace_back();
        require(!scene.sweep(shape, transform.getMatrix(), Vector3::ZERO, 1.f, hits), "Zero direction has no hit");
        require(hits.empty(), "Empty sweep clears previous results");
    }
} // namespace

/// 解析启动参数并执行该可执行程序的主流程。
int main()
{
    try
    {
        TestLog log;
        PhysicsScene scene(Vector3(0.f, 0.f, -9.8f));
        addBox(scene, Vector3(0.f, 0.f, -0.5f), Vector3(20.f, 20.f, 0.5f));
        addBox(scene, Vector3(2.f, 0.f, 3.f), Vector3(0.5f, 10.f, 3.f));
        addBox(scene, Vector3(-4.f, 0.f, 0.5f), Vector3(1.f, 1.f, 0.5f));
        addBox(scene, Vector3(0.f, 5.f, 3.f), Vector3(1.f, 1.f, 0.2f));
        testPlatformLanding(scene);
        testWallAndSliding(scene);
        testFallingAlongWall(scene);
        testLeavingPlatform(scene);
        testCeiling(scene);
        testSweepContract(scene);
        testStaircase(scene);
        testStepLimits(scene);
        std::cout << "Passed 8 controller regression cases.\n";
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
