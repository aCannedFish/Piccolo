#include "runtime/function/render/render_swap_context.h"

#include <utility>

namespace Piccolo
{
    /// 添加当前对象。
    void GameObjectResourceDesc::add(GameObjectDesc& desc) { m_game_object_descs.push_back(desc); }

    /// 检查empty 数据。
    bool GameObjectResourceDesc::isEmpty() const { return m_game_object_descs.empty(); }

    /// 返回对象。
    GameObjectDesc& GameObjectResourceDesc::getNextProcessObject() { return m_game_object_descs.front(); }

    /// 执行 pop 对应的处理流程。
    void GameObjectResourceDesc::pop() { m_game_object_descs.pop_front(); }

    /// 添加当前对象。
    void ParticleSubmitRequest::add(ParticleEmitterDesc& desc) { m_emitter_descs.push_back(desc); }

    /// 返回emitter_count 数据。
    unsigned int ParticleSubmitRequest::getEmitterCount() const { return m_emitter_descs.size(); }

    /// 返回emitter_desc 数据。
    const ParticleEmitterDesc& ParticleSubmitRequest::getEmitterDesc(unsigned int index)
    {
        return m_emitter_descs[index];
    }

    /// 添加当前对象。
    void EmitterTransformRequest::add(ParticleEmitterTransformDesc& desc) { m_transform_descs.push_back(desc); }

    /// 返回emitter_count 数据。
    unsigned int EmitterTransformRequest::getEmitterCount() const { return m_transform_descs.size(); }

    /// 返回变换。
    const ParticleEmitterTransformDesc& EmitterTransformRequest::getNextEmitterTransformDesc(unsigned int index)
    {
        return m_transform_descs[index];
    }

    /// 返回logic_swap_data 数据。
    RenderSwapData& RenderSwapContext::getLogicSwapData() { return m_swap_data[m_logic_swap_data_index]; }

    /// 返回渲染。
    RenderSwapData& RenderSwapContext::getRenderSwapData() { return m_swap_data[m_render_swap_data_index]; }

    /// 执行 swapLogicRenderData 对应的处理流程。
    void RenderSwapContext::swapLogicRenderData()
    {
        if (isReadyToSwap())
        {
            swap();
        }
    }

    /// 检查ready_to_swap 数据。
    bool RenderSwapContext::isReadyToSwap() const
    {
        return !(m_swap_data[m_render_swap_data_index].m_level_resource_desc.has_value() ||
                 m_swap_data[m_render_swap_data_index].m_game_object_resource_desc.has_value() ||
                 m_swap_data[m_render_swap_data_index].m_game_object_to_delete.has_value() ||
                 m_swap_data[m_render_swap_data_index].m_camera_swap_data.has_value() ||
                 m_swap_data[m_render_swap_data_index].m_particle_submit_request.has_value() ||
                 m_swap_data[m_render_swap_data_index].m_emitter_tick_request.has_value() ||
                 m_swap_data[m_render_swap_data_index].m_emitter_transform_request.has_value());
    }

    /// 重置关卡。
    void RenderSwapContext::resetLevelRsourceSwapData()
    {
        m_swap_data[m_render_swap_data_index].m_level_resource_desc.reset();
    }

    /// 重置对象资源。
    void RenderSwapContext::resetGameObjectResourceSwapData()
    {
        m_swap_data[m_render_swap_data_index].m_game_object_resource_desc.reset();
    }

    /// 重置对象。
    void RenderSwapContext::resetGameObjectToDelete()
    {
        m_swap_data[m_render_swap_data_index].m_game_object_to_delete.reset();
    }

    /// 重置partilce_batch_swap_data 数据。
    void RenderSwapContext::resetPartilceBatchSwapData()
    {
        m_swap_data[m_render_swap_data_index].m_particle_submit_request.reset();
    }

    /// 重置相机。
    void RenderSwapContext::resetCameraSwapData() { m_swap_data[m_render_swap_data_index].m_camera_swap_data.reset(); }

    /// 重置emitter_tick_swap_data 数据。
    void RenderSwapContext::resetEmitterTickSwapData()
    {
        m_swap_data[m_render_swap_data_index].m_emitter_tick_request.reset();
    }

    /// 重置变换。
    void RenderSwapContext::resetEmitterTransformSwapData()
    {
        m_swap_data[m_render_swap_data_index].m_emitter_transform_request.reset();
    }

    /// 执行 swap 对应的处理流程。
    void RenderSwapContext::swap()
    {
        resetLevelRsourceSwapData();
        resetGameObjectResourceSwapData();
        resetGameObjectToDelete();
        resetCameraSwapData();
        resetEmitterTickSwapData();
        resetEmitterTransformSwapData();
        resetPartilceBatchSwapData();
        std::swap(m_logic_swap_data_index, m_render_swap_data_index);
    }

    /// 添加对象。
    void RenderSwapData::addDirtyGameObject(GameObjectDesc&& desc)
    {
        if (m_game_object_resource_desc.has_value())
        {
            m_game_object_resource_desc->add(desc);
        }
        else
        {
            GameObjectResourceDesc go_descs;
            go_descs.add(desc);
            m_game_object_resource_desc = go_descs;
        }
    }

    /// 添加对象。
    void RenderSwapData::addDeleteGameObject(GameObjectDesc&& desc)
    {
        if (m_game_object_to_delete.has_value())
        {
            m_game_object_to_delete->add(desc);
        }
        else
        {
            GameObjectResourceDesc go_descs;
            go_descs.add(desc);
            m_game_object_to_delete = go_descs;
        }
    }

    /// 添加粒子。
    void RenderSwapData::addNewParticleEmitter(ParticleEmitterDesc& desc)
    {
        if (m_particle_submit_request.has_value())
        {
            m_particle_submit_request->add(desc);
        }
        else
        {
            ParticleSubmitRequest request;
            request.add(desc);
            m_particle_submit_request = request;
        }
    }

    /// 添加粒子。
    void RenderSwapData::addTickParticleEmitter(ParticleEmitterID id)
    {
        if (m_emitter_tick_request.has_value())
        {
            m_emitter_tick_request->m_emitter_indices.push_back(id);
        }
        else
        {
            EmitterTickRequest request;
            request.m_emitter_indices.push_back(id);
            m_emitter_tick_request = request;
        }
    }

    /// 更新粒子变换。
    void RenderSwapData::updateParticleTransform(ParticleEmitterTransformDesc& desc)
    {
        if (m_emitter_transform_request.has_value())
        {
            m_emitter_transform_request->add(desc);
        }
        else
        {
            EmitterTransformRequest request;
            request.add(desc);
            m_emitter_transform_request = request;
        }
    }
} // namespace Piccolo
