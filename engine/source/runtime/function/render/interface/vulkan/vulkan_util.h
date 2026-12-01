#pragma once

#include "runtime/function/render/interface/rhi.h"

#include <vk_mem_alloc.h>
#include <vulkan/vulkan.h>

#include <array>
#include <unordered_map>
#include <vector>

namespace Piccolo
{
    /// 封装 VulkanUtil 类型相关的数据和操作。
    class VulkanUtil
    {
    public:
        static uint32_t
        /// 查找内存类型。
        findMemoryType(VkPhysicalDevice physical_device, uint32_t type_filter, VkMemoryPropertyFlags properties_flag);
        /// 创建着色器。
        static VkShaderModule createShaderModule(VkDevice device, const std::vector<unsigned char>& shader_code);
        /// 创建缓冲区。
        static void           createBuffer(VkPhysicalDevice      physical_device,
                                           VkDevice              device,
                                           VkDeviceSize          size,
                                           VkBufferUsageFlags    usage,
                                           VkMemoryPropertyFlags properties,
                                           VkBuffer&             buffer,
                                           VkDeviceMemory&       buffer_memory);
        /// 创建缓冲区。
        static void           createBufferAndInitialize(VkDevice              device,
                                                        VkPhysicalDevice      physicalDevice,
                                                        VkBufferUsageFlags    usageFlags,
                                                        VkMemoryPropertyFlags memoryPropertyFlags,
                                                        VkBuffer*             buffer,
                                                        VkDeviceMemory*       memory,
                                                        VkDeviceSize          size,
                                                        void*                 data     = nullptr,
                                                        int                   datasize = 0);
        /// 复制缓冲区。
        static void           copyBuffer(RHI*         rhi,
                                         VkBuffer     srcBuffer,
                                         VkBuffer     dstBuffer,
                                         VkDeviceSize srcOffset,
                                         VkDeviceSize dstOffset,
                                         VkDeviceSize size);
        /// 创建图像。
        static void           createImage(VkPhysicalDevice      physical_device,
                                          VkDevice              device,
                                          uint32_t              image_width,
                                          uint32_t              image_height,
                                          VkFormat              format,
                                          VkImageTiling         image_tiling,
                                          VkImageUsageFlags     image_usage_flags,
                                          VkMemoryPropertyFlags memory_property_flags,
                                          VkImage&              image,
                                          VkDeviceMemory&       memory,
                                          VkImageCreateFlags    image_create_flags,
                                          uint32_t              array_layers,
                                          uint32_t              miplevels);
        /// 创建图像。
        static VkImageView    createImageView(VkDevice           device,
                                              VkImage&           image,
                                              VkFormat           format,
                                              VkImageAspectFlags image_aspect_flags,
                                              VkImageViewType    view_type,
                                              uint32_t           layout_count,
                                              uint32_t           miplevels);
        /// 创建全局图像。
        static void           createGlobalImage(RHI*               rhi,
                                                VkImage&           image,
                                                VkImageView&       image_view,
                                                VmaAllocation&     image_allocation,
                                                uint32_t           texture_image_width,
                                                uint32_t           texture_image_height,
                                                void*              texture_image_pixels,
                                                RHIFormat texture_image_format,
                                                uint32_t           miplevels = 0);
        /// 创建映射表。
        static void           createCubeMap(RHI*                 rhi,
                                            VkImage&             image,
                                            VkImageView&         image_view,
                                            VmaAllocation&       image_allocation,
                                            uint32_t             texture_image_width,
                                            uint32_t             texture_image_height,
                                            std::array<void*, 6> texture_image_pixels,
                                            RHIFormat   texture_image_format,
                                            uint32_t             miplevels);
        /// 生成纹理。
        static void           generateTextureMipMaps(RHI*     rhi,
                                                     VkImage  image,
                                                     VkFormat image_format,
                                                     uint32_t texture_width,
                                                     uint32_t texture_height,
                                                     uint32_t layers,
                                                     uint32_t miplevels);
        /// 执行 transitionImageLayout 对应的处理流程。
        static void           transitionImageLayout(RHI*               rhi,
                                                    VkImage            image,
                                                    VkImageLayout      old_layout,
                                                    VkImageLayout      new_layout,
                                                    uint32_t           layer_count,
                                                    uint32_t           miplevels,
                                                    VkImageAspectFlags aspect_mask_bits);
        /// 复制缓冲区图像。
        static void           copyBufferToImage(RHI*     rhi,
                                                VkBuffer buffer,
                                                VkImage  image,
                                                uint32_t width,
                                                uint32_t height,
                                                uint32_t layer_count);
        /// 执行 genMipmappedImage 对应的处理流程。
        static void genMipmappedImage(RHI* rhi, VkImage image, uint32_t width, uint32_t height, uint32_t mip_levels);

        static VkSampler
        /// 返回or_create_mipmap_sampler 数据。
        getOrCreateMipmapSampler(VkPhysicalDevice physical_device, VkDevice device, uint32_t width, uint32_t height);
        /// 销毁mipmapped_sampler 数据。
        static void      destroyMipmappedSampler(VkDevice device);
        /// 返回or_create_nearest_sampler 数据。
        static VkSampler getOrCreateNearestSampler(VkPhysicalDevice physical_device, VkDevice device);
        /// 返回or_create_linear_sampler 数据。
        static VkSampler getOrCreateLinearSampler(VkPhysicalDevice physical_device, VkDevice device);
        /// 销毁nearest_sampler 数据。
        static void      destroyNearestSampler(VkDevice device);
        /// 销毁linear_sampler 数据。
        static void      destroyLinearSampler(VkDevice device);

    private:
        /// 保存当前流程维护的映射表集合。
        static std::unordered_map<uint32_t, VkSampler> m_mipmap_sampler_map;
        /// 保存当前对象使用的m_nearest_sampler 数据。
        static VkSampler                               m_nearest_sampler;
        /// 保存当前对象使用的m_linear_sampler 数据。
        static VkSampler                               m_linear_sampler;
    };
} // namespace Piccolo
