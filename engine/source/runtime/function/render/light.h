#pragma once

#include "runtime/core/math/vector3.h"

#include "runtime/function/render/render_type.h"

#include <vector>

namespace Piccolo
{
    /// 封装 PointLight 类型相关的数据和操作。
    struct PointLight
    {
        /// 保存位置。
        Vector3 m_position;
        // radiant flux in W
        /// 保存光通量。
        Vector3 m_flux;

        // calculate an appropriate radius for light culling
        // a windowing function in the shader will perform a smooth transition to zero
        // this is not physically based and usually artist controlled
        /// 计算radius 数据。
        float calculateRadius() const
        {
            // radius = where attenuation would lead to an intensity of 1W/m^2
            const float INTENSITY_CUTOFF    = 1.0f;
            const float ATTENTUATION_CUTOFF = 0.05f;
            Vector3     intensity           = m_flux / (4.0f * Math_PI);
            float       maxIntensity        = Vector3::getMaxElement(intensity);
            float       attenuation = Math::max(INTENSITY_CUTOFF, ATTENTUATION_CUTOFF * maxIntensity) / maxIntensity;
            return 1.0f / sqrtf(attenuation);
        }
    };

    /// 封装 AmbientLight 类型相关的数据和操作。
    struct AmbientLight
    {
        /// 保存辐照度。
        Vector3 m_irradiance;
    };

    /// 封装 PDirectionalLight 类型相关的数据和操作。
    struct PDirectionalLight
    {
        /// 保存方向。
        Vector3 m_direction;
        /// 保存颜色。
        Vector3 m_color;
    };

    /// 封装 LightList 类型相关的数据和操作。
    struct LightList
    {
        // vertex buffers seem to be aligned to 16 bytes
        /// 封装 PointLightVertex 类型相关的数据和操作。
        struct PointLightVertex
        {
            /// 保存位置。
            Vector3 m_position;
            /// 保存对齐填充。
            float   m_padding;
            // radiant intensity in W/sr
            // can be calculated from radiant flux
            /// 保存强度。
            Vector3 m_intensity;
            /// 保存半径。
            float   m_radius;
        };
    };

    /// 封装 PointLightList 类型相关的数据和操作。
    class PointLightList : public LightList
    {
    public:
        /// 初始化对象或测试夹具的默认状态。
        void init() {}
        /// 关闭当前对象。
        void shutdown() {}

        // upload changes to GPU
        /// 更新当前对象。
        void update() {}

        /// 保存光源列表集合。
        std::vector<PointLight> m_lights;

        /// 持有缓冲区的引用或句柄。
        std::shared_ptr<BufferData> m_buffer;
    };

} // namespace Piccolo