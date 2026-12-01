#include "runtime/function/controller/character_controller.h"

#include "runtime/core/base/macro.h"

#include "runtime/function/framework/component/motor/motor_component.h"
#include "runtime/function/framework/world/world_manager.h"
#include "runtime/function/global/global_context.h"
#include "runtime/function/physics/physics_scene.h"

#include <algorithm>
#include <cmath>

namespace Piccolo
{
    /// 构造 CharacterController 实例所需的状态。
    CharacterController::CharacterController(const Capsule& capsule) : m_capsule(capsule)
    {
        m_rigidbody_shape                                    = RigidBodyShape();
        m_rigidbody_shape.m_geometry                         = PICCOLO_REFLECTION_NEW(Capsule);
        *static_cast<Capsule*>(m_rigidbody_shape.m_geometry) = m_capsule;

        m_rigidbody_shape.m_type = RigidBodyShapeType::capsule;

        Quaternion orientation;
        orientation.fromAngleAxis(Radian(Degree(90.f)), Vector3::UNIT_X);

        m_rigidbody_shape.m_local_transform =
            Transform(Vector3(0, 0, capsule.m_half_height + capsule.m_radius), orientation, Vector3::UNIT_SCALE);
    }

    /// 移动当前对象。
    Vector3 CharacterController::move(const Vector3& current_position, const Vector3& displacement)
    {
        std::shared_ptr<PhysicsScene> physics_scene =
            g_runtime_global_context.m_world_manager->getCurrentActivePhysicsScene().lock();
        ASSERT(physics_scene);

        return move(*physics_scene, current_position, displacement);
    }

    namespace
    {
        constexpr float kContactOffset        = 0.005f;
        constexpr float kMaxStepHeight = 0.30f; // The default stairs have 0.25 m risers.
        constexpr float kGroundProbeDistance  = 0.05f;
        constexpr float kMinimumGroundNormalZ = 0.7071068f;

        // 忽略切向接触，防止地面阻挡水平移动或墙面阻挡下落。
        /// 扫描胶囊并返回第一个迎向运动方向的阻挡命中，忽略切向接触。
        bool findBlockingHit(PhysicsScene&         scene,
                             const RigidBodyShape& shape,
                             const Vector3&        position,
                             const Vector3&        direction,
                             float                 distance,
                             PhysicsHitInfo&       result)
        {
            std::vector<PhysicsHitInfo> hits;
            const Transform             transform(position, Quaternion::IDENTITY, Vector3::UNIT_SCALE);
            scene.sweep(shape, transform.getMatrix(), direction, distance, hits);
            for (const PhysicsHitInfo& hit : hits)
            {
                if (direction.dotProduct(hit.hit_normal) < -0.0001f)
                {
                    result = hit;
                    return true;
                }
            }
            return false;
        }

        // 胶囊压在踏面棱边时可能得到近水平法线，需要在棱边内侧确认顶面支撑。
        /// 在棱边内侧向下发射短射线，确认命中刚体是否提供可站立顶面。
        bool isTreadEdge(PhysicsScene& scene, const PhysicsHitInfo& edge)
        {
            if (edge.hit_normal.z <= 0.f || edge.hit_normal.z >= kMinimumGroundNormalZ)
            {
                return false;
            }
            Vector3 inward(-edge.hit_normal.x, -edge.hit_normal.y, 0.f);
            const Vector3 origin = edge.hit_position + inward.normalisedCopy() * kContactOffset +
                                   Vector3::UNIT_Z * (2.f * kContactOffset);
            std::vector<PhysicsHitInfo> hits;
            return scene.raycast(origin, Vector3::NEGATIVE_UNIT_Z, 4.f * kContactOffset, hits) &&
                   hits.front().body_id == edge.body_id && hits.front().hit_normal.z >= kMinimumGroundNormalZ;
        }

