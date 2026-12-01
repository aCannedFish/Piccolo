#pragma once

#include "runtime/function/render/render_type.h"
#include <optional>
namespace Piccolo
{
    /////////////////////////////////////////////////
    #define RHI_DELETE_PTR(x) delete x; x = nullptr;

    ////////////////////class////////////////////////
    /// 描述 RHIBuffer 对应的 RHI 对象、范围或创建参数。
    class RHIBuffer { };
    /// 描述 RHIBufferView 对应的 RHI 对象、范围或创建参数。
    class RHIBufferView { };
    /// 描述 RHICommandBuffer 对应的 RHI 对象、范围或创建参数。
    class RHICommandBuffer { };
    /// 描述 RHICommandPool 对应的 RHI 对象、范围或创建参数。
    class RHICommandPool { };
    /// 描述 RHIDescriptorPool 对应的 RHI 对象、范围或创建参数。
    class RHIDescriptorPool { };
    /// 描述 RHIDescriptorSet 对应的 RHI 对象、范围或创建参数。
    class RHIDescriptorSet { };
    /// 描述 RHIDescriptorSetLayout 对应的 RHI 对象、范围或创建参数。
    class RHIDescriptorSetLayout { };
    /// 描述 RHIDevice 对应的 RHI 对象、范围或创建参数。
    class RHIDevice { };
    /// 描述 RHIDeviceMemory 对应的 RHI 对象、范围或创建参数。
    class RHIDeviceMemory { };
    /// 描述 RHIEvent 对应的 RHI 对象、范围或创建参数。
    class RHIEvent { };
    /// 描述 RHIFence 对应的 RHI 对象、范围或创建参数。
    class RHIFence { };
    /// 描述 RHIFramebuffer 对应的 RHI 对象、范围或创建参数。
    class RHIFramebuffer { };
    /// 描述 RHIImage 对应的 RHI 对象、范围或创建参数。
    class RHIImage { };
    /// 描述 RHIImageView 对应的 RHI 对象、范围或创建参数。
    class RHIImageView { };
    /// 描述 RHIInstance 对应的 RHI 对象、范围或创建参数。
    class RHIInstance { };
    /// 描述 RHIQueue 对应的 RHI 对象、范围或创建参数。
    class RHIQueue { };
    /// 描述 RHIPhysicalDevice 对应的 RHI 对象、范围或创建参数。
    class RHIPhysicalDevice { };
    /// 描述 RHIPipeline 对应的 RHI 对象、范围或创建参数。
    class RHIPipeline { };
    /// 描述 RHIPipelineCache 对应的 RHI 对象、范围或创建参数。
    class RHIPipelineCache { };
    /// 描述 RHIPipelineLayout 对应的 RHI 对象、范围或创建参数。
    class RHIPipelineLayout { };
    /// 实现渲染 Pass所需的资源绑定、管线配置与绘制命令。
    class RHIRenderPass { };
    /// 描述 RHISampler 对应的 RHI 对象、范围或创建参数。
    class RHISampler { };
    /// 描述 RHISemaphore 对应的 RHI 对象、范围或创建参数。
    class RHISemaphore { };
    /// 描述 RHIShader 对应的 RHI 对象、范围或创建参数。
    class RHIShader { };


    ////////////////////struct//////////////////////////
    /// 描述 RHIMemoryBarrier 对应的 RHI 对象、范围或创建参数。
    struct RHIMemoryBarrier;
    /// 描述 RHICopyDescriptorSet 对应的 RHI 对象、范围或创建参数。
    struct RHICopyDescriptorSet;
    /// 保存图像所需的配置与运行数据。
    struct RHIDescriptorImageInfo;
    /// 保存缓冲区所需的配置与运行数据。
    struct RHIDescriptorBufferInfo;
    /// 描述 RHIOffset2D 对应的 RHI 对象、范围或创建参数。
    struct RHIOffset2D;
    /// 描述 RHISpecializationMapEntry 对应的 RHI 对象、范围或创建参数。
    struct RHISpecializationMapEntry;
    /// 描述 RHIBufferMemoryBarrier 对应的 RHI 对象、范围或创建参数。
    struct RHIBufferMemoryBarrier;
    /// 描述 RHIImageSubresourceRange 对应的 RHI 对象、范围或创建参数。
    struct RHIImageSubresourceRange;
    /// 描述 RHIImageMemoryBarrier 对应的 RHI 对象、范围或创建参数。
    struct RHIImageMemoryBarrier;
    /// 描述 RHIExtent2D 对应的 RHI 对象、范围或创建参数。
    struct RHIExtent2D;
    /// 描述 RHIExtent3D 对应的 RHI 对象、范围或创建参数。
    struct RHIExtent3D;
    /// 保存 RHIApplicationInfo 创建或提交所需的参数。
    struct RHIApplicationInfo;
    /// 描述 RHIAttachmentDescription 对应的 RHI 对象、范围或创建参数。
    struct RHIAttachmentDescription;
    /// 描述 RHIBufferCopy 对应的 RHI 对象、范围或创建参数。
    struct RHIBufferCopy;
    /// 保存 RHIBufferCreateInfo 创建或提交所需的参数。
    struct RHIBufferCreateInfo;
    /// 描述 RHIBufferImageCopy 对应的 RHI 对象、范围或创建参数。
    struct RHIBufferImageCopy;
    /// 保存缓冲区所需的配置与运行数据。
    struct RHICommandBufferAllocateInfo;
    /// 保存缓冲区所需的配置与运行数据。
    struct RHICommandBufferBeginInfo;
    /// 保存缓冲区所需的配置与运行数据。
    struct RHICommandBufferInheritanceInfo;
    /// 保存 RHICommandPoolCreateInfo 创建或提交所需的参数。
    struct RHICommandPoolCreateInfo;
    /// 描述 RHIDescriptorPoolSize 对应的 RHI 对象、范围或创建参数。
    struct RHIDescriptorPoolSize;
    /// 保存 RHIDescriptorPoolCreateInfo 创建或提交所需的参数。
    struct RHIDescriptorPoolCreateInfo;
    /// 保存 RHIDescriptorSetAllocateInfo 创建或提交所需的参数。
    struct RHIDescriptorSetAllocateInfo;
    /// 描述 RHIDescriptorSetLayoutBinding 对应的 RHI 对象、范围或创建参数。
    struct RHIDescriptorSetLayoutBinding;
    /// 保存布局所需的配置与运行数据。
    struct RHIDescriptorSetLayoutCreateInfo;
    /// 保存 RHIDeviceCreateInfo 创建或提交所需的参数。
    struct RHIDeviceCreateInfo;
    /// 保存 RHIDeviceQueueCreateInfo 创建或提交所需的参数。
    struct RHIDeviceQueueCreateInfo;
    /// 描述 RHIExtensionProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIExtensionProperties;
    /// 保存 RHIFenceCreateInfo 创建或提交所需的参数。
    struct RHIFenceCreateInfo;
    /// 描述 RHIFormatProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIFormatProperties;
    /// 保存 RHIFramebufferCreateInfo 创建或提交所需的参数。
    struct RHIFramebufferCreateInfo;
    /// 保存管线所需的配置与运行数据。
    struct RHIGraphicsPipelineCreateInfo;
    /// 保存管线所需的配置与运行数据。
    struct RHIComputePipelineCreateInfo;
    /// 描述 RHIImageBlit 对应的 RHI 对象、范围或创建参数。
    struct RHIImageBlit;
    /// 保存 RHIImageCreateInfo 创建或提交所需的参数。
    struct RHIImageCreateInfo;
    /// 描述 RHIImageFormatProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIImageFormatProperties;
    /// 保存 RHIImageViewCreateInfo 创建或提交所需的参数。
    struct RHIImageViewCreateInfo;
    /// 保存 RHIInstanceCreateInfo 创建或提交所需的参数。
    struct RHIInstanceCreateInfo;
    /// 描述 RHILayerProperties 对应的 RHI 对象、范围或创建参数。
    struct RHILayerProperties;
    /// 保存 RHIMemoryAllocateInfo 创建或提交所需的参数。
    struct RHIMemoryAllocateInfo;
    /// 描述 RHIMemoryHeap 对应的 RHI 对象、范围或创建参数。
    struct RHIMemoryHeap;
    /// 描述 RHIMemoryRequirements 对应的 RHI 对象、范围或创建参数。
    struct RHIMemoryRequirements;
    /// 描述 RHIMemoryType 对应的 RHI 对象、范围或创建参数。
    struct RHIMemoryType;
    /// 描述 RHIPhysicalDeviceFeatures 对应的 RHI 对象、范围或创建参数。
    struct RHIPhysicalDeviceFeatures;
    /// 描述 RHIPhysicalDeviceLimits 对应的 RHI 对象、范围或创建参数。
    struct RHIPhysicalDeviceLimits;
    /// 描述 RHIPhysicalDeviceMemoryProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIPhysicalDeviceMemoryProperties;
    /// 描述 RHIPhysicalDeviceProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIPhysicalDeviceProperties;
    /// 描述 RHIPhysicalDeviceSparseProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIPhysicalDeviceSparseProperties;
    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineColorBlendStateCreateInfo;
    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineDepthStencilStateCreateInfo;
    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineDynamicStateCreateInfo;
    /// 保存输入状态所需的配置与运行数据。
    struct RHIPipelineInputAssemblyStateCreateInfo;
    /// 保存布局所需的配置与运行数据。
    struct RHIPipelineLayoutCreateInfo;
    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineMultisampleStateCreateInfo;
    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineRasterizationStateCreateInfo;
    /// 保存着色器所需的配置与运行数据。
    struct RHIPipelineShaderStageCreateInfo;
    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineTessellationStateCreateInfo;
    /// 保存顶点输入状态所需的配置与运行数据。
    struct RHIPipelineVertexInputStateCreateInfo;
    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineViewportStateCreateInfo;
    /// 描述 RHIPushConstantRange 对应的 RHI 对象、范围或创建参数。
    struct RHIPushConstantRange;
    /// 描述 RHIQueueFamilyProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIQueueFamilyProperties;
    /// 保存渲染 Pass所需的配置与运行数据。
    struct RHIRenderPassCreateInfo;
    /// 保存 RHISamplerCreateInfo 创建或提交所需的参数。
    struct RHISamplerCreateInfo;
    /// 保存 RHISemaphoreCreateInfo 创建或提交所需的参数。
    struct RHISemaphoreCreateInfo;
    /// 保存 RHIShaderModuleCreateInfo 创建或提交所需的参数。
    struct RHIShaderModuleCreateInfo;
    /// 保存 RHISubmitInfo 创建或提交所需的参数。
    struct RHISubmitInfo;
    /// 描述 RHISubpassDependency 对应的 RHI 对象、范围或创建参数。
    struct RHISubpassDependency;
    /// 描述 RHISubpassDescription 对应的 RHI 对象、范围或创建参数。
    struct RHISubpassDescription;
    /// 描述 RHIWriteDescriptorSet 对应的 RHI 对象、范围或创建参数。
    struct RHIWriteDescriptorSet;
    /// 描述 RHIOffset3D 对应的 RHI 对象、范围或创建参数。
    struct RHIOffset3D;
    /// 描述 RHIAttachmentReference 对应的 RHI 对象、范围或创建参数。
    struct RHIAttachmentReference;
    /// 描述 RHIComponentMapping 对应的 RHI 对象、范围或创建参数。
    struct RHIComponentMapping;
    /// 描述 RHIImageSubresourceLayers 对应的 RHI 对象、范围或创建参数。
    struct RHIImageSubresourceLayers;
    /// 描述 RHIPipelineColorBlendAttachmentState 对应的 RHI 对象、范围或创建参数。
    struct RHIPipelineColorBlendAttachmentState;
    /// 描述 RHIRect2D 对应的 RHI 对象、范围或创建参数。
    struct RHIRect2D;
    /// 保存 RHISpecializationInfo 创建或提交所需的参数。
    struct RHISpecializationInfo;
    /// 描述 RHIStencilOpState 对应的 RHI 对象、范围或创建参数。
    struct RHIStencilOpState;
    /// 描述 RHIVertexInputAttributeDescription 对应的 RHI 对象、范围或创建参数。
    struct RHIVertexInputAttributeDescription;
    /// 描述 RHIVertexInputBindingDescription 对应的 RHI 对象、范围或创建参数。
    struct RHIVertexInputBindingDescription;
    /// 描述 RHIViewport 对应的 RHI 对象、范围或创建参数。
    struct RHIViewport;
    /// 保存渲染 Pass所需的配置与运行数据。
    struct RHIRenderPassBeginInfo;
    union RHIClearValue;
    union RHIClearColorValue;
    /// 描述 RHIClearDepthStencilValue 对应的 RHI 对象、范围或创建参数。
    struct RHIClearDepthStencilValue;

