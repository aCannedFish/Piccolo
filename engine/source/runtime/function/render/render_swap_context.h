#pragma once

#include "runtime/function/particle/emitter_id_allocator.h"
#include "runtime/function/particle/particle_desc.h"
#include "runtime/function/render/render_camera.h"
#include "runtime/function/render/render_object.h"

#include "runtime/resource/res_type/global/global_particle.h"
#include "runtime/resource/res_type/global/global_rendering.h"

#include <cstdint>
#include <deque>
#include <optional>
#include <string>

namespace Piccolo
{
    /// 保存关卡所需的配置与运行数据。
    struct LevelIBLResourceDesc
    {
        /// 保存当前对象使用的映射表。
        SkyBoxIrradianceMap m_skybox_irradiance_map;
        /// 保存当前对象使用的映射表。
        SkyBoxSpecularMap   m_skybox_specular_map;
        /// 保存当前对象使用的映射表。
        std::string         m_brdf_map;
    };

    /// 保存关卡资源所需的配置与运行数据。
    struct LevelColorGradingResourceDesc
    {
        /// 保存当前对象使用的映射表。
        std::string m_color_grading_map;
    };

    /// 保存关卡资源所需的配置与运行数据。
    struct LevelResourceDesc
    {
        /// 保存当前对象使用的资源。
        LevelIBLResourceDesc          m_ibl_resource_desc;
        /// 保存当前对象使用的资源。
        LevelColorGradingResourceDesc m_color_grading_resource_desc;
    };

    /// 保存相机所需的配置与运行数据。
    struct CameraSwapData
    {
        /// 保存当前对象使用的m_fov_x 数据。
        std::optional<float>            m_fov_x;
        /// 保存当前对象使用的相机类型。
        std::optional<RenderCameraType> m_camera_type;
        /// 保存当前对象使用的m_view_matrix 数据。
        std::optional<Matrix4x4>        m_view_matrix;
    };

    /// 保存对象资源所需的配置与运行数据。
    struct GameObjectResourceDesc
    {
        /// 保存当前对象使用的对象。
        std::deque<GameObjectDesc> m_game_object_descs;

        /// 添加当前对象。
        void add(GameObjectDesc& desc);
        /// 执行 pop 对应的处理流程。
        void pop();

        /// 检查empty 数据。
        bool isEmpty() const;

        /// 返回对象。
        GameObjectDesc& getNextProcessObject();
    };

    /// 封装 ParticleSubmitRequest 类型相关的数据和操作。
    struct ParticleSubmitRequest
    {
        /// 保存当前流程维护的m_emitter_descs 数据集合。
        std::vector<ParticleEmitterDesc> m_emitter_descs;

        /// 添加当前对象。
        void add(ParticleEmitterDesc& desc);

        /// 返回emitter_count 数据。
        unsigned int getEmitterCount() const;

        /// 返回emitter_desc 数据。
        const ParticleEmitterDesc& getEmitterDesc(unsigned int index);
    };

    /// 封装 EmitterTickRequest 类型相关的数据和操作。
    struct EmitterTickRequest
    {
        /// 保存当前流程维护的m_emitter_indices 数据集合。
        std::vector<ParticleEmitterID> m_emitter_indices;
    };

    /// 封装 EmitterTransformRequest 类型相关的数据和操作。
    struct EmitterTransformRequest
    {
        /// 保存当前流程维护的变换集合。
        std::vector<ParticleEmitterTransformDesc> m_transform_descs;

        /// 添加当前对象。
        void add(ParticleEmitterTransformDesc& desc);

        /// 清理当前对象。
        void clear();

        /// 返回emitter_count 数据。
        unsigned int getEmitterCount() const;

        /// 返回变换。
        const ParticleEmitterTransformDesc& getNextEmitterTransformDesc(unsigned int index);
    };

    /// 保存渲染所需的配置与运行数据。
    struct RenderSwapData
    {
        /// 保存当前对象使用的关卡资源。
        std::optional<LevelResourceDesc>       m_level_resource_desc;
        /// 保存当前对象使用的对象资源。
        std::optional<GameObjectResourceDesc>  m_game_object_resource_desc;
        /// 保存当前对象使用的对象。
        std::optional<GameObjectResourceDesc>  m_game_object_to_delete;
        /// 保存当前对象使用的相机。
        std::optional<CameraSwapData>          m_camera_swap_data;
        /// 保存当前对象使用的粒子。
        std::optional<ParticleSubmitRequest>   m_particle_submit_request;
        /// 保存当前对象使用的m_emitter_tick_request 数据。
        std::optional<EmitterTickRequest>      m_emitter_tick_request;
        /// 保存当前对象使用的变换。
        std::optional<EmitterTransformRequest> m_emitter_transform_request;

        /// 添加对象。
        void addDirtyGameObject(GameObjectDesc&& desc);
        /// 添加对象。
        void addDeleteGameObject(GameObjectDesc&& desc);

        /// 添加粒子。
        void addNewParticleEmitter(ParticleEmitterDesc& desc);
        /// 添加粒子。
        void addTickParticleEmitter(ParticleEmitterID id);
        /// 更新粒子变换。
        void updateParticleTransform(ParticleEmitterTransformDesc& desc);
    };

    /// 列出类型可使用的离散取值。
    enum SwapDataType : uint8_t
    {
        LogicSwapDataType = 0,
        RenderSwapDataType,
        SwapDataTypeCount
    };

    /// 封装 RenderSwapContext 类型相关的数据和操作。
    class RenderSwapContext
    {
    public:
        /// 返回logic_swap_data 数据。
        RenderSwapData& getLogicSwapData();
        /// 返回渲染。
        RenderSwapData& getRenderSwapData();
        /// 执行 swapLogicRenderData 对应的处理流程。
        void            swapLogicRenderData();
        /// 重置关卡。
        void            resetLevelRsourceSwapData();
        /// 重置对象资源。
        void            resetGameObjectResourceSwapData();
        /// 重置对象。
        void            resetGameObjectToDelete();
        /// 重置相机。
        void            resetCameraSwapData();
        /// 重置partilce_batch_swap_data 数据。
        void            resetPartilceBatchSwapData();
        /// 重置emitter_tick_swap_data 数据。
        void            resetEmitterTickSwapData();
        /// 重置变换。
        void            resetEmitterTransformSwapData();

    private:
        /// 保存当前对象使用的索引。
        uint8_t        m_logic_swap_data_index {LogicSwapDataType};
        /// 保存当前对象使用的渲染索引。
        uint8_t        m_render_swap_data_index {RenderSwapDataType};
        RenderSwapData m_swap_data[SwapDataTypeCount];

        /// 检查ready_to_swap 数据。
        bool isReadyToSwap() const;
        /// 执行 swap 对应的处理流程。
        void swap();
    };
} // namespace Piccolo