        /// 依次检查上方净空、前方通路和下方踏面，成功时提交跨步位置。
        bool tryStepUp(PhysicsScene& scene, const RigidBodyShape& capsule, const Vector3& direction,
                       float distance, Vector3& position)
        {
            // 抬升、前进和下落三段都扫描完整胶囊；只有找到可达踏面后才提交候选位置。
            float lift = kMaxStepHeight + kContactOffset;
            PhysicsHitInfo hit;
            if (findBlockingHit(scene, capsule, position, Vector3::UNIT_Z, lift, hit))
            {
                lift = hit.hit_distance - kContactOffset;
                if (lift <= kContactOffset)
                {
                    return false;
                }
            }
            const Vector3 raised = position + Vector3::UNIT_Z * lift;
            if (findBlockingHit(scene, capsule, raised, direction, distance + kContactOffset, hit))
            {
                return false;
            }
            const Vector3 ahead = raised + direction * distance;
            if (!findBlockingHit(scene, capsule, ahead, Vector3::NEGATIVE_UNIT_Z, lift + kContactOffset, hit))
            {
                return false;
            }
            if (hit.hit_position.z > position.z + lift ||
                (hit.hit_normal.z < kMinimumGroundNormalZ && !isTreadEdge(scene, hit)))
            {
                return false;
            }
            position = ahead - Vector3::UNIT_Z * std::max(hit.hit_distance - kContactOffset, 0.f);
            return true;
        }
    } // namespace

    /// 在指定物理场景中分阶段处理竖直移动、水平滑动、跨步和地面吸附。
    Vector3 CharacterController::move(PhysicsScene& scene, const Vector3& current_position, const Vector3& displacement)
    {
        Vector3 position = current_position;
        const bool walking_on_ground = m_is_grounded && displacement.z <= 0.f;
        m_is_grounded    = false;
        m_hit_ceiling    = false;

        // 先处理竖直位移，后续墙面碰撞不能取消已经完成的上升或下落。
        if (std::abs(displacement.z) > 0.00001f)
        {
            const Vector3  direction = displacement.z > 0.f ? Vector3::UNIT_Z : Vector3::NEGATIVE_UNIT_Z;
            const float    distance  = std::abs(displacement.z);
            PhysicsHitInfo hit;
            if (findBlockingHit(scene, m_rigidbody_shape, position, direction, distance + kContactOffset, hit))
            {
                const float travel = std::clamp(hit.hit_distance - kContactOffset, 0.f, distance);
                position += direction * travel;
                m_is_grounded = displacement.z < 0.f && hit.hit_normal.z >= kMinimumGroundNormalZ;
                m_hit_ceiling = displacement.z > 0.f;
            }
            else
            {
                position.z += displacement.z;
            }
        }

        // 把剩余水平位移投影到墙面切向，并在转角处继续扫描。
        Vector3 remaining(displacement.x, displacement.y, 0.f);
        for (int iteration = 0; iteration < 3; ++iteration)
        {
            const float distance = remaining.length();
            if (distance < 0.00001f)
            {
                break;
            }
            const Vector3  direction = remaining / distance;
            PhysicsHitInfo hit;
            if (!findBlockingHit(scene, m_rigidbody_shape, position, direction, distance + kContactOffset, hit))
            {
                position += remaining;
                break;
            }
            if (walking_on_ground && iteration == 0 && hit.hit_normal.z >= 0.f &&
                tryStepUp(scene, m_rigidbody_shape, direction, distance, position))
            {
                break;
            }
            const float travel = std::clamp(hit.hit_distance - kContactOffset, 0.f, distance);
            position += direction * travel;
            remaining -= direction * travel;
            Vector3 slide_normal = hit.hit_normal;
            if (walking_on_ground && slide_normal.z < kMinimumGroundNormalZ)
            {
                // 跨步失败后，陡面只参与水平滑动，不能继续把胶囊向上顶。
                slide_normal.z = 0.f;
                slide_normal.normalise();
            }
            remaining -= slide_normal * std::min(remaining.dotProduct(slide_normal), 0.f);
        }

        // 在最终水平位置探测支撑，使角色走出平台后立即进入下落。
        if (displacement.z <= 0.f)
        {
            // 仅对上一帧已接地的移动执行下台阶吸附；腾空角色保留短落地探测。
            const float probe_distance = walking_on_ground ? kMaxStepHeight : kGroundProbeDistance;
            PhysicsHitInfo ground;
            m_is_grounded = findBlockingHit(scene,
                                            m_rigidbody_shape,
                                            position,
                                            Vector3::NEGATIVE_UNIT_Z,
                                            probe_distance + kContactOffset,
                                            ground) &&
                            (ground.hit_normal.z >= kMinimumGroundNormalZ ||
                             (walking_on_ground && isTreadEdge(scene, ground)));
            if (m_is_grounded)
            {
                position.z -= std::max(ground.hit_distance - kContactOffset, 0.f);
            }
        }
        return position;
    }

    /// 返回上一次移动结束时胶囊是否获得可站立支撑。
    bool CharacterController::isGrounded() const { return m_is_grounded; }

    /// 返回上一次向上移动是否碰到天花板。
    bool CharacterController::hitCeiling() const { return m_hit_ceiling; }
} // namespace Piccolo
