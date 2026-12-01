#pragma once
#include "runtime/core/meta/reflection/reflection.h"

namespace Piccolo
{
    REFLECTION_TYPE(MaterialRes)
    /// 保存材质所需的配置与运行数据。
    CLASS(MaterialRes, Fields)
    {
        REFLECTION_BODY(MaterialRes);

    public:
        /// 保存当前对象使用的纹理文件。
        std::string m_base_colour_texture_file;
        /// 保存当前对象使用的纹理文件。
        std::string m_metallic_roughness_texture_file;
        /// 保存当前对象使用的法线纹理文件。
        std::string m_normal_texture_file;
        /// 保存当前对象使用的纹理文件。
        std::string m_occlusion_texture_file;
        /// 保存当前对象使用的纹理文件。
        std::string m_emissive_texture_file;
    };
} // namespace Piccolo