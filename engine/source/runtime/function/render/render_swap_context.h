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
        /// 天空盒漫反射辐照度纹理路径。
        SkyBoxIrradianceMap m_skybox_irradiance_map;
        /// 天空盒预过滤镜面反射纹理路径。
        SkyBoxSpecularMap   m_skybox_specular_map;
        /// BRDF 积分 LUT 路径。
        std::string         m_brdf_map;
    };

    /// 保存关卡资源所需的配置与运行数据。
    struct LevelColorGradingResourceDesc
    {
        /// Color Grading LUT 路径。
        std::string m_color_grading_map;
    };

    /// 保存关卡资源所需的配置与运行数据。
    struct LevelResourceDesc
    {
        /// 本次关卡切换需要上传的 IBL 资源。
        LevelIBLResourceDesc          m_ibl_resource_desc;
        /// 本次关卡切换需要上传的调色资源。
        LevelColorGradingResourceDesc m_color_grading_resource_desc;
    };

    /// 保存相机所需的配置与运行数据。
    struct CameraSwapData
    {
        /// 可选水平视场角；没有值时保持当前配置。
        std::optional<float>            m_fov_x;
        /// 可选相机类型；没有值时保持当前类型。
        std::optional<RenderCameraType> m_camera_type;
        /// 可选视图矩阵；逻辑侧相机发生变化时写入。
        std::optional<Matrix4x4>        m_view_matrix;
    };

    /// 保存对象资源所需的配置与运行数据。
    struct GameObjectResourceDesc
    {
        /// 按提交顺序保存待创建或更新的游戏对象描述。
        std::deque<GameObjectDesc> m_game_object_descs;

        /// 添加当前对象。
        void add(GameObjectDesc& desc);
        /// 弹出当前对象。
        void pop();

        /// 检查empty 数据。
        bool isEmpty() const;

        /// 返回对象。
        GameObjectDesc& getNextProcessObject();
    };

    /// 封装 ParticleSubmitRequest 类型相关的数据和操作。
    struct ParticleSubmitRequest
    {
        /// 保存发射器集合。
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
        /// 保存发射器索引集合。
        std::vector<ParticleEmitterID> m_emitter_indices;
    };

    /// 封装 EmitterTransformRequest 类型相关的数据和操作。
    struct EmitterTransformRequest
    {
        /// 保存变换集合。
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
        /// 保存关卡资源。
        std::optional<LevelResourceDesc>       m_level_resource_desc;
        /// 保存对象资源。
        std::optional<GameObjectResourceDesc>  m_game_object_resource_desc;
        /// 保存对象。
        std::optional<GameObjectResourceDesc>  m_game_object_to_delete;
        /// 保存相机。
        std::optional<CameraSwapData>          m_camera_swap_data;
        /// 保存粒子。
        std::optional<ParticleSubmitRequest>   m_particle_submit_request;
        /// 保存发射器。
        std::optional<EmitterTickRequest>      m_emitter_tick_request;
        /// 保存变换。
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
        /// 返回逻辑系统当前写入的数据缓冲。
        RenderSwapData& getLogicSwapData();
        /// 返回渲染系统当前读取的数据缓冲。
        RenderSwapData& getRenderSwapData();
        /// 当渲染缓冲已消费完毕时交换逻辑与渲染索引。
        void            swapLogicRenderData();
        /// 重置关卡。
        void            resetLevelRsourceSwapData();
        /// 重置对象资源。
        void            resetGameObjectResourceSwapData();
        /// 重置对象。
        void            resetGameObjectToDelete();
        /// 重置相机。
        void            resetCameraSwapData();
        /// 清空本帧已消费的粒子发射请求。
        void            resetPartilceBatchSwapData();
        /// 清空本帧已消费的粒子更新请求。
        void            resetEmitterTickSwapData();
        /// 重置变换。
        void            resetEmitterTransformSwapData();

    private:
        /// 指向逻辑侧写入缓冲的索引。
        uint8_t        m_logic_swap_data_index {LogicSwapDataType};
        /// 指向渲染侧读取缓冲的索引。
        uint8_t        m_render_swap_data_index {RenderSwapDataType};
        /// 保存逻辑写入与渲染读取两份数据，索引在帧边界交换。
        RenderSwapData m_swap_data[SwapDataTypeCount];

        /// 检查渲染缓冲是否已消费完毕，可以安全交换。
        bool isReadyToSwap() const;
        /// 交换两个缓冲索引。
        void swap();
    };
} // namespace Piccolo
