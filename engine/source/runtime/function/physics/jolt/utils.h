#pragma once

#include "core/base/macro.h"
#include "core/math/matrix4.h"
#include "core/math/quaternion.h"
#include "core/math/vector3.h"

#include "Jolt/Jolt.h"

#include "Jolt/Physics/Collision/BroadPhase/BroadPhaseLayer.h"

namespace JPH
{
    /// 封装 Shape 类型相关的数据和操作。
    class Shape;
}

namespace Piccolo
{
    /// 封装 RigidBodyShape 类型相关的数据和操作。
    class RigidBodyShape;

    namespace Layers
    {
        static constexpr uint8_t UNUSED1 = 0; // 4 unused values so that broadphase layers values don't match with
                                              // object layer values (for testing purposes)
        /// 保存当前对象使用的UNUSED2 数据。
        static constexpr uint8_t UNUSED2    = 1;
        /// 保存当前对象使用的UNUSED3 数据。
        static constexpr uint8_t UNUSED3    = 2;
        /// 保存当前对象使用的UNUSED4 数据。
        static constexpr uint8_t UNUSED4    = 3;
        /// 保存当前对象使用的移动状态。
        static constexpr uint8_t NON_MOVING = 4;
        /// 保存当前对象使用的移动状态。
        static constexpr uint8_t MOVING     = 5;
        static constexpr uint8_t DEBRIS     = 6; // Example: Debris collides only with NON_MOVING
        static constexpr uint8_t SENSOR     = 7; // Sensors only collide with MOVING objects
        /// 保存当前对象使用的图层数。
        static constexpr uint8_t NUM_LAYERS = 8;
    }; // namespace Layers

    /// Broadphase layers
    namespace BroadPhaseLayers
    {
        static constexpr JPH::BroadPhaseLayer NON_MOVING(0);
        static constexpr JPH::BroadPhaseLayer MOVING(1);
        static constexpr JPH::BroadPhaseLayer DEBRIS(2);
        static constexpr JPH::BroadPhaseLayer SENSOR(3);
        static constexpr JPH::BroadPhaseLayer UNUSED(4);
        static constexpr uint32_t             NUM_LAYERS(5);
    }; // namespace BroadPhaseLayers

    /// BroadPhaseLayerInterface implementation
    /// 封装 BPLayerInterfaceImpl 类型相关的数据和操作。
    class BPLayerInterfaceImpl final : public JPH::BroadPhaseLayerInterface
    {
    public:
        /// 构造 BPLayerInterfaceImpl 实例所需的状态。
        BPLayerInterfaceImpl();

        /// 返回num_broad_phase_layers 数据。
        uint32_t GetNumBroadPhaseLayers() const override { return BroadPhaseLayers::NUM_LAYERS; }

        /// 返回broad_phase_layer 数据。
        JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer inLayer) const override
        {
            ASSERT(inLayer < Layers::NUM_LAYERS);
            return m_object_to_broad_phase[inLayer];
        }

#if defined(JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
        /// 返回broad_phase_layer_name 数据。
        const char* GetBroadPhaseLayerName(JPH::BroadPhaseLayer inLayer) const override;
#endif // JPH_EXTERNAL_PROFILE || JPH_PROFILE_ENABLED

    private:
        /// 保存当前对象使用的对象宽相位。
        JPH::BroadPhaseLayer m_object_to_broad_phase[Layers::NUM_LAYERS];
    };

    /// Function that determines if two object layers can collide
    /// 按对象碰撞层判断两个刚体是否允许接触。
    bool ObjectCanCollide(JPH::ObjectLayer inObject1, JPH::ObjectLayer inObject2);

    /// Function that determines if two broadphase layers can collide
    /// 按对象层和宽相位层过滤碰撞候选。
    bool BroadPhaseCanCollide(JPH::ObjectLayer inLayer1, JPH::BroadPhaseLayer inLayer2);

    /// 转换vec3 数据。
    inline JPH::Vec3 toVec3(Vector3 v) { return {v.x, v.y, v.z}; }
    /// 转换vec3 数据。
    inline Vector3   toVec3(JPH::Vec3 v) { return {v.GetX(), v.GetY(), v.GetZ()}; }

    /// 转换vec4 数据。
    inline JPH::Vec4 toVec4(Vector4 v) { return {v.x, v.y, v.z, v.w}; }
    /// 转换vec4 数据。
    inline Vector4   toVec4(JPH::Vec4 v) { return {v.GetX(), v.GetY(), v.GetZ(), v.GetW()}; }

    /// 转换quat 数据。
    inline JPH::Quat  toQuat(Quaternion q) { return {q.x, q.y, q.z, q.w}; }
    /// 转换quat 数据。
    inline Quaternion toQuat(JPH::Quat q) { return {q.GetW(), q.GetX(), q.GetY(), q.GetZ()}; }

    /// 转换mat44 数据。
    JPH::Mat44 toMat44(const Matrix4x4& m);

    /// 转换mat44 数据。
    Matrix4x4 toMat44(const JPH::Mat44& m);

    /// 转换shape 数据。
    JPH::Shape* toShape(const RigidBodyShape& shape, const Vector3& scale);

} // namespace Piccolo