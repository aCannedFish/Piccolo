#pragma once
#include "runtime/core/meta/reflection/reflection.h"

#include "runtime/core/color/color.h"
#include "runtime/core/math/vector3.h"

#include "runtime/resource/res_type/data/camera_config.h"
#include "runtime/resource/res_type/data/vignette_settings.h"

namespace Piccolo
{
    REFLECTION_TYPE(SkyBoxIrradianceMap)
    /// 保存天空盒漫反射辐照度立方体六个面的纹理路径。
    CLASS(SkyBoxIrradianceMap, Fields)
    {
        REFLECTION_BODY(SkyBoxIrradianceMap);

    public:
        /// 负 X 面纹理路径。
        std::string m_negative_x_map;
        /// 正 X 面纹理路径。
        std::string m_positive_x_map;
        /// 负 Y 面纹理路径。
        std::string m_negative_y_map;
        /// 正 Y 面纹理路径。
        std::string m_positive_y_map;
        /// 负 Z 面纹理路径。
        std::string m_negative_z_map;
        /// 正 Z 面纹理路径。
        std::string m_positive_z_map;
    };

    REFLECTION_TYPE(SkyBoxSpecularMap)
    /// 保存天空盒预过滤镜面反射立方体六个面的纹理路径。
    CLASS(SkyBoxSpecularMap, Fields)
    {
        REFLECTION_BODY(SkyBoxSpecularMap);

    public:
        /// 负 X 面纹理路径。
        std::string m_negative_x_map;
        /// 正 X 面纹理路径。
        std::string m_positive_x_map;
        /// 负 Y 面纹理路径。
        std::string m_negative_y_map;
        /// 正 Y 面纹理路径。
        std::string m_positive_y_map;
        /// 负 Z 面纹理路径。
        std::string m_negative_z_map;
        /// 正 Z 面纹理路径。
        std::string m_positive_z_map;
    };

    REFLECTION_TYPE(DirectionalLight)
    /// 保存全局方向光的世界方向和辐射颜色。
    CLASS(DirectionalLight, Fields)
    {
        REFLECTION_BODY(DirectionalLight);

    public:
        /// 保存当前对象使用的方向。
        Vector3 m_direction;
        /// 方向光颜色及强度。
        Color   m_color;
    };

    REFLECTION_TYPE(GlobalRenderingRes)
    /// 汇总关卡共享的天空盒、后处理、光照和相机配置。
    CLASS(GlobalRenderingRes, Fields)
    {
        REFLECTION_BODY(GlobalRenderingRes);

    public:
        /// 控制主相机是否执行 FXAA Pass。
        bool                m_enable_fxaa {false};
        /// 暗角后处理参数。
        VignetteSettings m_vignette;
        /// 漫反射 IBL 立方体纹理路径。
        SkyBoxIrradianceMap m_skybox_irradiance_map;
        /// 镜面反射 IBL 立方体纹理路径。
        SkyBoxSpecularMap   m_skybox_specular_map;
        /// BRDF 积分查找表路径。
        std::string         m_brdf_map;
        /// Color Grading LUT 路径。
        std::string         m_color_grading_map;

        /// 没有天空盒纹理时使用的天空颜色。
        Color            m_sky_color;
        /// 场景基础环境光。
        Color            m_ambient_light;
        /// 默认主相机位置、视锥和投影配置。
        CameraConfig     m_camera_config;
        /// 场景主方向光配置。
        DirectionalLight m_directional_light;
    };
} // namespace Piccolo
