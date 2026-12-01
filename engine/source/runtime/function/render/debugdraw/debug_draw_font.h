#pragma once

#include <stdexcept>
#include <vector>
#include "runtime/function/global/global_context.h"
#include "runtime/resource/config_manager/config_manager.h"
#include "runtime/function/render/render_system.h"
#include "runtime/function/render/interface/rhi.h"

namespace Piccolo
{
    
    /// 封装 DebugDrawFont 类型相关的数据和操作。
    class DebugDrawFont
    {
    public:
        /// 返回纹理。
        void getCharacterTextureRect(const unsigned char character, float &x1, float &y1, float &x2, float &y2);
        /// 返回图像。
        RHIImageView* getImageView() const;
        /// 初始化当前对象所需的运行时状态。
        void inialize();
        /// 销毁当前对象。
        void destroy();
        
    private:
        /// 保存当前对象使用的范围。
        const unsigned char m_range_l = 32, m_range_r = 126;
        /// 保存当前对象使用的角色宽度。
        const int m_singleCharacterWidth = 32;
        /// 保存当前对象使用的角色高度。
        const int m_singleCharacterHeight = 64;
        /// 保存当前对象使用的角色行号。
        const int m_numOfCharacterInOneLine = 16;
        const int m_numOfCharacter = (m_range_r - m_range_l + 1);
        /// 持有角色行号的引用或句柄。
        const int m_bitmap_w = m_singleCharacterWidth * m_numOfCharacterInOneLine;
        const int m_bitmap_h = m_singleCharacterHeight * ((m_numOfCharacter + m_numOfCharacterInOneLine - 1) / m_numOfCharacterInOneLine);

        /// 持有图像的引用或句柄。
        RHIImage*        m_font_image = nullptr;
        /// 持有图像图像视图的引用或句柄。
        RHIImageView*    m_font_imageView = nullptr;
        /// 持有图像内存的引用或句柄。
        RHIDeviceMemory* m_font_imageMemory = nullptr;
        /// 保存内存分配。
        VmaAllocation    m_allocation;

        /// 加载font 数据。
        void loadFont();

    };
}