    ////////////////////struct declaration////////////////////////
    /// 描述 RHIMemoryBarrier 对应的 RHI 对象、范围或创建参数。
    struct RHIMemoryBarrier {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存访问标志掩码。
        RHIAccessFlags srcAccessMask;
        /// 保存目标访问标志掩码。
        RHIAccessFlags dstAccessMask;
    };

    /// 描述 RHICopyDescriptorSet 对应的 RHI 对象、范围或创建参数。
    struct RHICopyDescriptorSet {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 持有源资源集合的引用或句柄。
        RHIDescriptorSet* srcSet;
        /// 保存绑定。
        uint32_t srcBinding;
        /// 保存数组。
        uint32_t srcArrayElement;
        /// 持有目标的引用或句柄。
        RHIDescriptorSet* dstSet;
        /// 保存目标绑定。
        uint32_t dstBinding;
        /// 保存数组。
        uint32_t dstArrayElement;
        /// 保存描述符。
        uint32_t descriptorCount;
    };

    /// 保存图像所需的配置与运行数据。
    struct RHIDescriptorImageInfo {
        /// 持有采样器的引用或句柄。
        RHISampler* sampler;
        /// 持有图像的引用或句柄。
        RHIImageView* imageView;
        /// 保存图像布局。
        RHIImageLayout imageLayout;
    };

    /// 保存缓冲区所需的配置与运行数据。
    struct RHIDescriptorBufferInfo {
        /// 持有缓冲区的引用或句柄。
        RHIBuffer* buffer;
        /// 保存偏移集合。
        RHIDeviceSize offset;
        /// 保存范围。
        RHIDeviceSize range;
    };

    /// 描述 RHIOffset2D 对应的 RHI 对象、范围或创建参数。
    struct RHIOffset2D {
        /// 保存X 轴分量。
        int32_t x;
        /// 保存Y 轴分量。
        int32_t y;
    };

    /// 描述 RHISpecializationMapEntry 对应的 RHI 对象、范围或创建参数。
    struct RHISpecializationMapEntry {
        /// 保存常量ID。
        uint32_t constantID;
        /// 保存偏移集合。
        uint32_t offset;
        /// 保存尺寸。
        size_t size;
    };

    /// 描述 RHIBufferMemoryBarrier 对应的 RHI 对象、范围或创建参数。
    struct RHIBufferMemoryBarrier {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存访问标志掩码。
        RHIAccessFlags srcAccessMask;
        /// 保存目标访问标志掩码。
        RHIAccessFlags dstAccessMask;
        /// 保存索引。
        uint32_t srcQueueFamilyIndex;
        /// 保存索引。
        uint32_t dstQueueFamilyIndex;
        /// 持有缓冲区的引用或句柄。
        RHIBuffer* buffer;
        /// 保存偏移集合。
        RHIDeviceSize offset;
        /// 保存尺寸。
        RHIDeviceSize size;
    };

    /// 描述 RHIImageSubresourceRange 对应的 RHI 对象、范围或创建参数。
    struct RHIImageSubresourceRange {
        /// 保存宽高比掩码。
        RHIImageAspectFlags aspectMask;
        /// 保存关卡。
        uint32_t baseMipLevel;
        /// 保存关卡。
        uint32_t levelCount;
        /// 保存数组。
        uint32_t baseArrayLayer;
        /// 保存图层数量。
        uint32_t layerCount;
    };

    /// 描述 RHIImageMemoryBarrier 对应的 RHI 对象、范围或创建参数。
    struct RHIImageMemoryBarrier {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存访问标志掩码。
        RHIAccessFlags srcAccessMask;
        /// 保存目标访问标志掩码。
        RHIAccessFlags dstAccessMask;
        /// 保存布局。
        RHIImageLayout oldLayout;
        /// 保存布局。
        RHIImageLayout newLayout;
        /// 保存索引。
        uint32_t  srcQueueFamilyIndex;
        /// 保存索引。
        uint32_t  dstQueueFamilyIndex;
        /// 持有图像的引用或句柄。
        RHIImage* image;
        /// 保存子资源范围。
        RHIImageSubresourceRange subresourceRange;
    };

    /// 描述 RHIExtent2D 对应的 RHI 对象、范围或创建参数。
    struct RHIExtent2D {
        /// 保存宽度。
        uint32_t width;
        /// 保存高度。
        uint32_t height;
    };

