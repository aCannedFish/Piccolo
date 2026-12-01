#pragma once

#include "runtime/function/animation/skeleton.h"

#include <array>

namespace Piccolo
{
    // 接触识别、相位匹配和腿部 IK 使用的模型空间关节。
    /// 保存一条腿在骨架数组中的关节索引，供接触分析和双骨骼 IK 使用。
    struct LegBones
    {
        /// 大腿根部骨骼索引。
        int thigh {-1};
        /// 小腿骨骼索引。
        int calf {-1};
        /// 脚踝骨骼索引。
        int ankle {-1};
        /// 脚趾骨骼索引。
        int toe {-1};
    };

    /// 描述机器人骨架中的骨盆及左右腿关节链。
    struct BipedRig
    {
        /// 骨盆骨骼索引。
        int                     pelvis {-1};
        /// 左腿和右腿的关节索引，0 为左侧，1 为右侧。
        std::array<LegBones, 2> legs;
        /// 按固定骨骼名称解析索引，并验证大腿、小腿、脚踝的父子关系。
        bool                    resolve(const Skeleton& skeleton);
    };

    /// 保存动画某一采样帧中的骨盆、脚踝和脚趾模型空间位置。
    struct FootFrame
    {
        /// 骨盆在模型空间中的位置。
        Vector3                pelvis;
        /// 左右脚踝在模型空间中的位置。
        std::array<Vector3, 2> ankles;
        /// 左右脚趾在模型空间中的位置。
        std::array<Vector3, 2> toes;
        /// 标记左右脚在该帧是否处于支撑阶段。
        std::array<bool, 2>    planted {};
    };

    // 组件加载时从原始动画片段生成等间隔足部采样，运行时直接查询缓存。
    /// 缓存动画片段的足部轨迹、触地相位和估算步幅。
    struct GaitProfile
    {
        /// 按片段关键帧顺序保存足部测量结果。
        std::vector<FootFrame> frames;
        /// 左右脚开始支撑时的归一化片段相位。
        std::array<float, 2>   touchdown {};
        /// 根据支撑脚反向位移估算的完整步态周期行进距离。
        float                  cycle_distance {0.f};
        /// 标记片段是否包含可用的左右脚周期和步幅。
        bool                   has_cycle {false};

        /// 独立采样片段，生成足部轨迹并识别支撑区间。
        void             build(Skeleton& scratch, const BipedRig& rig, BlendStateWithClipData& clip, bool gait_cycle);
        /// 把公共步态相位映射到该片段的触地对齐相位。
        float            clipPhase(float gait_phase) const;
        /// 把片段相位反算为公共步态相位。
        float            gaitPhase(float clip_phase) const;
        /// 在允许的片段前段中查找最接近当前骨盆和双脚姿态的入口相位。
        float            closestEntry(const FootFrame& current, float last_phase) const;
        /// 返回最接近指定归一化相位的足部采样帧。
        const FootFrame& frameAt(float phase) const;
    };

    /// 从已更新的骨架中读取骨盆、脚踝和脚趾模型空间位置。
    FootFrame measureFeet(const Skeleton& skeleton, const BipedRig& rig);
} // namespace Piccolo
