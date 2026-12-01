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
        /// 执行 inialize 对应的处理流程。
        void inialize();
        /// 销毁当前对象。
        void destroy();
        
    private:
        const unsigned char m_range_l = 32, m_range_r = 126;
        const int m_singleCharacterWidth = 32;
        const int m_singleCharacterHeight = 64;
        const int m_numOfCharacterInOneLine = 16;
        const int m_numOfCharacter = (m_range_r - m_range_l + 1);
        /// 引用当前流程使用的m_numOfCharacterInOneLine 数据。
        const int m_bitmap_w = m_singleCharacterWidth * m_numOfCharacterInOneLine;
        const int m_bitmap_h = m_singleCharacterHeight * ((m_numOfCharacter + m_numOfCharacterInOneLine - 1) / m_numOfCharacterInOneLine);

        /// 引用当前流程使用的nullptr 数据。
        RHIImage*        m_font_image = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIImageView*    m_font_imageView = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIDeviceMemory* m_font_imageMemory = nullptr;
        /// 保存当前对象使用的m_allocation 数据。
        VmaAllocation    m_allocation;

        /// 加载font 数据。
        void loadFont();

    };
}