    /// 描述 RHIExtent3D 对应的 RHI 对象、范围或创建参数。
    struct RHIExtent3D {
        /// 保存宽度。
        uint32_t width;
        /// 保存高度。
        uint32_t height;
        /// 保存深度。
        uint32_t depth;
    };

    /// 保存 RHIApplicationInfo 创建或提交所需的参数。
    struct RHIApplicationInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 持有应用信息名称的引用或句柄。
        const char* pApplicationName;
        /// 保存应用信息版本。
        uint32_t applicationVersion;
        /// 指向用于调试标识的引擎名称字符串。
        const char* pEngineName;
        /// 保存引擎版本号。
        uint32_t engineVersion;
        /// 保存API 版本。
        uint32_t apiVersion;
    };

    /// 描述 RHIAttachmentDescription 对应的 RHI 对象、范围或创建参数。
    struct RHIAttachmentDescription
    {
        /// 保存标志位。
        RHIAttachmentDescriptionFlags flags;
        /// 保存格式。
        RHIFormat format;
        /// 保存采样数。
        RHISampleCountFlagBits samples;
        /// 保存加载操作操作类型。
        RHIAttachmentLoadOp loadOp;
        /// 保存存储操作操作类型。
        RHIAttachmentStoreOp storeOp;
        /// 保存模板测试加载操作操作类型。
        RHIAttachmentLoadOp stencilLoadOp;
        /// 保存模板测试存储操作操作类型。
        RHIAttachmentStoreOp stencilStoreOp;
        /// 保存布局。
        RHIImageLayout initialLayout;
        /// 保存布局。
        RHIImageLayout finalLayout;
    };

    /// 描述 RHIBufferCopy 对应的 RHI 对象、范围或创建参数。
    struct RHIBufferCopy
    {
        /// 保存偏移集合。
        RHIDeviceSize srcOffset;
        /// 保存目标偏移集合。
        RHIDeviceSize dstOffset;
        /// 保存尺寸。
        RHIDeviceSize size;
    };

    /// 保存 RHIBufferCreateInfo 创建或提交所需的参数。
    struct RHIBufferCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIBufferCreateFlags flags;
        /// 保存尺寸。
        RHIDeviceSize size;
        /// 保存用途标志。
        RHIBufferUsageFlags usage;
        /// 保存共享模式模式。
        RHISharingMode sharingMode;
        /// 保存索引。
        uint32_t queueFamilyIndexCount;
        /// 持有队列队列族索引的引用或句柄。
        const uint32_t* pQueueFamilyIndices;
    };

    /// 描述 RHIOffset3D 对应的 RHI 对象、范围或创建参数。
    struct RHIOffset3D
    {
        /// 保存X 轴分量。
        int32_t x;
        /// 保存Y 轴分量。
        int32_t y;
        /// 保存Z 轴分量。
        int32_t z;
    };

    /// 描述 RHIImageSubresourceLayers 对应的 RHI 对象、范围或创建参数。
    struct RHIImageSubresourceLayers
    {
        /// 保存宽高比掩码。
        RHIImageAspectFlags aspectMask;
        /// 保存关卡。
        uint32_t mipLevel;
        /// 保存数组。
        uint32_t baseArrayLayer;
        /// 保存图层数量。
        uint32_t layerCount;
    };

    /// 描述 RHIBufferImageCopy 对应的 RHI 对象、范围或创建参数。
    struct RHIBufferImageCopy
    {
        /// 保存缓冲区。
        RHIDeviceSize bufferOffset;
        /// 保存缓冲区。
        uint32_t bufferRowLength;
        /// 保存缓冲区图像。
        uint32_t bufferImageHeight;
        /// 保存图像。
        RHIImageSubresourceLayers imageSubresource;
        /// 保存图像集合。
        RHIOffset3D imageOffset;
        /// 保存图像范围。
        RHIExtent3D imageExtent;
    };

    /// 保存缓冲区所需的配置与运行数据。
    struct RHICommandBufferAllocateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 持有命令的引用或句柄。
        RHICommandPool* commandPool;
        /// 保存关卡。
        RHICommandBufferLevel level;
        /// 保存命令缓冲区。
        uint32_t commandBufferCount;
    };

    /// 保存缓冲区所需的配置与运行数据。
    struct RHICommandBufferBeginInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHICommandBufferUsageFlags flags;
        /// 持有指针的引用或句柄。
        const RHICommandBufferInheritanceInfo* pInheritanceInfo;
    };

    /// 保存缓冲区所需的配置与运行数据。
    struct RHICommandBufferInheritanceInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 持有RenderPass的引用或句柄。
        RHIRenderPass* renderPass;
        /// 保存subpass。
        uint32_t subpass;
        /// 持有帧缓冲的引用或句柄。
        RHIFramebuffer* framebuffer;
        /// 保存环境遮蔽。
        RHIBool32 occlusionQueryEnable;
        /// 保存标志位。
        RHIQueryControlFlags queryFlags;
        /// 保存管线。
        RHIQueryPipelineStatisticFlags pipelineStatistics;
    };

    /// 保存 RHICommandPoolCreateInfo 创建或提交所需的参数。
    struct RHICommandPoolCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHICommandPoolCreateFlags flags;
        /// 保存索引。
        uint32_t queueFamilyIndex;
    };

    /// 描述 RHIDescriptorPoolSize 对应的 RHI 对象、范围或创建参数。
    struct RHIDescriptorPoolSize
    {
        /// 保存类型。
        RHIDescriptorType type;
        /// 保存描述符。
        uint32_t descriptorCount;
    };

    /// 保存 RHIDescriptorPoolCreateInfo 创建或提交所需的参数。
    struct RHIDescriptorPoolCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIDescriptorPoolCreateFlags flags;
        /// 保存最大值。
        uint32_t maxSets;
        /// 保存资源池数量。
        uint32_t poolSizeCount;
        /// 持有资源池的引用或句柄。
        const RHIDescriptorPoolSize* pPoolSizes;
    };

    /// 保存 RHIDescriptorSetAllocateInfo 创建或提交所需的参数。
    struct RHIDescriptorSetAllocateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 持有描述符的引用或句柄。
        RHIDescriptorPool* descriptorPool;
        /// 保存描述符。
        uint32_t descriptorSetCount;
        /// 持有指针集合布局的引用或句柄。
        const RHIDescriptorSetLayout* const* pSetLayouts;
    };

    /// 描述 RHIDescriptorSetLayoutBinding 对应的 RHI 对象、范围或创建参数。
    struct RHIDescriptorSetLayoutBinding
    {
        /// 保存绑定。
        uint32_t binding;
        /// 保存描述符类型。
        RHIDescriptorType descriptorType;
        /// 保存描述符。
        uint32_t descriptorCount;
        /// 保存管线阶段标志位。
        RHIShaderStageFlags stageFlags;
        /// 持有指针的引用或句柄。
        RHISampler* const* pImmutableSamplers = nullptr;
    };

    /// 保存布局所需的配置与运行数据。
    struct RHIDescriptorSetLayoutCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIDescriptorSetLayoutCreateFlags flags;
        /// 保存绑定数量。
        uint32_t bindingCount;
        /// 持有指针绑定的引用或句柄。
        const RHIDescriptorSetLayoutBinding* pBindings;
    };

    /// 保存 RHIDeviceCreateInfo 创建或提交所需的参数。
    struct RHIDeviceCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIDeviceCreateFlags flags;
        /// 保存队列创建参数数量。
        uint32_t queueCreateInfoCount;
        /// 持有队列创建参数的引用或句柄。
        const RHIDeviceQueueCreateInfo** pQueueCreateInfos;
        /// 保存启用状态图层数量。
        uint32_t enabledLayerCount;
        /// 持有启用状态图层的引用或句柄。
        const char* const* ppEnabledLayerNames;
        /// 保存启用状态扩展数量。
        uint32_t enabledExtensionCount;
        /// 持有启用状态扩展的引用或句柄。
        const char* const* ppEnabledExtensionNames;
        /// 持有启用状态设备特性的引用或句柄。
        const RHIPhysicalDeviceFeatures** pEnabledFeatures;
    };

    /// 保存 RHIDeviceQueueCreateInfo 创建或提交所需的参数。
    struct RHIDeviceQueueCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIDeviceQueueCreateFlags flags;
        /// 保存索引。
        uint32_t queueFamilyIndex;
        /// 保存队列数量。
        uint32_t queueCount;
        /// 持有队列优先级的引用或句柄。
        const float* pQueuePriorities;
    };

    /// 描述 RHIExtensionProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIExtensionProperties
    {
        /// 保存当前对象使用的扩展名称。
        char extensionName[RHI_MAX_EXTENSION_NAME_SIZE];
        /// 保存版本。
        uint32_t specVersion;
    };

    /// 保存 RHIFenceCreateInfo 创建或提交所需的参数。
    struct RHIFenceCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIFenceCreateFlags flags;
    };

    /// 描述 RHIFormatProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIFormatProperties
    {
        /// 保存线性采样器图像排布设备特性。
        RHIFormatFeatureFlags linearTilingFeatures;
        /// 保存图像排布设备特性。
        RHIFormatFeatureFlags optimalTilingFeatures;
        /// 保存缓冲区。
        RHIFormatFeatureFlags bufferFeatures;
    };

    /// 保存 RHIFramebufferCreateInfo 创建或提交所需的参数。
    struct RHIFramebufferCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIFramebufferCreateFlags flags;
        /// 持有RenderPass的引用或句柄。
        RHIRenderPass* renderPass;
        /// 保存附件。
        uint32_t attachmentCount;
        /// 持有指针附件的引用或句柄。
        RHIImageView* const* pAttachments;
        /// 保存宽度。
        uint32_t width;
        /// 保存高度。
        uint32_t height;
        /// 保存图层数。
        uint32_t layers;
    };

    /// 保存管线所需的配置与运行数据。
    struct RHIGraphicsPipelineCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIPipelineCreateFlags flags;
        /// 保存管线阶段数量。
        uint32_t stageCount;
        /// 持有指针管线阶段的引用或句柄。
        const RHIPipelineShaderStageCreateInfo* pStages;
        /// 持有顶点输入状态的引用或句柄。
        const RHIPipelineVertexInputStateCreateInfo* pVertexInputState;
        /// 持有输入状态的引用或句柄。
        const RHIPipelineInputAssemblyStateCreateInfo* pInputAssemblyState;
        /// 持有状态的引用或句柄。
        const RHIPipelineTessellationStateCreateInfo* pTessellationState;
        /// 持有状态的引用或句柄。
        const RHIPipelineViewportStateCreateInfo* pViewportState;
        /// 持有状态的引用或句柄。
        const RHIPipelineRasterizationStateCreateInfo* pRasterizationState;
        /// 持有状态的引用或句柄。
        const RHIPipelineMultisampleStateCreateInfo* pMultisampleState;
        /// 持有状态的引用或句柄。
        const RHIPipelineDepthStencilStateCreateInfo* pDepthStencilState;
        /// 持有状态的引用或句柄。
        const RHIPipelineColorBlendStateCreateInfo* pColorBlendState;
        /// 持有状态的引用或句柄。
        const RHIPipelineDynamicStateCreateInfo* pDynamicState;
        /// 持有布局的引用或句柄。
        RHIPipelineLayout* layout;
        /// 持有RenderPass的引用或句柄。
        RHIRenderPass* renderPass;
        /// 保存subpass。
        uint32_t subpass;
        /// 持有管线的引用或句柄。
        RHIPipeline* basePipelineHandle;
        /// 保存管线索引。
        int32_t basePipelineIndex;
    };

    /// 保存管线所需的配置与运行数据。
    struct RHIComputePipelineCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIPipelineCreateFlags flags;
        /// 持有指针管线阶段的引用或句柄。
        RHIPipelineShaderStageCreateInfo* pStages;
        /// 持有布局的引用或句柄。
        RHIPipelineLayout* layout;
        /// 持有管线的引用或句柄。
        RHIPipeline* basePipelineHandle;
        /// 保存管线索引。
        int32_t basePipelineIndex;
    };

    /// 描述 RHIImageBlit 对应的 RHI 对象、范围或创建参数。
    struct RHIImageBlit
    {
        /// 保存子资源。
        RHIImageSubresourceLayers srcSubresource;
        /// 保存当前流程维护的源资源集合。
        RHIOffset3D srcOffsets[2];
        /// 保存目标子资源。
        RHIImageSubresourceLayers dstSubresource;
        /// 保存当前流程维护的目标集合。
        RHIOffset3D dstOffsets[2];
    };

    /// 保存 RHIImageCreateInfo 创建或提交所需的参数。
    struct RHIImageCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIImageCreateFlags flags;
        /// 保存图像类型。
        RHIImageType imageType;
        /// 保存格式。
        RHIFormat format;
        /// 保存范围。
        RHIExtent3D extent;
        /// 保存mip 层级层级数。
        uint32_t mipLevels;
        /// 保存数组。
        uint32_t arrayLayers;
        /// 保存采样数。
        RHISampleCountFlagBits samples;
        /// 保存图像排布。
        RHIImageTiling tiling;
        /// 保存用途标志。
        RHIImageUsageFlags usage;
        /// 保存共享模式模式。
        RHISharingMode sharingMode;
        /// 保存索引。
        uint32_t queueFamilyIndexCount;
        /// 持有队列队列族索引的引用或句柄。
        const uint32_t* pQueueFamilyIndices;
        /// 保存布局。
        RHIImageLayout initialLayout;
    };

    /// 描述 RHIImageFormatProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIImageFormatProperties
    {
        /// 保存范围。
        RHIExtent3D maxExtent;
        /// 保存最大值mip 层级层级数。
        uint32_t maxMipLevels;
        /// 保存数组。
        uint32_t maxArrayLayers;
        /// 保存采样。
        RHISampleCountFlags sampleCounts;
        /// 保存资源。
        RHIDeviceSize maxResourceSize;
    };

    /// 描述 RHIComponentMapping 对应的 RHI 对象、范围或创建参数。
    struct RHIComponentMapping
    {
        /// 保存红色分量。
        RHIComponentSwizzle r;
        /// 保存绿色分量。
        RHIComponentSwizzle g;
        /// 保存蓝色分量。
        RHIComponentSwizzle b;
        /// 保存A 分量。
        RHIComponentSwizzle a;
    };

    /// 保存 RHIImageViewCreateInfo 创建或提交所需的参数。
    struct RHIImageViewCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIImageViewCreateFlags flags;
        /// 持有图像的引用或句柄。
        RHIImage* image;
        /// 保存类型。
        RHIImageViewType viewType;
        /// 保存格式。
        RHIFormat format;
        /// 保存组件。
        RHIComponentMapping components;
        /// 保存子资源范围。
        RHIImageSubresourceRange subresourceRange;
    };

    /// 保存 RHIInstanceCreateInfo 创建或提交所需的参数。
    struct RHIInstanceCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIInstanceCreateFlags flags;
        /// 持有应用信息的引用或句柄。
        const RHIApplicationInfo** pApplicationInfo;
        /// 保存启用状态图层数量。
        uint32_t enabledLayerCount;
        /// 持有启用状态图层的引用或句柄。
        const char* const* ppEnabledLayerNames;
        /// 保存启用状态扩展数量。
        uint32_t enabledExtensionCount;
        /// 持有启用状态扩展的引用或句柄。
        const char* const* ppEnabledExtensionNames;
    };

    /// 描述 RHILayerProperties 对应的 RHI 对象、范围或创建参数。
    struct RHILayerProperties
    {
        /// 保存当前对象使用的图层名称。
        char layerName[RHI_MAX_EXTENSION_NAME_SIZE];
        /// 保存版本。
        uint32_t specVersion;
        /// 保存版本。
        uint32_t implementationVersion;
        /// 保存当前对象使用的description 数据。
        char description[RHI_MAX_DESCRIPTION_SIZE];
    };

    /// 保存 RHIMemoryAllocateInfo 创建或提交所需的参数。
    struct RHIMemoryAllocateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存内存分配尺寸。
        RHIDeviceSize allocationSize;
        /// 保存内存类型索引。
        uint32_t memoryTypeIndex;
    };

    /// 描述 RHIMemoryHeap 对应的 RHI 对象、范围或创建参数。
    struct RHIMemoryHeap
    {
        /// 保存尺寸。
        RHIDeviceSize size;
        /// 保存标志位。
        RHIMemoryHeapFlags flags;
    };

    /// 描述 RHIMemoryRequirements 对应的 RHI 对象、范围或创建参数。
    struct RHIMemoryRequirements
    {
        /// 保存尺寸。
        RHIDeviceSize size;
        /// 保存内存对齐。
        RHIDeviceSize alignment;
        /// 保存内存类型。
        uint32_t memoryTypeBits;
    };

    /// 描述 RHIMemoryType 对应的 RHI 对象、范围或创建参数。
    struct RHIMemoryType
    {
        /// 保存属性标志位。
        RHIMemoryPropertyFlags propertyFlags;
        /// 保存索引。
        uint32_t heapIndex;
    };

    /// 描述 RHIPhysicalDeviceFeatures 对应的 RHI 对象、范围或创建参数。
    struct RHIPhysicalDeviceFeatures
    {
        /// 保存缓冲区。
        RHIBool32 robustBufferAccess;
        /// 保存索引。
        RHIBool32 fullDrawIndexUint32;
        /// 保存图像数组。
        RHIBool32 imageCubeArray;
        /// 保存混合。
        RHIBool32 independentBlend;
        /// 保存着色器。
        RHIBool32 geometryShader;
        /// 保存着色器。
        RHIBool32 tessellationShader;
        /// 保存采样。
        RHIBool32 sampleRateShading;
        /// 保存混合。
        RHIBool32 dualSrcBlend;
        /// 保存逻辑侧数据操作类型。
        RHIBool32 logicOp;
        /// 保存绘制参数。
        RHIBool32 multiDrawIndirect;
        /// 保存实例。
        RHIBool32 drawIndirectFirstInstance;
        /// 保存深度。
        RHIBool32 depthClamp;
        /// 保存深度。
        RHIBool32 depthBiasClamp;
        /// 保存模式。
        RHIBool32 fillModeNonSolid;
        /// 保存边界。
        RHIBool32 depthBounds;
        /// 保存宽线支持。
        RHIBool32 wideLines;
        /// 保存大范围支持点。
        RHIBool32 largePoints;
        /// 保存透明度。
        RHIBool32 alphaToOne;
        /// 保存视口。
        RHIBool32 multiViewport;
        /// 保存采样器。
        RHIBool32 samplerAnisotropy;
        /// 保存纹理。
        RHIBool32 textureCompressionETC2;
        /// 保存纹理。
        RHIBool32 textureCompressionASTC_LDR;
        /// 保存纹理。
        RHIBool32 textureCompressionBC;
        /// 保存环境遮蔽。
        RHIBool32 occlusionQueryPrecise;
        /// 保存管线。
        RHIBool32 pipelineStatisticsQuery;
        /// 保存顶点管线。
        RHIBool32 vertexPipelineStoresAndAtomics;
        /// 保存片元阶段。
        RHIBool32 fragmentStoresAndAtomics;
        /// 保存着色器。
        RHIBool32 shaderTessellationAndGeometryPointSize;
        /// 保存着色器图像。
        RHIBool32 shaderImageGatherExtended;
        /// 保存着色器图像。
        RHIBool32 shaderStorageImageExtendedFormats;
        /// 保存着色器图像。
        RHIBool32 shaderStorageImageMultisample;
        /// 保存着色器图像。
        RHIBool32 shaderStorageImageReadWithoutFormat;
        /// 保存着色器图像。
        RHIBool32 shaderStorageImageWriteWithoutFormat;
        /// 保存着色器缓冲区数组。
        RHIBool32 shaderUniformBufferArrayDynamicIndexing;
        /// 保存着色器图像数组。
        RHIBool32 shaderSampledImageArrayDynamicIndexing;
        /// 保存着色器缓冲区数组。
        RHIBool32 shaderStorageBufferArrayDynamicIndexing;
        /// 保存着色器图像数组。
        RHIBool32 shaderStorageImageArrayDynamicIndexing;
        /// 保存着色器片段。
        RHIBool32 shaderClipDistance;
        /// 保存着色器。
        RHIBool32 shaderCullDistance;
        /// 保存着色器。
        RHIBool32 shaderFloat64;
        /// 保存着色器。
        RHIBool32 shaderInt64;
        /// 保存着色器。
        RHIBool32 shaderInt16;
        /// 保存着色器资源。
        RHIBool32 shaderResourceResidency;
        /// 保存着色器资源。
        RHIBool32 shaderResourceMinLod;
        /// 保存稀疏资源绑定。
        RHIBool32 sparseBinding;
        /// 保存缓冲区。
        RHIBool32 sparseResidencyBuffer;
        /// 保存稀疏资源驻留状态。
        RHIBool32 sparseResidencyImage2D;
        /// 保存稀疏资源驻留状态。
        RHIBool32 sparseResidencyImage3D;
        /// 保存稀疏资源采样数。
        RHIBool32 sparseResidency2Samples;
        /// 保存稀疏资源采样数。
        RHIBool32 sparseResidency4Samples;
        /// 保存稀疏资源采样数。
        RHIBool32 sparseResidency8Samples;
        /// 保存稀疏资源采样数。
        RHIBool32 sparseResidency16Samples;
        /// 保存稀疏资源驻留状态。
        RHIBool32 sparseResidencyAliased;
        /// 保存可变采样率多重采样。
        RHIBool32 variableMultisampleRate;
        /// 保存继承查询。
        RHIBool32 inheritedQueries;
    };

    /// 描述 RHIPhysicalDeviceLimits 对应的 RHI 对象、范围或创建参数。
    struct RHIPhysicalDeviceLimits
    {
        /// 保存图像。
        uint32_t maxImageDimension1D;
        /// 保存图像。
        uint32_t maxImageDimension2D;
        /// 保存图像。
        uint32_t maxImageDimension3D;
        /// 保存图像。
        uint32_t maxImageDimensionCube;
        /// 保存图像数组。
        uint32_t maxImageArrayLayers;
        /// 保存缓冲区。
        uint32_t maxTexelBufferElements;
        /// 保存缓冲区。
        uint32_t maxUniformBufferRange;
        /// 保存缓冲区。
        uint32_t maxStorageBufferRange;
        /// 保存最大值push constant。
        uint32_t maxPushConstantsSize;
        /// 保存内存。
        uint32_t maxMemoryAllocationCount;
        /// 保存最大值采样器数量。
        uint32_t maxSamplerAllocationCount;
        /// 保存缓冲区图像。
        RHIDeviceSize bufferImageGranularity;
        /// 保存稀疏资源寻址模式。
        RHIDeviceSize sparseAddressSpaceSize;
        /// 保存描述符。
        uint32_t maxBoundDescriptorSets;
        /// 保存描述符。
        uint32_t maxPerStageDescriptorSamplers;
        /// 保存描述符。
        uint32_t maxPerStageDescriptorUniformBuffers;
        /// 保存描述符。
        uint32_t maxPerStageDescriptorStorageBuffers;
        /// 保存描述符。
        uint32_t maxPerStageDescriptorSampledImages;
        /// 保存描述符。
        uint32_t maxPerStageDescriptorStorageImages;
        /// 保存描述符输入。
        uint32_t maxPerStageDescriptorInputAttachments;
        /// 保存最大值管线阶段资源。
        uint32_t maxPerStageResources;
        /// 保存描述符。
        uint32_t maxDescriptorSetSamplers;
        /// 保存描述符。
        uint32_t maxDescriptorSetUniformBuffers;
        /// 保存描述符。
        uint32_t maxDescriptorSetUniformBuffersDynamic;
        /// 保存描述符。
        uint32_t maxDescriptorSetStorageBuffers;
        /// 保存描述符。
        uint32_t maxDescriptorSetStorageBuffersDynamic;
        /// 保存描述符。
        uint32_t maxDescriptorSetSampledImages;
        /// 保存描述符。
        uint32_t maxDescriptorSetStorageImages;
        /// 保存描述符输入。
        uint32_t maxDescriptorSetInputAttachments;
        /// 保存顶点输入。
        uint32_t maxVertexInputAttributes;
        /// 保存顶点输入。
        uint32_t maxVertexInputBindings;
        /// 保存顶点输入。
        uint32_t maxVertexInputAttributeOffset;
        /// 保存顶点输入。
        uint32_t maxVertexInputBindingStride;
        /// 保存顶点。
        uint32_t maxVertexOutputComponents;
        /// 保存关卡。
        uint32_t maxTessellationGenerationLevel;
        /// 保存最大值曲面细分 patch。
        uint32_t maxTessellationPatchSize;
        /// 保存顶点输入。
        uint32_t maxTessellationControlPerVertexInputComponents;
        /// 保存顶点。
        uint32_t maxTessellationControlPerVertexOutputComponents;
        /// 保存最大值曲面细分 patch输出组件。
        uint32_t maxTessellationControlPerPatchOutputComponents;
        /// 保存最大值总数输出组件。
        uint32_t maxTessellationControlTotalOutputComponents;
        /// 保存输入。
        uint32_t maxTessellationEvaluationInputComponents;
        /// 保存最大值输出组件。
        uint32_t maxTessellationEvaluationOutputComponents;
        /// 保存着色器。
        uint32_t maxGeometryShaderInvocations;
        /// 保存输入。
        uint32_t maxGeometryInputComponents;
        /// 保存最大值几何形状输出组件。
        uint32_t maxGeometryOutputComponents;
        /// 保存最大值几何形状输出。
        uint32_t maxGeometryOutputVertices;
        /// 保存最大值几何形状总数输出组件。
        uint32_t maxGeometryTotalOutputComponents;
        /// 保存输入。
        uint32_t maxFragmentInputComponents;
        /// 保存最大值片元阶段输出。
        uint32_t maxFragmentOutputAttachments;
        /// 保存最大值片元阶段。
        uint32_t maxFragmentDualSrcAttachments;
        /// 保存最大值片元阶段输出资源。
        uint32_t maxFragmentCombinedOutputResources;
        /// 保存内存。
        uint32_t maxComputeSharedMemorySize;
        /// 保存当前对象使用的最大值计算管线数量。
        uint32_t maxComputeWorkGroupCount[3];
        /// 保存最大值计算管线。
        uint32_t maxComputeWorkGroupInvocations;
        /// 保存当前对象使用的最大值计算管线尺寸。
        uint32_t maxComputeWorkGroupSize[3];
        /// 保存精度。
        uint32_t subPixelPrecisionBits;
        /// 保存纹素精度。
        uint32_t subTexelPrecisionBits;
        /// 保存mipmap精度集合。
        uint32_t mipmapPrecisionBits;
        /// 保存索引数值。
        uint32_t maxDrawIndexedIndexValue;
        /// 保存最大值绘制参数数量。
        uint32_t maxDrawIndirectCount;
        /// 保存最大值采样器LOD。
        float maxSamplerLodBias;
        /// 保存最大值采样器。
        float maxSamplerAnisotropy;
        /// 保存最大值视口。
        uint32_t maxViewports;
        /// 保存当前对象使用的最大值视口。
        uint32_t maxViewportDimensions[2];
        /// 保存当前对象使用的视口边界范围。
        float viewportBoundsRange[2];
        /// 保存视口。
        uint32_t viewportSubPixelBits;
        /// 保存内存映射表。
        size_t minMemoryMapAlignment;
        /// 保存缓冲区。
        RHIDeviceSize minTexelBufferOffsetAlignment;
        /// 保存缓冲区。
        RHIDeviceSize minUniformBufferOffsetAlignment;
        /// 保存缓冲区。
        RHIDeviceSize minStorageBufferOffsetAlignment;
        /// 保存最小值纹素偏移集合。
        int32_t minTexelOffset;
        /// 保存最大值纹素偏移集合。
        uint32_t maxTexelOffset;
        /// 保存最小值纹素偏移集合。
        int32_t minTexelGatherOffset;
        /// 保存最大值纹素偏移集合。
        uint32_t maxTexelGatherOffset;
        /// 保存最小值偏移集合。
        float minInterpolationOffset;
        /// 保存最大值偏移集合。
        float maxInterpolationOffset;
        /// 保存偏移集合。
        uint32_t subPixelInterpolationOffsetBits;
        /// 保存帧缓冲。
        uint32_t maxFramebufferWidth;
        /// 保存帧缓冲。
        uint32_t maxFramebufferHeight;
        /// 保存帧缓冲。
        uint32_t maxFramebufferLayers;
        /// 保存帧缓冲。
        RHISampleCountFlags framebufferColorSampleCounts;
        /// 保存帧缓冲。
        RHISampleCountFlags framebufferDepthSampleCounts;
        /// 保存帧缓冲。
        RHISampleCountFlags framebufferStencilSampleCounts;
        /// 保存帧缓冲。
        RHISampleCountFlags framebufferNoAttachmentsSampleCounts;
        /// 保存最大值。
        uint32_t maxColorAttachments;
        /// 保存图像。
        RHISampleCountFlags sampledImageColorSampleCounts;
        /// 保存图像。
        RHISampleCountFlags sampledImageIntegerSampleCounts;
        /// 保存图像。
        RHISampleCountFlags sampledImageDepthSampleCounts;
        /// 保存图像。
        RHISampleCountFlags sampledImageStencilSampleCounts;
        /// 保存图像。
        RHISampleCountFlags storageImageSampleCounts;
        /// 保存最大值采样掩码。
        uint32_t maxSampleMaskWords;
        /// 保存时间戳计算管线图形队列。
        RHIBool32 timestampComputeAndGraphics;
        /// 保存时间戳。
        float timestampPeriod;
        /// 保存片段。
        uint32_t maxClipDistances;
        /// 保存最大值剔除模式。
        uint32_t maxCullDistances;
        /// 保存片段。
        uint32_t maxCombinedClipAndCullDistances;
        /// 保存队列优先级。
        uint32_t discreteQueuePriorities;
        /// 保存当前对象使用的尺寸范围。
        float pointSizeRange[2];
        /// 保存当前对象使用的行号宽度范围。
        float lineWidthRange[2];
        /// 保存尺寸。
        float pointSizeGranularity;
        /// 保存行号宽度。
        float lineWidthGranularity;
        /// 保存严格模式。
        RHIBool32 strictLines;
        /// 保存采样。
        RHIBool32 standardSampleLocations;
        /// 保存缓冲区。
        RHIDeviceSize optimalBufferCopyOffsetAlignment;
        /// 保存缓冲区。
        RHIDeviceSize optimalBufferCopyRowPitchAlignment;
        /// 保存一致性标志。
        RHIDeviceSize nonCoherentAtomSize;
    };

    /// 描述 RHIPhysicalDeviceMemoryProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIPhysicalDeviceMemoryProperties
    {
        /// 保存内存类型。
        uint32_t memoryTypeCount;
        /// 保存当前对象使用的内存。
        RHIMemoryType memoryTypes[RHI_MAX_MEMORY_TYPES];
        /// 保存内存。
        uint32_t memoryHeapCount;
        /// 保存当前对象使用的内存。
        RHIMemoryHeap memoryHeaps[RHI_MAX_MEMORY_HEAPS];
    };

    /// 描述 RHIPhysicalDeviceSparseProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIPhysicalDeviceSparseProperties
    {
        /// 保存驻留状态碰撞形状。
        RHIBool32 residencyStandard2DBlockShape;
        /// 保存驻留状态碰撞形状。
        RHIBool32 residencyStandard2DMultisampleBlockShape;
        /// 保存驻留状态碰撞形状。
        RHIBool32 residencyStandard3DBlockShape;
        /// 保存驻留状态mip 层级。
        RHIBool32 residencyAlignedMipSize;
        /// 保存驻留状态。
        RHIBool32 residencyNonResidentStrict;
    };

    /// 描述 RHIPhysicalDeviceProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIPhysicalDeviceProperties
    {
        /// 保存API 版本。
        uint32_t apiVersion;
        /// 保存版本。
        uint32_t driverVersion;
        /// 保存ID。
        uint32_t vendorID;
        /// 保存设备。
        uint32_t deviceID;
        /// 保存设备类型。
        RHIPhysicalDeviceType deviceType;
        /// 保存当前对象使用的设备名称。
        char deviceName[RHI_MAX_PHYSICAL_DEVICE_NAME_SIZE];
        /// 保存当前对象使用的管线。
        uint8_t pipelineCacheUUID[RHI_UUID_SIZE];
        /// 保存设备限制。
        RHIPhysicalDeviceLimits limits;
        /// 保存稀疏资源。
        RHIPhysicalDeviceSparseProperties sparseProperties;
    };

    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineColorBlendStateCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIPipelineColorBlendStateCreateFlags flags;
        /// 保存逻辑侧数据操作类型。
        RHIBool32 logicOpEnable;
        /// 保存逻辑侧数据操作类型。
        RHILogicOp logicOp;
        /// 保存附件。
        uint32_t attachmentCount;
        /// 持有指针附件的引用或句柄。
        const RHIPipelineColorBlendAttachmentState* pAttachments;
        /// 保存当前对象使用的混合。
        float blendConstants[4];
    };

    /// 描述 RHIStencilOpState 对应的 RHI 对象、范围或创建参数。
    struct RHIStencilOpState
    {
        /// 保存操作类型。
        RHIStencilOp failOp;
        /// 保存渲染 Pass。
        RHIStencilOp passOp;
        /// 保存操作类型。
        RHIStencilOp depthFailOp;
        /// 保存比较操作。
        RHICompareOp compareOp;
        /// 保存比较操作掩码。
        uint32_t compareMask;
        /// 保存写入标志掩码。
        uint32_t writeMask;
        /// 保存引用索引。
        uint32_t reference;
    };

    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineDepthStencilStateCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIPipelineDepthStencilStateCreateFlags flags;
        /// 保存深度。
        RHIBool32 depthTestEnable;
        /// 保存写入标志。
        RHIBool32 depthWriteEnable;
        /// 保存比较操作。
        RHICompareOp depthCompareOp;
        /// 保存边界。
        RHIBool32 depthBoundsTestEnable;
        /// 保存模板测试。
        RHIBool32 stencilTestEnable;
        /// 保存正面。
        RHIStencilOpState front;
        /// 保存后向量。
        RHIStencilOpState back;
        /// 保存最小值。
        float minDepthBounds;
        /// 保存最大值。
        float maxDepthBounds;
    };

    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineDynamicStateCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIPipelineDynamicStateCreateFlags flags;
        /// 保存状态。
        uint32_t dynamicStateCount;
        /// 持有动态状态的引用或句柄。
        const RHIDynamicState* pDynamicStates;
    };

    /// 保存输入状态所需的配置与运行数据。
    struct RHIPipelineInputAssemblyStateCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIPipelineInputAssemblyStateCreateFlags flags;
        /// 保存图元拓扑。
        RHIPrimitiveTopology topology;
        /// 保存图元重启开关。
        RHIBool32 primitiveRestartEnable;
    };

    /// 保存布局所需的配置与运行数据。
    struct RHIPipelineLayoutCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIPipelineLayoutCreateFlags flags;
        /// 保存布局。
        uint32_t setLayoutCount;
        /// 持有指针集合布局的引用或句柄。
        RHIDescriptorSetLayout* const* pSetLayouts;
        /// 保存push constant常量范围数量。
        uint32_t pushConstantRangeCount;
        /// 持有push constant常量的引用或句柄。
        const RHIPushConstantRange* pPushConstantRanges;
    };

    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineMultisampleStateCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIPipelineMultisampleStateCreateFlags flags;
        /// 保存采样数。
        RHISampleCountFlagBits rasterizationSamples;
        /// 保存采样。
        RHIBool32 sampleShadingEnable;
        /// 保存最小值采样。
        float minSampleShading;
        /// 持有采样掩码的引用或句柄。
        const RHISampleMask** pSampleMask;
        /// 保存透明度。
        RHIBool32 alphaToCoverageEnable;
        /// 保存透明度。
        RHIBool32 alphaToOneEnable;
    };

    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineRasterizationStateCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIPipelineRasterizationStateCreateFlags flags;
        /// 保存深度。
        RHIBool32 depthClampEnable;
        /// 保存光栅化丢弃开关。
        RHIBool32 rasterizerDiscardEnable;
        /// 保存模式。
        RHIPolygonMode polygonMode;
        /// 保存剔除模式模式。
        RHICullModeFlags cullMode;
        /// 保存正面绕序。
        RHIFrontFace frontFace;
        /// 保存深度。
        RHIBool32 depthBiasEnable;
        /// 保存常量系数。
        float depthBiasConstantFactor;
        /// 保存深度。
        float depthBiasClamp;
        /// 保存系数。
        float depthBiasSlopeFactor;
        /// 保存行号宽度。
        float lineWidth;
    };

    /// 保存着色器所需的配置与运行数据。
    struct RHIPipelineShaderStageCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIPipelineShaderStageCreateFlags flags;
        /// 保存管线阶段。
        RHIShaderStageFlagBits stage;
        /// 持有着色器模块的引用或句柄。
        RHIShader* module;
        /// 持有名称的引用或句柄。
        const char* pName;
        /// 持有指针的引用或句柄。
        const RHISpecializationInfo* pSpecializationInfo;
    };

    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineTessellationStateCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIPipelineTessellationStateCreateFlags flags;
        /// 保存曲面细分 patch。
        uint32_t patchControlPoints;
    };

    /// 保存顶点输入状态所需的配置与运行数据。
    struct RHIPipelineVertexInputStateCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIPipelineVertexInputStateCreateFlags flags;
        /// 保存顶点。
        uint32_t vertexBindingDescriptionCount;
        /// 持有顶点的引用或句柄。
        const RHIVertexInputBindingDescription* pVertexBindingDescriptions;
        /// 保存顶点。
        uint32_t vertexAttributeDescriptionCount;
        /// 持有顶点的引用或句柄。
        const RHIVertexInputAttributeDescription* pVertexAttributeDescriptions;
    };

    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineViewportStateCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIPipelineViewportStateCreateFlags flags;
        /// 保存视口数量。
        uint32_t viewportCount;
        /// 持有视口的引用或句柄。
        const RHIViewport* pViewports;
        /// 保存裁剪矩形数量。
        uint32_t scissorCount;
        /// 持有指针裁剪矩形的引用或句柄。
        const RHIRect2D* pScissors;
    };

    /// 描述 RHIPushConstantRange 对应的 RHI 对象、范围或创建参数。
    struct RHIPushConstantRange
    {
        /// 保存管线阶段标志位。
        RHIShaderStageFlags stageFlags;
        /// 保存偏移集合。
        uint32_t offset;
        /// 保存尺寸。
        uint32_t size;
    };

    /// 描述 RHIQueueFamilyProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIQueueFamilyProperties
    {
        /// 保存队列标志位。
        RHIQueueFlags queueFlags;
        /// 保存队列数量。
        uint32_t queueCount;
        /// 保存时间戳。
        uint32_t timestampValidBits;
        /// 保存图像。
        RHIExtent3D minImageTransferGranularity;
    };

    /// 保存渲染 Pass所需的配置与运行数据。
    struct RHIRenderPassCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIRenderPassCreateFlags flags;
        /// 保存附件。
        uint32_t attachmentCount;
        /// 持有指针附件的引用或句柄。
        const RHIAttachmentDescription* pAttachments;
        /// 保存subpass数量。
        uint32_t subpassCount;
        /// 持有指针的引用或句柄。
        const RHISubpassDescription* pSubpasses;
        /// 保存数量。
        uint32_t dependencyCount;
        /// 持有指针的引用或句柄。
        const RHISubpassDependency* pDependencies;
    };

    /// 保存 RHISamplerCreateInfo 创建或提交所需的参数。
    struct RHISamplerCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHISamplerCreateFlags flags;
        /// 保存过滤模式。
        RHIFilter magFilter;
        /// 保存最小值过滤模式。
        RHIFilter minFilter;
        /// 保存mipmap模式集合。
        RHISamplerMipmapMode mipmapMode;
        /// 保存寻址模式模式。
        RHISamplerAddressMode addressModeU;
        /// 保存寻址模式模式。
        RHISamplerAddressMode addressModeV;
        /// 保存寻址模式模式。
        RHISamplerAddressMode addressModeW;
        /// 保存mip 层级LOD。
        float mipLodBias;
        /// 保存各向异性过滤开关。
        RHIBool32 anisotropyEnable;
        /// 保存最大值。
        float maxAnisotropy;
        /// 保存比较操作。
        RHIBool32 compareEnable;
        /// 保存比较操作。
        RHICompareOp compareOp;
        /// 保存最小值LOD。
        float minLod;
        /// 保存最大值LOD。
        float maxLod;
        /// 保存颜色。
        RHIBorderColor borderColor;
        /// 保存非归一化坐标。
        RHIBool32 unnormalizedCoordinates;
    };

    /// 保存 RHISemaphoreCreateInfo 创建或提交所需的参数。
    struct RHISemaphoreCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位集合。
        RHISemaphoreCreateFlags flags;
    };

    /// 保存 RHIShaderModuleCreateInfo 创建或提交所需的参数。
    struct RHIShaderModuleCreateInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存标志位。
        RHIShaderModuleCreateFlags flags;
        /// 保存代码。
        size_t codeSize;
        /// 持有代码的引用或句柄。
        const uint32_t* pCode;
    };

    /// 保存 RHISubmitInfo 创建或提交所需的参数。
    struct RHISubmitInfo
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 保存等待条件信号量数量集合。
        uint32_t waitSemaphoreCount;
        /// 持有等待条件信号量的引用或句柄。
        RHISemaphore** pWaitSemaphores;
        /// 持有等待条件目标管线阶段掩码的引用或句柄。
        const RHIPipelineStageFlags* pWaitDstStageMask;
        /// 保存命令缓冲区。
        uint32_t commandBufferCount;
        /// 持有命令的引用或句柄。
        RHICommandBuffer* const* pCommandBuffers;
        /// 保存信号信号量数量集合。
        uint32_t signalSemaphoreCount;
        /// 持有信号信号量的引用或句柄。
        const RHISemaphore** pSignalSemaphores;
    };

    /// 描述 RHISubpassDependency 对应的 RHI 对象、范围或创建参数。
    struct RHISubpassDependency
    {
        /// 保存subpass。
        uint32_t srcSubpass;
        /// 保存目标subpass。
        uint32_t dstSubpass;
        /// 保存管线阶段掩码。
        RHIPipelineStageFlags srcStageMask;
        /// 保存目标管线阶段掩码。
        RHIPipelineStageFlags dstStageMask;
        /// 保存访问标志掩码。
        RHIAccessFlags srcAccessMask;
        /// 保存目标访问标志掩码。
        RHIAccessFlags dstAccessMask;
        /// 保存标志位。
        RHIDependencyFlags dependencyFlags;
    };

    /// 描述 RHISubpassDescription 对应的 RHI 对象、范围或创建参数。
    struct RHISubpassDescription
    {
        /// 保存标志位。
        RHISubpassDescriptionFlags flags;
        /// 保存管线。
        RHIPipelineBindPoint pipelineBindPoint;
        /// 保存输入附件。
        uint32_t inputAttachmentCount;
        /// 持有输入的引用或句柄。
        const RHIAttachmentReference* pInputAttachments;
        /// 保存附件。
        uint32_t colorAttachmentCount;
        /// 持有指针附件的引用或句柄。
        const RHIAttachmentReference* pColorAttachments;
        /// 持有指针附件的引用或句柄。
        const RHIAttachmentReference* pResolveAttachments;
        /// 持有附件的引用或句柄。
        const RHIAttachmentReference* pDepthStencilAttachment;
        /// 保存附件。
        uint32_t preserveAttachmentCount;
        /// 持有指针附件的引用或句柄。
        const uint32_t* pPreserveAttachments;
    };

    /// 描述 RHIWriteDescriptorSet 对应的 RHI 对象、范围或创建参数。
    struct RHIWriteDescriptorSet
    {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 持有目标的引用或句柄。
        RHIDescriptorSet* dstSet;
        /// 保存目标绑定。
        uint32_t dstBinding;
        /// 保存数组。
        uint32_t dstArrayElement;
        /// 保存描述符。
        uint32_t descriptorCount;
        /// 保存描述符类型。
        RHIDescriptorType descriptorType;
        /// 持有图像的引用或句柄。
        RHIDescriptorImageInfo* pImageInfo = nullptr;
        /// 持有缓冲区的引用或句柄。
        RHIDescriptorBufferInfo* pBufferInfo = nullptr;
        /// 持有纹素缓冲区图像视图的引用或句柄。
        RHIBufferView* pTexelBufferView = nullptr;
    };

    /// 描述 RHIAttachmentReference 对应的 RHI 对象、范围或创建参数。
    struct RHIAttachmentReference
    {
        /// 保存附件。
        uint32_t attachment;
        /// 保存布局。
        RHIImageLayout layout;
    };

    /// 描述 RHIPipelineColorBlendAttachmentState 对应的 RHI 对象、范围或创建参数。
    struct RHIPipelineColorBlendAttachmentState
    {
        /// 保存混合。
        RHIBool32 blendEnable;
        /// 保存混合系数。
        RHIBlendFactor srcColorBlendFactor;
        /// 保存目标混合系数。
        RHIBlendFactor dstColorBlendFactor;
        /// 保存混合操作类型。
        RHIBlendOp colorBlendOp;
        /// 保存透明度混合系数。
        RHIBlendFactor srcAlphaBlendFactor;
        /// 保存目标透明度混合系数。
        RHIBlendFactor dstAlphaBlendFactor;
        /// 保存透明度混合操作类型。
        RHIBlendOp alphaBlendOp;
        /// 保存写入标志掩码。
        RHIColorComponentFlags colorWriteMask;
    };

    /// 描述 RHIRect2D 对应的 RHI 对象、范围或创建参数。
    struct RHIRect2D
    {
        /// 保存偏移集合。
        RHIOffset2D offset;
        /// 保存范围。
        RHIExtent2D extent;
    };

    /// 保存 RHISpecializationInfo 创建或提交所需的参数。
    struct RHISpecializationInfo
    {
        /// 保存映射表。
        uint32_t mapEntryCount;
        /// 持有映射表的引用或句柄。
        const RHISpecializationMapEntry** pMapEntries;
        /// 保存数据。
        size_t dataSize;
        /// 持有数据的引用或句柄。
        const void* pData;
    };

    /// 描述 RHIVertexInputAttributeDescription 对应的 RHI 对象、范围或创建参数。
    struct RHIVertexInputAttributeDescription
    {
        /// 保存属性位置。
        uint32_t location;
        /// 保存绑定。
        uint32_t binding;
        /// 保存格式。
        RHIFormat format;
        /// 保存偏移集合。
        uint32_t offset;
    };

    /// 描述 RHIVertexInputBindingDescription 对应的 RHI 对象、范围或创建参数。
    struct RHIVertexInputBindingDescription
    {
        /// 保存绑定。
        uint32_t binding;
        /// 保存步长。
        uint32_t stride;
        /// 保存输入。
        RHIVertexInputRate inputRate;
    };

    /// 描述 RHIViewport 对应的 RHI 对象、范围或创建参数。
    struct RHIViewport
    {
        /// 保存X 轴分量。
        float x;
        /// 保存Y 轴分量。
        float y;
        /// 保存宽度。
        float width;
        /// 保存高度。
        float height;
        /// 保存最小值。
        float minDepth;
        /// 保存最大值。
        float maxDepth;
    };

    /// 保存渲染 Pass所需的配置与运行数据。
    struct RHIRenderPassBeginInfo {
        /// 保存类型。
        RHIStructureType sType;
        /// 持有下一个值的引用或句柄。
        const void* pNext;
        /// 持有RenderPass的引用或句柄。
        RHIRenderPass* renderPass;
        /// 持有帧缓冲的引用或句柄。
        RHIFramebuffer* framebuffer;
        /// 保存渲染。
        RHIRect2D renderArea;
        /// 保存数值。
        uint32_t clearValueCount;
        /// 持有清除参数的引用或句柄。
        const RHIClearValue* pClearValues;
    };

    /// 描述 RHIClearDepthStencilValue 对应的 RHI 对象、范围或创建参数。
    struct RHIClearDepthStencilValue {
        /// 保存深度。
        float depth;
        /// 保存模板测试。
        uint32_t stencil;
    };

    union RHIClearColorValue {
        float float32[4];
        int32_t int32[4];
        uint32_t uint32[4];
    };

    union RHIClearValue {
        RHIClearColorValue color;
        RHIClearDepthStencilValue depthStencil;
    };

    /// 描述 RHIClearRect 对应的 RHI 对象、范围或创建参数。
    struct RHIClearRect {
        /// 保存矩形。
        RHIRect2D rect;
        /// 保存数组。
        uint32_t baseArrayLayer;
        /// 保存图层数量。
        uint32_t layerCount;
    };

    /// 描述 RHIClearAttachment 对应的 RHI 对象、范围或创建参数。
    struct RHIClearAttachment {
        /// 保存宽高比掩码。
        RHIImageAspectFlags aspectMask;
        /// 保存附件。
        uint32_t colorAttachment;
        /// 保存数值。
        RHIClearValue clearValue;
    };

    /// 保存 RHISwapChainDesc 创建或提交所需的参数。
    struct RHISwapChainDesc
    {
        /// 保存范围。
        RHIExtent2D extent;
        /// 保存图像。
        RHIFormat   image_format;
        /// 持有视口的引用或句柄。
        RHIViewport* viewport;
        /// 持有裁剪矩形的引用或句柄。
        RHIRect2D* scissor;
        /// 持有图像的引用或句柄。
        std::vector<RHIImageView*> imageViews;
    };

    /// 保存图像所需的配置与运行数据。
    struct RHIDepthImageDesc
    {
        /// 持有Vulkan 对象原生句柄的引用或句柄。
        RHIImage* depth_image = VK_NULL_HANDLE;
        /// 持有Vulkan 对象原生句柄的引用或句柄。
        RHIImageView* depth_image_view = VK_NULL_HANDLE;
        /// 保存图像。
        RHIFormat        depth_image_format;
    };

    /// 封装 QueueFamilyIndices 类型相关的数据和操作。
    struct QueueFamilyIndices
    {
        /// 保存图形队列队列族。
        std::optional<uint32_t> graphics_family;
        /// 保存呈现模式队列族。
        std::optional<uint32_t> present_family;
        /// 保存计算管线队列族。
        std::optional<uint32_t> m_compute_family;

        /// 检查complete 数据。
        bool isComplete() { return graphics_family.has_value() && present_family.has_value() && m_compute_family.has_value();; }
    };

    /// 封装 SwapChainSupportDetails 类型相关的数据和操作。
    struct SwapChainSupportDetails
    {
        /// 保存表面能力。
        VkSurfaceCapabilitiesKHR        capabilities;
        /// 保存表面格式集合。
        std::vector<VkSurfaceFormatKHR> formats;
        /// 保存呈现模式集合。
        std::vector<VkPresentModeKHR>   presentModes;
    };
}
