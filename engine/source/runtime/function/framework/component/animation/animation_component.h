#pragma once

#include "runtime/function/animation/animation_fsm.h"
#include "runtime/function/animation/gait_profile.h"
#include "runtime/function/framework/component/component.h"
#include "runtime/resource/res_type/components/animation.h"

#include <map>
#include <optional>

namespace Piccolo
{
    /// 前置声明物理场景，足部锁定通过它查询左右脚下方的踏面高度。
    class PhysicsScene;

    // 推进动画片段并输出渲染使用的骨骼矩阵。
    REFLECTION_TYPE(AnimationComponent)
    /// 推进动画状态机，混合局部姿态，执行步态同步和足部 IK，并输出蒙皮矩阵。
    CLASS(AnimationComponent : public Component, WhiteListFields)
    {
        REFLECTION_BODY(AnimationComponent)

    public:
        /// 构造 AnimationComponent 实例所需的状态。
        AnimationComponent() = default;

        /// 加载骨架与动画资源，建立步态缓存并重置播放、过渡和锁脚状态。
        void postLoadResource(std::weak_ptr<GObject> parent_object) override;

        /// 从同一对象的 Motor 和 Transform 读取本帧运动结果，更新动画输出。
        void tick(float delta_time) override;

        // 显式运动参数让玩法组件和预览测试复用同一播放路径。
        /// 使用简化的速度与状态输入更新动画，供测试和预览调用。
        void updateAnimation(float delta_time, float speed_ratio, bool is_moving, bool is_jumping);
        /// 使用碰撞后的运动数据更新状态、步态、姿态过渡和足部约束。
        void updateAnimation(float delta_time, const LocomotionMotion& motion, const Transform* model = nullptr,
                             PhysicsScene* scene = nullptr);
        // 渲染和足部 IK 使用相同的模型朝向偏移。
        /// 把模型朝向和楼梯高度平滑偏移叠加到角色世界变换。
        Transform getMeshTransform(const Transform& actor) const;
        /// 返回动画状态机当前状态的稳定名称。
        const char* getAnimationStateName() const;

        /// 返回本帧生成的蒙皮矩阵数组。
        const AnimationResult& getResult() const;

        /// 返回组件持有的运行时骨架，供调试和测试读取。
        const Skeleton& getSkeleton() const;

    protected:
        META(Enable)
        /// 保存骨架路径、状态片段和动画输出资源。
        AnimationComponentRes m_animation_res;

        // 普通过渡继续推进源片段；被打断时从上一帧显示姿态开始，避免二次跳变。
        /// 保存一次跨状态姿态过渡的源动画或中断时截取的源姿态。
        struct PoseTransition
        {
            /// 过渡总时长，单位为秒。
            float duration {0.f};
            /// 当前已经过的过渡时间。
            float elapsed {0.f};
            /// 未中断过渡使用的上一动画状态和相位。
            BlendState outgoing;
            /// 标记上一状态的相位是否循环。
            bool looping {false};
            /// 保存上一状态各片段每秒推进的归一化相位。
            std::vector<float> phase_rates;
            /// 保存中断过渡时屏幕上实际显示的局部姿态。
            LocalPose snapshot;
        };
        // 每个状态可以引用多个具有不同触地相位的步态片段。
        /// 缓存机器人骨架中的骨盆和左右腿索引。
        BipedRig m_rig;
        /// 按状态名称保存各动画片段的步态采样数据。
        std::map<std::string, std::vector<GaitProfile>> m_profiles;
        /// 保存左右脚本帧的加权支撑强度。
        std::array<float, 2> m_contact {};
        // 接触锚点保存在世界空间，骨架姿态在模型空间中求值。
        /// 保存单只脚的世界空间锚点、淡入权重和支撑状态。
        struct FootLock
        {
            /// 脚趾进入支撑时记录的世界空间位置。
            Vector3 world_toe;
            /// IK 约束权重，用于平滑建立和释放锚点。
            float weight {0.f};
            /// 标记当前脚是否仍处于支撑区间。
            bool planted {false};
        };
        /// 左右脚的独立锁定状态。
        std::array<FootLock, 2> m_foot_locks {};
        /// 保存应用足部 IK 前的上一帧局部姿态，供中断过渡继续使用。
        LocalPose m_last_base_pose;
        /// 根据踏面查询和世界锚点求解左右腿 IK。
        void applyFootLocks(const Transform& model, float dt, bool airborne, PhysicsScene* scene);
        /// 平滑胶囊上下台阶造成的离散高度变化，仅影响显示模型。
        void updateGroundHeight(float height, const LocomotionMotion& motion, float dt);
        /// 保存上一帧胶囊高度，用于计算台阶高度变化。
        std::optional<float> m_last_actor_height;
        /// 显示模型相对胶囊的垂直平滑偏移。
        float m_mesh_height_offset {0.f};
        /// 显示模型相对角色输入坐标系的水平朝向偏移。
        float m_facing_yaw {0.f};
        /// 根据碰撞后的水平位移平滑调整显示模型朝向。
        void updateMeshFacing(const Transform& actor, const LocomotionMotion& motion, float dt);
        /// 标记是否已经产生可用于过渡的上一帧姿态。
        bool m_has_pose {false};
        /// 逐片段采样足部轨迹，并建立状态到步态缓存的映射。
        void buildGaitProfiles(const SkeletonData& definition);
        /// 按实际行进距离推进步态，并在切换时选择匹配的片段入口。
        void advanceGait(AnimationStateRes& state, const LocomotionMotion& motion, float delta_time,
                         float duration, bool entering);

        /// 保存当前进行中的跨状态姿态过渡。
        PoseTransition m_transition;
        /// 缓存上一帧的动画片段、权重和相位。
        BlendState m_previous_blend;
        /// 缓存上一帧各片段的相位推进速率。
        std::vector<float> m_previous_rates;
        /// 标记上一帧状态是否循环播放。
        bool m_previous_looping {false};

        /// 保存骨骼层级、当前局部姿态和最终模型空间姿态。
        Skeleton m_skeleton;
        /// 选择 idle、走跑、收步和跳跃状态。
        AnimationFSM m_animation_fsm;
        /// 当前状态已持续的秒数。
        float m_state_time {0.f};
        /// 当前状态的归一化播放或公共步态相位。
        float m_state_phase {0.f};
    };
} // namespace Piccolo
