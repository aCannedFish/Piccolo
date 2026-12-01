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
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的srcAccessMask 数据。
        RHIAccessFlags srcAccessMask;
        /// 保存当前对象使用的dstAccessMask 数据。
        RHIAccessFlags dstAccessMask;
    };

    /// 描述 RHICopyDescriptorSet 对应的 RHI 对象、范围或创建参数。
    struct RHICopyDescriptorSet {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 引用当前流程使用的srcSet 数据。
        RHIDescriptorSet* srcSet;
        /// 保存当前对象使用的srcBinding 数据。
        uint32_t srcBinding;
        /// 保存当前对象使用的数组。
        uint32_t srcArrayElement;
        /// 引用当前流程使用的dstSet 数据。
        RHIDescriptorSet* dstSet;
        /// 保存当前对象使用的dstBinding 数据。
        uint32_t dstBinding;
        /// 保存当前对象使用的数组。
        uint32_t dstArrayElement;
        /// 保存当前对象使用的描述符。
        uint32_t descriptorCount;
    };

    /// 保存图像所需的配置与运行数据。
    struct RHIDescriptorImageInfo {
        /// 引用当前流程使用的sampler 数据。
        RHISampler* sampler;
        /// 引用当前流程使用的图像。
        RHIImageView* imageView;
        /// 保存当前对象使用的图像布局。
        RHIImageLayout imageLayout;
    };

    /// 保存缓冲区所需的配置与运行数据。
    struct RHIDescriptorBufferInfo {
        /// 引用当前流程使用的缓冲区。
        RHIBuffer* buffer;
        /// 保存当前对象使用的offset 数据。
        RHIDeviceSize offset;
        /// 保存当前对象使用的range 数据。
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
        /// 保存当前对象使用的constantID 数据。
        uint32_t constantID;
        /// 保存当前对象使用的offset 数据。
        uint32_t offset;
        /// 保存当前对象使用的size 数据。
        size_t size;
    };

    /// 描述 RHIBufferMemoryBarrier 对应的 RHI 对象、范围或创建参数。
    struct RHIBufferMemoryBarrier {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的srcAccessMask 数据。
        RHIAccessFlags srcAccessMask;
        /// 保存当前对象使用的dstAccessMask 数据。
        RHIAccessFlags dstAccessMask;
        /// 保存当前对象使用的索引。
        uint32_t srcQueueFamilyIndex;
        /// 保存当前对象使用的索引。
        uint32_t dstQueueFamilyIndex;
        /// 引用当前流程使用的缓冲区。
        RHIBuffer* buffer;
        /// 保存当前对象使用的offset 数据。
        RHIDeviceSize offset;
        /// 保存当前对象使用的size 数据。
        RHIDeviceSize size;
    };

    /// 描述 RHIImageSubresourceRange 对应的 RHI 对象、范围或创建参数。
    struct RHIImageSubresourceRange {
        /// 保存当前对象使用的aspectMask 数据。
        RHIImageAspectFlags aspectMask;
        /// 保存当前对象使用的关卡。
        uint32_t baseMipLevel;
        /// 保存当前对象使用的关卡。
        uint32_t levelCount;
        /// 保存当前对象使用的数组。
        uint32_t baseArrayLayer;
        /// 保存当前对象使用的layerCount 数据。
        uint32_t layerCount;
    };

    /// 描述 RHIImageMemoryBarrier 对应的 RHI 对象、范围或创建参数。
    struct RHIImageMemoryBarrier {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的srcAccessMask 数据。
        RHIAccessFlags srcAccessMask;
        /// 保存当前对象使用的dstAccessMask 数据。
        RHIAccessFlags dstAccessMask;
        /// 保存当前对象使用的布局。
        RHIImageLayout oldLayout;
        /// 保存当前对象使用的布局。
        RHIImageLayout newLayout;
        /// 保存当前对象使用的索引。
        uint32_t  srcQueueFamilyIndex;
        /// 保存当前对象使用的索引。
        uint32_t  dstQueueFamilyIndex;
        /// 引用当前流程使用的图像。
        RHIImage* image;
        /// 保存当前对象使用的subresourceRange 数据。
        RHIImageSubresourceRange subresourceRange;
    };

    /// 描述 RHIExtent2D 对应的 RHI 对象、范围或创建参数。
    struct RHIExtent2D {
        /// 保存当前对象使用的width 数据。
        uint32_t width;
        /// 保存当前对象使用的height 数据。
        uint32_t height;
    };

    /// 描述 RHIExtent3D 对应的 RHI 对象、范围或创建参数。
    struct RHIExtent3D {
        /// 保存当前对象使用的width 数据。
        uint32_t width;
        /// 保存当前对象使用的height 数据。
        uint32_t height;
        /// 保存当前对象使用的depth 数据。
        uint32_t depth;
    };

    /// 保存 RHIApplicationInfo 创建或提交所需的参数。
    struct RHIApplicationInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 引用当前流程使用的pApplicationName 数据。
        const char* pApplicationName;
        /// 保存当前对象使用的applicationVersion 数据。
        uint32_t applicationVersion;
        /// 引用当前流程使用的随机数引擎。
        const char* pEngineName;
        /// 保存当前对象使用的随机数引擎。
        uint32_t engineVersion;
        /// 保存当前对象使用的apiVersion 数据。
        uint32_t apiVersion;
    };

    /// 描述 RHIAttachmentDescription 对应的 RHI 对象、范围或创建参数。
    struct RHIAttachmentDescription
    {
        /// 保存当前对象使用的flags 数据。
        RHIAttachmentDescriptionFlags flags;
        /// 保存当前对象使用的format 数据。
        RHIFormat format;
        /// 保存当前对象使用的samples 数据。
        RHISampleCountFlagBits samples;
        /// 保存当前对象使用的loadOp 数据。
        RHIAttachmentLoadOp loadOp;
        /// 保存当前对象使用的storeOp 数据。
        RHIAttachmentStoreOp storeOp;
        /// 保存当前对象使用的stencilLoadOp 数据。
        RHIAttachmentLoadOp stencilLoadOp;
        /// 保存当前对象使用的stencilStoreOp 数据。
        RHIAttachmentStoreOp stencilStoreOp;
        /// 保存当前对象使用的布局。
        RHIImageLayout initialLayout;
        /// 保存当前对象使用的布局。
        RHIImageLayout finalLayout;
    };

    /// 描述 RHIBufferCopy 对应的 RHI 对象、范围或创建参数。
    struct RHIBufferCopy
    {
        /// 保存当前对象使用的srcOffset 数据。
        RHIDeviceSize srcOffset;
        /// 保存当前对象使用的dstOffset 数据。
        RHIDeviceSize dstOffset;
        /// 保存当前对象使用的size 数据。
        RHIDeviceSize size;
    };

    /// 保存 RHIBufferCreateInfo 创建或提交所需的参数。
    struct RHIBufferCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIBufferCreateFlags flags;
        /// 保存当前对象使用的size 数据。
        RHIDeviceSize size;
        /// 保存当前对象使用的usage 数据。
        RHIBufferUsageFlags usage;
        /// 保存当前对象使用的sharingMode 数据。
        RHISharingMode sharingMode;
        /// 保存当前对象使用的索引。
        uint32_t queueFamilyIndexCount;
        /// 引用当前流程使用的pQueueFamilyIndices 数据。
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
        /// 保存当前对象使用的aspectMask 数据。
        RHIImageAspectFlags aspectMask;
        /// 保存当前对象使用的关卡。
        uint32_t mipLevel;
        /// 保存当前对象使用的数组。
        uint32_t baseArrayLayer;
        /// 保存当前对象使用的layerCount 数据。
        uint32_t layerCount;
    };

    /// 描述 RHIBufferImageCopy 对应的 RHI 对象、范围或创建参数。
    struct RHIBufferImageCopy
    {
        /// 保存当前对象使用的缓冲区。
        RHIDeviceSize bufferOffset;
        /// 保存当前对象使用的缓冲区。
        uint32_t bufferRowLength;
        /// 保存当前对象使用的缓冲区图像。
        uint32_t bufferImageHeight;
        /// 保存当前对象使用的图像。
        RHIImageSubresourceLayers imageSubresource;
        /// 保存当前流程维护的图像集合。
        RHIOffset3D imageOffset;
        /// 保存当前对象使用的图像范围。
        RHIExtent3D imageExtent;
    };

    /// 保存缓冲区所需的配置与运行数据。
    struct RHICommandBufferAllocateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 引用当前流程使用的命令。
        RHICommandPool* commandPool;
        /// 保存当前对象使用的关卡。
        RHICommandBufferLevel level;
        /// 保存当前对象使用的命令缓冲区。
        uint32_t commandBufferCount;
    };

    /// 保存缓冲区所需的配置与运行数据。
    struct RHICommandBufferBeginInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHICommandBufferUsageFlags flags;
        /// 引用当前流程使用的pInheritanceInfo 数据。
        const RHICommandBufferInheritanceInfo* pInheritanceInfo;
    };

    /// 保存缓冲区所需的配置与运行数据。
    struct RHICommandBufferInheritanceInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 引用当前流程使用的渲染渲染 Pass。
        RHIRenderPass* renderPass;
        /// 保存当前对象使用的subpass 数据。
        uint32_t subpass;
        /// 引用当前流程使用的帧缓冲。
        RHIFramebuffer* framebuffer;
        /// 保存当前对象使用的occlusionQueryEnable 数据。
        RHIBool32 occlusionQueryEnable;
        /// 保存当前对象使用的queryFlags 数据。
        RHIQueryControlFlags queryFlags;
        /// 保存当前对象使用的管线。
        RHIQueryPipelineStatisticFlags pipelineStatistics;
    };

    /// 保存 RHICommandPoolCreateInfo 创建或提交所需的参数。
    struct RHICommandPoolCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHICommandPoolCreateFlags flags;
        /// 保存当前对象使用的索引。
        uint32_t queueFamilyIndex;
    };

    /// 描述 RHIDescriptorPoolSize 对应的 RHI 对象、范围或创建参数。
    struct RHIDescriptorPoolSize
    {
        /// 保存当前对象使用的类型。
        RHIDescriptorType type;
        /// 保存当前对象使用的描述符。
        uint32_t descriptorCount;
    };

    /// 保存 RHIDescriptorPoolCreateInfo 创建或提交所需的参数。
    struct RHIDescriptorPoolCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIDescriptorPoolCreateFlags flags;
        /// 保存当前对象使用的maxSets 数据。
        uint32_t maxSets;
        /// 保存当前对象使用的poolSizeCount 数据。
        uint32_t poolSizeCount;
        /// 引用当前流程使用的pPoolSizes 数据。
        const RHIDescriptorPoolSize* pPoolSizes;
    };

    /// 保存 RHIDescriptorSetAllocateInfo 创建或提交所需的参数。
    struct RHIDescriptorSetAllocateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 引用当前流程使用的描述符。
        RHIDescriptorPool* descriptorPool;
        /// 保存当前对象使用的描述符。
        uint32_t descriptorSetCount;
        /// 引用当前流程使用的pSetLayouts 数据。
        const RHIDescriptorSetLayout* const* pSetLayouts;
    };

    /// 描述 RHIDescriptorSetLayoutBinding 对应的 RHI 对象、范围或创建参数。
    struct RHIDescriptorSetLayoutBinding
    {
        /// 保存当前对象使用的binding 数据。
        uint32_t binding;
        /// 保存当前对象使用的描述符类型。
        RHIDescriptorType descriptorType;
        /// 保存当前对象使用的描述符。
        uint32_t descriptorCount;
        /// 保存当前对象使用的stageFlags 数据。
        RHIShaderStageFlags stageFlags;
        /// 引用当前流程使用的nullptr 数据。
        RHISampler* const* pImmutableSamplers = nullptr;
    };

    /// 保存布局所需的配置与运行数据。
    struct RHIDescriptorSetLayoutCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIDescriptorSetLayoutCreateFlags flags;
        /// 保存当前对象使用的bindingCount 数据。
        uint32_t bindingCount;
        /// 引用当前流程使用的pBindings 数据。
        const RHIDescriptorSetLayoutBinding* pBindings;
    };

    /// 保存 RHIDeviceCreateInfo 创建或提交所需的参数。
    struct RHIDeviceCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIDeviceCreateFlags flags;
        /// 保存当前对象使用的queueCreateInfoCount 数据。
        uint32_t queueCreateInfoCount;
        /// 引用当前流程使用的pQueueCreateInfos 数据。
        const RHIDeviceQueueCreateInfo** pQueueCreateInfos;
        /// 保存当前对象使用的enabledLayerCount 数据。
        uint32_t enabledLayerCount;
        /// 引用当前流程使用的ppEnabledLayerNames 数据。
        const char* const* ppEnabledLayerNames;
        /// 保存当前对象使用的enabledExtensionCount 数据。
        uint32_t enabledExtensionCount;
        /// 引用当前流程使用的ppEnabledExtensionNames 数据。
        const char* const* ppEnabledExtensionNames;
        /// 引用当前流程使用的pEnabledFeatures 数据。
        const RHIPhysicalDeviceFeatures** pEnabledFeatures;
    };

    /// 保存 RHIDeviceQueueCreateInfo 创建或提交所需的参数。
    struct RHIDeviceQueueCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIDeviceQueueCreateFlags flags;
        /// 保存当前对象使用的索引。
        uint32_t queueFamilyIndex;
        /// 保存当前对象使用的queueCount 数据。
        uint32_t queueCount;
        /// 引用当前流程使用的pQueuePriorities 数据。
        const float* pQueuePriorities;
    };

    /// 描述 RHIExtensionProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIExtensionProperties
    {
        char extensionName[RHI_MAX_EXTENSION_NAME_SIZE];
        /// 保存当前对象使用的specVersion 数据。
        uint32_t specVersion;
    };

    /// 保存 RHIFenceCreateInfo 创建或提交所需的参数。
    struct RHIFenceCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIFenceCreateFlags flags;
    };

    /// 描述 RHIFormatProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIFormatProperties
    {
        /// 保存当前对象使用的linearTilingFeatures 数据。
        RHIFormatFeatureFlags linearTilingFeatures;
        /// 保存当前对象使用的optimalTilingFeatures 数据。
        RHIFormatFeatureFlags optimalTilingFeatures;
        /// 保存当前对象使用的缓冲区。
        RHIFormatFeatureFlags bufferFeatures;
    };

    /// 保存 RHIFramebufferCreateInfo 创建或提交所需的参数。
    struct RHIFramebufferCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIFramebufferCreateFlags flags;
        /// 引用当前流程使用的渲染渲染 Pass。
        RHIRenderPass* renderPass;
        /// 保存当前对象使用的附件。
        uint32_t attachmentCount;
        /// 引用当前流程使用的pAttachments 数据。
        RHIImageView* const* pAttachments;
        /// 保存当前对象使用的width 数据。
        uint32_t width;
        /// 保存当前对象使用的height 数据。
        uint32_t height;
        /// 保存当前对象使用的layers 数据。
        uint32_t layers;
    };

    /// 保存管线所需的配置与运行数据。
    struct RHIGraphicsPipelineCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIPipelineCreateFlags flags;
        /// 保存当前对象使用的stageCount 数据。
        uint32_t stageCount;
        /// 引用当前流程使用的pStages 数据。
        const RHIPipelineShaderStageCreateInfo* pStages;
        /// 引用当前流程使用的顶点输入状态。
        const RHIPipelineVertexInputStateCreateInfo* pVertexInputState;
        /// 引用当前流程使用的输入状态。
        const RHIPipelineInputAssemblyStateCreateInfo* pInputAssemblyState;
        /// 引用当前流程使用的状态。
        const RHIPipelineTessellationStateCreateInfo* pTessellationState;
        /// 引用当前流程使用的状态。
        const RHIPipelineViewportStateCreateInfo* pViewportState;
        /// 引用当前流程使用的状态。
        const RHIPipelineRasterizationStateCreateInfo* pRasterizationState;
        /// 引用当前流程使用的状态。
        const RHIPipelineMultisampleStateCreateInfo* pMultisampleState;
        /// 引用当前流程使用的状态。
        const RHIPipelineDepthStencilStateCreateInfo* pDepthStencilState;
        /// 引用当前流程使用的状态。
        const RHIPipelineColorBlendStateCreateInfo* pColorBlendState;
        /// 引用当前流程使用的状态。
        const RHIPipelineDynamicStateCreateInfo* pDynamicState;
        /// 引用当前流程使用的布局。
        RHIPipelineLayout* layout;
        /// 引用当前流程使用的渲染渲染 Pass。
        RHIRenderPass* renderPass;
        /// 保存当前对象使用的subpass 数据。
        uint32_t subpass;
        /// 引用当前流程使用的管线。
        RHIPipeline* basePipelineHandle;
        /// 保存当前对象使用的管线索引。
        int32_t basePipelineIndex;
    };

    /// 保存管线所需的配置与运行数据。
    struct RHIComputePipelineCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIPipelineCreateFlags flags;
        /// 引用当前流程使用的pStages 数据。
        RHIPipelineShaderStageCreateInfo* pStages;
        /// 引用当前流程使用的布局。
        RHIPipelineLayout* layout;
        /// 引用当前流程使用的管线。
        RHIPipeline* basePipelineHandle;
        /// 保存当前对象使用的管线索引。
        int32_t basePipelineIndex;
    };

    /// 描述 RHIImageBlit 对应的 RHI 对象、范围或创建参数。
    struct RHIImageBlit
    {
        /// 保存当前对象使用的srcSubresource 数据。
        RHIImageSubresourceLayers srcSubresource;
        RHIOffset3D srcOffsets[2];
        /// 保存当前对象使用的dstSubresource 数据。
        RHIImageSubresourceLayers dstSubresource;
        RHIOffset3D dstOffsets[2];
    };

    /// 保存 RHIImageCreateInfo 创建或提交所需的参数。
    struct RHIImageCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIImageCreateFlags flags;
        /// 保存当前对象使用的图像类型。
        RHIImageType imageType;
        /// 保存当前对象使用的format 数据。
        RHIFormat format;
        /// 保存当前对象使用的范围。
        RHIExtent3D extent;
        /// 保存当前对象使用的mipLevels 数据。
        uint32_t mipLevels;
        /// 保存当前对象使用的数组。
        uint32_t arrayLayers;
        /// 保存当前对象使用的samples 数据。
        RHISampleCountFlagBits samples;
        /// 保存当前对象使用的tiling 数据。
        RHIImageTiling tiling;
        /// 保存当前对象使用的usage 数据。
        RHIImageUsageFlags usage;
        /// 保存当前对象使用的sharingMode 数据。
        RHISharingMode sharingMode;
        /// 保存当前对象使用的索引。
        uint32_t queueFamilyIndexCount;
        /// 引用当前流程使用的pQueueFamilyIndices 数据。
        const uint32_t* pQueueFamilyIndices;
        /// 保存当前对象使用的布局。
        RHIImageLayout initialLayout;
    };

    /// 描述 RHIImageFormatProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIImageFormatProperties
    {
        /// 保存当前对象使用的范围。
        RHIExtent3D maxExtent;
        /// 保存当前对象使用的maxMipLevels 数据。
        uint32_t maxMipLevels;
        /// 保存当前对象使用的数组。
        uint32_t maxArrayLayers;
        /// 保存当前对象使用的sampleCounts 数据。
        RHISampleCountFlags sampleCounts;
        /// 保存当前对象使用的资源。
        RHIDeviceSize maxResourceSize;
    };

    /// 描述 RHIComponentMapping 对应的 RHI 对象、范围或创建参数。
    struct RHIComponentMapping
    {
        /// 保存当前对象使用的r 数据。
        RHIComponentSwizzle r;
        /// 保存当前对象使用的g 数据。
        RHIComponentSwizzle g;
        /// 保存当前对象使用的b 数据。
        RHIComponentSwizzle b;
        /// 保存当前对象使用的a 数据。
        RHIComponentSwizzle a;
    };

    /// 保存 RHIImageViewCreateInfo 创建或提交所需的参数。
    struct RHIImageViewCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIImageViewCreateFlags flags;
        /// 引用当前流程使用的图像。
        RHIImage* image;
        /// 保存当前对象使用的类型。
        RHIImageViewType viewType;
        /// 保存当前对象使用的format 数据。
        RHIFormat format;
        /// 保存当前对象使用的components 数据。
        RHIComponentMapping components;
        /// 保存当前对象使用的subresourceRange 数据。
        RHIImageSubresourceRange subresourceRange;
    };

    /// 保存 RHIInstanceCreateInfo 创建或提交所需的参数。
    struct RHIInstanceCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIInstanceCreateFlags flags;
        /// 引用当前流程使用的pApplicationInfo 数据。
        const RHIApplicationInfo** pApplicationInfo;
        /// 保存当前对象使用的enabledLayerCount 数据。
        uint32_t enabledLayerCount;
        /// 引用当前流程使用的ppEnabledLayerNames 数据。
        const char* const* ppEnabledLayerNames;
        /// 保存当前对象使用的enabledExtensionCount 数据。
        uint32_t enabledExtensionCount;
        /// 引用当前流程使用的ppEnabledExtensionNames 数据。
        const char* const* ppEnabledExtensionNames;
    };

    /// 描述 RHILayerProperties 对应的 RHI 对象、范围或创建参数。
    struct RHILayerProperties
    {
        char layerName[RHI_MAX_EXTENSION_NAME_SIZE];
        /// 保存当前对象使用的specVersion 数据。
        uint32_t specVersion;
        /// 保存当前对象使用的implementationVersion 数据。
        uint32_t implementationVersion;
        char description[RHI_MAX_DESCRIPTION_SIZE];
    };

    /// 保存 RHIMemoryAllocateInfo 创建或提交所需的参数。
    struct RHIMemoryAllocateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的allocationSize 数据。
        RHIDeviceSize allocationSize;
        /// 保存当前对象使用的内存类型索引。
        uint32_t memoryTypeIndex;
    };

    /// 描述 RHIMemoryHeap 对应的 RHI 对象、范围或创建参数。
    struct RHIMemoryHeap
    {
        /// 保存当前对象使用的size 数据。
        RHIDeviceSize size;
        /// 保存当前对象使用的flags 数据。
        RHIMemoryHeapFlags flags;
    };

    /// 描述 RHIMemoryRequirements 对应的 RHI 对象、范围或创建参数。
    struct RHIMemoryRequirements
    {
        /// 保存当前对象使用的size 数据。
        RHIDeviceSize size;
        /// 保存当前对象使用的alignment 数据。
        RHIDeviceSize alignment;
        /// 保存当前对象使用的内存类型。
        uint32_t memoryTypeBits;
    };

    /// 描述 RHIMemoryType 对应的 RHI 对象、范围或创建参数。
    struct RHIMemoryType
    {
        /// 保存当前对象使用的propertyFlags 数据。
        RHIMemoryPropertyFlags propertyFlags;
        /// 保存当前对象使用的索引。
        uint32_t heapIndex;
    };

    /// 描述 RHIPhysicalDeviceFeatures 对应的 RHI 对象、范围或创建参数。
    struct RHIPhysicalDeviceFeatures
    {
        /// 保存当前对象使用的缓冲区。
        RHIBool32 robustBufferAccess;
        /// 保存当前对象使用的索引。
        RHIBool32 fullDrawIndexUint32;
        /// 保存当前对象使用的图像数组。
        RHIBool32 imageCubeArray;
        /// 保存当前对象使用的independentBlend 数据。
        RHIBool32 independentBlend;
        /// 保存当前对象使用的着色器。
        RHIBool32 geometryShader;
        /// 保存当前对象使用的着色器。
        RHIBool32 tessellationShader;
        /// 保存当前对象使用的sampleRateShading 数据。
        RHIBool32 sampleRateShading;
        /// 保存当前对象使用的dualSrcBlend 数据。
        RHIBool32 dualSrcBlend;
        /// 保存当前对象使用的logicOp 数据。
        RHIBool32 logicOp;
        /// 保存当前对象使用的multiDrawIndirect 数据。
        RHIBool32 multiDrawIndirect;
        /// 保存当前对象使用的实例。
        RHIBool32 drawIndirectFirstInstance;
        /// 保存当前对象使用的depthClamp 数据。
        RHIBool32 depthClamp;
        /// 保存当前对象使用的depthBiasClamp 数据。
        RHIBool32 depthBiasClamp;
        /// 保存当前对象使用的fillModeNonSolid 数据。
        RHIBool32 fillModeNonSolid;
        /// 保存当前对象使用的depthBounds 数据。
        RHIBool32 depthBounds;
        /// 保存当前对象使用的wideLines 数据。
        RHIBool32 wideLines;
        /// 保存当前对象使用的largePoints 数据。
        RHIBool32 largePoints;
        /// 保存当前对象使用的alphaToOne 数据。
        RHIBool32 alphaToOne;
        /// 保存当前对象使用的multiViewport 数据。
        RHIBool32 multiViewport;
        /// 保存当前对象使用的samplerAnisotropy 数据。
        RHIBool32 samplerAnisotropy;
        /// 保存当前对象使用的纹理。
        RHIBool32 textureCompressionETC2;
        /// 保存当前对象使用的纹理。
        RHIBool32 textureCompressionASTC_LDR;
        /// 保存当前对象使用的纹理。
        RHIBool32 textureCompressionBC;
        /// 保存当前对象使用的occlusionQueryPrecise 数据。
        RHIBool32 occlusionQueryPrecise;
        /// 保存当前对象使用的管线。
        RHIBool32 pipelineStatisticsQuery;
        /// 保存当前对象使用的顶点管线。
        RHIBool32 vertexPipelineStoresAndAtomics;
        /// 保存当前对象使用的fragmentStoresAndAtomics 数据。
        RHIBool32 fragmentStoresAndAtomics;
        /// 保存当前对象使用的着色器。
        RHIBool32 shaderTessellationAndGeometryPointSize;
        /// 保存当前对象使用的着色器图像。
        RHIBool32 shaderImageGatherExtended;
        /// 保存当前对象使用的着色器图像。
        RHIBool32 shaderStorageImageExtendedFormats;
        /// 保存当前对象使用的着色器图像。
        RHIBool32 shaderStorageImageMultisample;
        /// 保存当前对象使用的着色器图像。
        RHIBool32 shaderStorageImageReadWithoutFormat;
        /// 保存当前对象使用的着色器图像。
        RHIBool32 shaderStorageImageWriteWithoutFormat;
        /// 保存当前对象使用的着色器缓冲区数组。
        RHIBool32 shaderUniformBufferArrayDynamicIndexing;
        /// 保存当前对象使用的着色器图像数组。
        RHIBool32 shaderSampledImageArrayDynamicIndexing;
        /// 保存当前对象使用的着色器缓冲区数组。
        RHIBool32 shaderStorageBufferArrayDynamicIndexing;
        /// 保存当前对象使用的着色器图像数组。
        RHIBool32 shaderStorageImageArrayDynamicIndexing;
        /// 保存当前对象使用的着色器片段。
        RHIBool32 shaderClipDistance;
        /// 保存当前对象使用的着色器。
        RHIBool32 shaderCullDistance;
        /// 保存当前对象使用的着色器。
        RHIBool32 shaderFloat64;
        /// 保存当前对象使用的着色器。
        RHIBool32 shaderInt64;
        /// 保存当前对象使用的着色器。
        RHIBool32 shaderInt16;
        /// 保存当前对象使用的着色器资源。
        RHIBool32 shaderResourceResidency;
        /// 保存当前对象使用的着色器资源。
        RHIBool32 shaderResourceMinLod;
        /// 保存当前对象使用的sparseBinding 数据。
        RHIBool32 sparseBinding;
        /// 保存当前对象使用的缓冲区。
        RHIBool32 sparseResidencyBuffer;
        /// 保存当前对象使用的sparseResidencyImage2D 数据。
        RHIBool32 sparseResidencyImage2D;
        /// 保存当前对象使用的sparseResidencyImage3D 数据。
        RHIBool32 sparseResidencyImage3D;
        /// 保存当前对象使用的sparseResidency2Samples 数据。
        RHIBool32 sparseResidency2Samples;
        /// 保存当前对象使用的sparseResidency4Samples 数据。
        RHIBool32 sparseResidency4Samples;
        /// 保存当前对象使用的sparseResidency8Samples 数据。
        RHIBool32 sparseResidency8Samples;
        /// 保存当前对象使用的sparseResidency16Samples 数据。
        RHIBool32 sparseResidency16Samples;
        /// 保存当前对象使用的sparseResidencyAliased 数据。
        RHIBool32 sparseResidencyAliased;
        /// 保存当前对象使用的variableMultisampleRate 数据。
        RHIBool32 variableMultisampleRate;
        /// 保存当前对象使用的inheritedQueries 数据。
        RHIBool32 inheritedQueries;
    };

    /// 描述 RHIPhysicalDeviceLimits 对应的 RHI 对象、范围或创建参数。
    struct RHIPhysicalDeviceLimits
    {
        /// 保存当前对象使用的图像。
        uint32_t maxImageDimension1D;
        /// 保存当前对象使用的图像。
        uint32_t maxImageDimension2D;
        /// 保存当前对象使用的图像。
        uint32_t maxImageDimension3D;
        /// 保存当前对象使用的图像。
        uint32_t maxImageDimensionCube;
        /// 保存当前对象使用的图像数组。
        uint32_t maxImageArrayLayers;
        /// 保存当前对象使用的缓冲区。
        uint32_t maxTexelBufferElements;
        /// 保存当前对象使用的缓冲区。
        uint32_t maxUniformBufferRange;
        /// 保存当前对象使用的缓冲区。
        uint32_t maxStorageBufferRange;
        /// 保存当前对象使用的maxPushConstantsSize 数据。
        uint32_t maxPushConstantsSize;
        /// 保存当前对象使用的内存。
        uint32_t maxMemoryAllocationCount;
        /// 保存当前对象使用的maxSamplerAllocationCount 数据。
        uint32_t maxSamplerAllocationCount;
        /// 保存当前对象使用的缓冲区图像。
        RHIDeviceSize bufferImageGranularity;
        /// 保存当前对象使用的sparseAddressSpaceSize 数据。
        RHIDeviceSize sparseAddressSpaceSize;
        /// 保存当前对象使用的描述符。
        uint32_t maxBoundDescriptorSets;
        /// 保存当前对象使用的描述符。
        uint32_t maxPerStageDescriptorSamplers;
        /// 保存当前对象使用的描述符。
        uint32_t maxPerStageDescriptorUniformBuffers;
        /// 保存当前对象使用的描述符。
        uint32_t maxPerStageDescriptorStorageBuffers;
        /// 保存当前对象使用的描述符。
        uint32_t maxPerStageDescriptorSampledImages;
        /// 保存当前对象使用的描述符。
        uint32_t maxPerStageDescriptorStorageImages;
        /// 保存当前对象使用的描述符输入。
        uint32_t maxPerStageDescriptorInputAttachments;
        /// 保存当前对象使用的maxPerStageResources 数据。
        uint32_t maxPerStageResources;
        /// 保存当前对象使用的描述符。
        uint32_t maxDescriptorSetSamplers;
        /// 保存当前对象使用的描述符。
        uint32_t maxDescriptorSetUniformBuffers;
        /// 保存当前对象使用的描述符。
        uint32_t maxDescriptorSetUniformBuffersDynamic;
        /// 保存当前对象使用的描述符。
        uint32_t maxDescriptorSetStorageBuffers;
        /// 保存当前对象使用的描述符。
        uint32_t maxDescriptorSetStorageBuffersDynamic;
        /// 保存当前对象使用的描述符。
        uint32_t maxDescriptorSetSampledImages;
        /// 保存当前对象使用的描述符。
        uint32_t maxDescriptorSetStorageImages;
        /// 保存当前对象使用的描述符输入。
        uint32_t maxDescriptorSetInputAttachments;
        /// 保存当前对象使用的顶点输入。
        uint32_t maxVertexInputAttributes;
        /// 保存当前对象使用的顶点输入。
        uint32_t maxVertexInputBindings;
        /// 保存当前对象使用的顶点输入。
        uint32_t maxVertexInputAttributeOffset;
        /// 保存当前对象使用的顶点输入。
        uint32_t maxVertexInputBindingStride;
        /// 保存当前对象使用的顶点。
        uint32_t maxVertexOutputComponents;
        /// 保存当前对象使用的关卡。
        uint32_t maxTessellationGenerationLevel;
        /// 保存当前对象使用的maxTessellationPatchSize 数据。
        uint32_t maxTessellationPatchSize;
        /// 保存当前对象使用的顶点输入。
        uint32_t maxTessellationControlPerVertexInputComponents;
        /// 保存当前对象使用的顶点。
        uint32_t maxTessellationControlPerVertexOutputComponents;
        /// 保存当前对象使用的maxTessellationControlPerPatchOutputComponents 数据。
        uint32_t maxTessellationControlPerPatchOutputComponents;
        /// 保存当前对象使用的maxTessellationControlTotalOutputComponents 数据。
        uint32_t maxTessellationControlTotalOutputComponents;
        /// 保存当前对象使用的输入。
        uint32_t maxTessellationEvaluationInputComponents;
        /// 保存当前对象使用的maxTessellationEvaluationOutputComponents 数据。
        uint32_t maxTessellationEvaluationOutputComponents;
        /// 保存当前对象使用的着色器。
        uint32_t maxGeometryShaderInvocations;
        /// 保存当前对象使用的输入。
        uint32_t maxGeometryInputComponents;
        /// 保存当前对象使用的maxGeometryOutputComponents 数据。
        uint32_t maxGeometryOutputComponents;
        /// 保存当前对象使用的maxGeometryOutputVertices 数据。
        uint32_t maxGeometryOutputVertices;
        /// 保存当前对象使用的maxGeometryTotalOutputComponents 数据。
        uint32_t maxGeometryTotalOutputComponents;
        /// 保存当前对象使用的输入。
        uint32_t maxFragmentInputComponents;
        /// 保存当前对象使用的maxFragmentOutputAttachments 数据。
        uint32_t maxFragmentOutputAttachments;
        /// 保存当前对象使用的maxFragmentDualSrcAttachments 数据。
        uint32_t maxFragmentDualSrcAttachments;
        /// 保存当前对象使用的maxFragmentCombinedOutputResources 数据。
        uint32_t maxFragmentCombinedOutputResources;
        /// 保存当前对象使用的内存。
        uint32_t maxComputeSharedMemorySize;
        uint32_t maxComputeWorkGroupCount[3];
        /// 保存当前对象使用的maxComputeWorkGroupInvocations 数据。
        uint32_t maxComputeWorkGroupInvocations;
        uint32_t maxComputeWorkGroupSize[3];
        /// 保存当前对象使用的subPixelPrecisionBits 数据。
        uint32_t subPixelPrecisionBits;
        /// 保存当前对象使用的subTexelPrecisionBits 数据。
        uint32_t subTexelPrecisionBits;
        /// 保存当前对象使用的mipmapPrecisionBits 数据。
        uint32_t mipmapPrecisionBits;
        /// 保存当前对象使用的索引数值。
        uint32_t maxDrawIndexedIndexValue;
        /// 保存当前对象使用的maxDrawIndirectCount 数据。
        uint32_t maxDrawIndirectCount;
        /// 保存当前对象使用的maxSamplerLodBias 数据。
        float maxSamplerLodBias;
        /// 保存当前对象使用的maxSamplerAnisotropy 数据。
        float maxSamplerAnisotropy;
        /// 保存当前对象使用的maxViewports 数据。
        uint32_t maxViewports;
        uint32_t maxViewportDimensions[2];
        float viewportBoundsRange[2];
        /// 保存当前对象使用的viewportSubPixelBits 数据。
        uint32_t viewportSubPixelBits;
        /// 保存当前对象使用的内存映射表。
        size_t minMemoryMapAlignment;
        /// 保存当前对象使用的缓冲区。
        RHIDeviceSize minTexelBufferOffsetAlignment;
        /// 保存当前对象使用的缓冲区。
        RHIDeviceSize minUniformBufferOffsetAlignment;
        /// 保存当前对象使用的缓冲区。
        RHIDeviceSize minStorageBufferOffsetAlignment;
        /// 保存当前对象使用的minTexelOffset 数据。
        int32_t minTexelOffset;
        /// 保存当前对象使用的maxTexelOffset 数据。
        uint32_t maxTexelOffset;
        /// 保存当前对象使用的minTexelGatherOffset 数据。
        int32_t minTexelGatherOffset;
        /// 保存当前对象使用的maxTexelGatherOffset 数据。
        uint32_t maxTexelGatherOffset;
        /// 保存当前对象使用的minInterpolationOffset 数据。
        float minInterpolationOffset;
        /// 保存当前对象使用的maxInterpolationOffset 数据。
        float maxInterpolationOffset;
        /// 保存当前对象使用的subPixelInterpolationOffsetBits 数据。
        uint32_t subPixelInterpolationOffsetBits;
        /// 保存当前对象使用的帧缓冲。
        uint32_t maxFramebufferWidth;
        /// 保存当前对象使用的帧缓冲。
        uint32_t maxFramebufferHeight;
        /// 保存当前对象使用的帧缓冲。
        uint32_t maxFramebufferLayers;
        /// 保存当前对象使用的帧缓冲。
        RHISampleCountFlags framebufferColorSampleCounts;
        /// 保存当前对象使用的帧缓冲。
        RHISampleCountFlags framebufferDepthSampleCounts;
        /// 保存当前对象使用的帧缓冲。
        RHISampleCountFlags framebufferStencilSampleCounts;
        /// 保存当前对象使用的帧缓冲。
        RHISampleCountFlags framebufferNoAttachmentsSampleCounts;
        /// 保存当前对象使用的maxColorAttachments 数据。
        uint32_t maxColorAttachments;
        /// 保存当前对象使用的图像。
        RHISampleCountFlags sampledImageColorSampleCounts;
        /// 保存当前对象使用的图像。
        RHISampleCountFlags sampledImageIntegerSampleCounts;
        /// 保存当前对象使用的图像。
        RHISampleCountFlags sampledImageDepthSampleCounts;
        /// 保存当前对象使用的图像。
        RHISampleCountFlags sampledImageStencilSampleCounts;
        /// 保存当前对象使用的图像。
        RHISampleCountFlags storageImageSampleCounts;
        /// 保存当前对象使用的maxSampleMaskWords 数据。
        uint32_t maxSampleMaskWords;
        /// 保存当前对象使用的timestampComputeAndGraphics 数据。
        RHIBool32 timestampComputeAndGraphics;
        /// 保存当前对象使用的timestampPeriod 数据。
        float timestampPeriod;
        /// 保存当前对象使用的片段。
        uint32_t maxClipDistances;
        /// 保存当前对象使用的maxCullDistances 数据。
        uint32_t maxCullDistances;
        /// 保存当前对象使用的片段。
        uint32_t maxCombinedClipAndCullDistances;
        /// 保存当前对象使用的discreteQueuePriorities 数据。
        uint32_t discreteQueuePriorities;
        float pointSizeRange[2];
        float lineWidthRange[2];
        /// 保存当前对象使用的pointSizeGranularity 数据。
        float pointSizeGranularity;
        /// 保存当前对象使用的lineWidthGranularity 数据。
        float lineWidthGranularity;
        /// 保存当前对象使用的strictLines 数据。
        RHIBool32 strictLines;
        /// 保存当前对象使用的standardSampleLocations 数据。
        RHIBool32 standardSampleLocations;
        /// 保存当前对象使用的缓冲区。
        RHIDeviceSize optimalBufferCopyOffsetAlignment;
        /// 保存当前对象使用的缓冲区。
        RHIDeviceSize optimalBufferCopyRowPitchAlignment;
        /// 保存当前对象使用的nonCoherentAtomSize 数据。
        RHIDeviceSize nonCoherentAtomSize;
    };

    /// 描述 RHIPhysicalDeviceMemoryProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIPhysicalDeviceMemoryProperties
    {
        /// 保存当前对象使用的内存类型。
        uint32_t memoryTypeCount;
        RHIMemoryType memoryTypes[RHI_MAX_MEMORY_TYPES];
        /// 保存当前对象使用的内存。
        uint32_t memoryHeapCount;
        RHIMemoryHeap memoryHeaps[RHI_MAX_MEMORY_HEAPS];
    };

    /// 描述 RHIPhysicalDeviceSparseProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIPhysicalDeviceSparseProperties
    {
        /// 保存当前对象使用的residencyStandard2DBlockShape 数据。
        RHIBool32 residencyStandard2DBlockShape;
        /// 保存当前对象使用的residencyStandard2DMultisampleBlockShape 数据。
        RHIBool32 residencyStandard2DMultisampleBlockShape;
        /// 保存当前对象使用的residencyStandard3DBlockShape 数据。
        RHIBool32 residencyStandard3DBlockShape;
        /// 保存当前对象使用的residencyAlignedMipSize 数据。
        RHIBool32 residencyAlignedMipSize;
        /// 保存当前对象使用的residencyNonResidentStrict 数据。
        RHIBool32 residencyNonResidentStrict;
    };

    /// 描述 RHIPhysicalDeviceProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIPhysicalDeviceProperties
    {
        /// 保存当前对象使用的apiVersion 数据。
        uint32_t apiVersion;
        /// 保存当前对象使用的driverVersion 数据。
        uint32_t driverVersion;
        /// 保存当前对象使用的vendorID 数据。
        uint32_t vendorID;
        /// 保存当前对象使用的设备。
        uint32_t deviceID;
        /// 保存当前对象使用的设备类型。
        RHIPhysicalDeviceType deviceType;
        char deviceName[RHI_MAX_PHYSICAL_DEVICE_NAME_SIZE];
        uint8_t pipelineCacheUUID[RHI_UUID_SIZE];
        /// 保存当前对象使用的limits 数据。
        RHIPhysicalDeviceLimits limits;
        /// 保存当前对象使用的sparseProperties 数据。
        RHIPhysicalDeviceSparseProperties sparseProperties;
    };

    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineColorBlendStateCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIPipelineColorBlendStateCreateFlags flags;
        /// 保存当前对象使用的logicOpEnable 数据。
        RHIBool32 logicOpEnable;
        /// 保存当前对象使用的logicOp 数据。
        RHILogicOp logicOp;
        /// 保存当前对象使用的附件。
        uint32_t attachmentCount;
        /// 引用当前流程使用的pAttachments 数据。
        const RHIPipelineColorBlendAttachmentState* pAttachments;
        float blendConstants[4];
    };

    /// 描述 RHIStencilOpState 对应的 RHI 对象、范围或创建参数。
    struct RHIStencilOpState
    {
        /// 保存当前对象使用的failOp 数据。
        RHIStencilOp failOp;
        /// 保存当前对象使用的渲染 Pass。
        RHIStencilOp passOp;
        /// 保存当前对象使用的depthFailOp 数据。
        RHIStencilOp depthFailOp;
        /// 保存当前对象使用的compareOp 数据。
        RHICompareOp compareOp;
        /// 保存当前对象使用的compareMask 数据。
        uint32_t compareMask;
        /// 保存当前对象使用的writeMask 数据。
        uint32_t writeMask;
        /// 保存当前对象使用的reference 数据。
        uint32_t reference;
    };

    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineDepthStencilStateCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIPipelineDepthStencilStateCreateFlags flags;
        /// 保存当前对象使用的depthTestEnable 数据。
        RHIBool32 depthTestEnable;
        /// 保存当前对象使用的depthWriteEnable 数据。
        RHIBool32 depthWriteEnable;
        /// 保存当前对象使用的depthCompareOp 数据。
        RHICompareOp depthCompareOp;
        /// 保存当前对象使用的depthBoundsTestEnable 数据。
        RHIBool32 depthBoundsTestEnable;
        /// 保存当前对象使用的stencilTestEnable 数据。
        RHIBool32 stencilTestEnable;
        /// 保存当前对象使用的front 数据。
        RHIStencilOpState front;
        /// 保存当前对象使用的back 数据。
        RHIStencilOpState back;
        /// 保存当前对象使用的minDepthBounds 数据。
        float minDepthBounds;
        /// 保存当前对象使用的maxDepthBounds 数据。
        float maxDepthBounds;
    };

    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineDynamicStateCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIPipelineDynamicStateCreateFlags flags;
        /// 保存当前对象使用的状态。
        uint32_t dynamicStateCount;
        /// 引用当前流程使用的pDynamicStates 数据。
        const RHIDynamicState* pDynamicStates;
    };

    /// 保存输入状态所需的配置与运行数据。
    struct RHIPipelineInputAssemblyStateCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIPipelineInputAssemblyStateCreateFlags flags;
        /// 保存当前对象使用的topology 数据。
        RHIPrimitiveTopology topology;
        /// 保存当前对象使用的primitiveRestartEnable 数据。
        RHIBool32 primitiveRestartEnable;
    };

    /// 保存布局所需的配置与运行数据。
    struct RHIPipelineLayoutCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIPipelineLayoutCreateFlags flags;
        /// 保存当前对象使用的布局。
        uint32_t setLayoutCount;
        /// 引用当前流程使用的pSetLayouts 数据。
        RHIDescriptorSetLayout* const* pSetLayouts;
        /// 保存当前对象使用的pushConstantRangeCount 数据。
        uint32_t pushConstantRangeCount;
        /// 引用当前流程使用的pPushConstantRanges 数据。
        const RHIPushConstantRange* pPushConstantRanges;
    };

    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineMultisampleStateCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIPipelineMultisampleStateCreateFlags flags;
        /// 保存当前对象使用的rasterizationSamples 数据。
        RHISampleCountFlagBits rasterizationSamples;
        /// 保存当前对象使用的sampleShadingEnable 数据。
        RHIBool32 sampleShadingEnable;
        /// 保存当前对象使用的minSampleShading 数据。
        float minSampleShading;
        /// 引用当前流程使用的pSampleMask 数据。
        const RHISampleMask** pSampleMask;
        /// 保存当前对象使用的alphaToCoverageEnable 数据。
        RHIBool32 alphaToCoverageEnable;
        /// 保存当前对象使用的alphaToOneEnable 数据。
        RHIBool32 alphaToOneEnable;
    };

    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineRasterizationStateCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIPipelineRasterizationStateCreateFlags flags;
        /// 保存当前对象使用的depthClampEnable 数据。
        RHIBool32 depthClampEnable;
        /// 保存当前对象使用的rasterizerDiscardEnable 数据。
        RHIBool32 rasterizerDiscardEnable;
        /// 保存当前对象使用的polygonMode 数据。
        RHIPolygonMode polygonMode;
        /// 保存当前对象使用的cullMode 数据。
        RHICullModeFlags cullMode;
        /// 保存当前对象使用的frontFace 数据。
        RHIFrontFace frontFace;
        /// 保存当前对象使用的depthBiasEnable 数据。
        RHIBool32 depthBiasEnable;
        /// 保存当前对象使用的depthBiasConstantFactor 数据。
        float depthBiasConstantFactor;
        /// 保存当前对象使用的depthBiasClamp 数据。
        float depthBiasClamp;
        /// 保存当前对象使用的depthBiasSlopeFactor 数据。
        float depthBiasSlopeFactor;
        /// 保存当前对象使用的lineWidth 数据。
        float lineWidth;
    };

    /// 保存着色器所需的配置与运行数据。
    struct RHIPipelineShaderStageCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIPipelineShaderStageCreateFlags flags;
        /// 保存当前对象使用的stage 数据。
        RHIShaderStageFlagBits stage;
        /// 引用当前流程使用的module 数据。
        RHIShader* module;
        /// 引用当前流程使用的pName 数据。
        const char* pName;
        /// 引用当前流程使用的pSpecializationInfo 数据。
        const RHISpecializationInfo* pSpecializationInfo;
    };

    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineTessellationStateCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIPipelineTessellationStateCreateFlags flags;
        /// 保存当前对象使用的patchControlPoints 数据。
        uint32_t patchControlPoints;
    };

    /// 保存顶点输入状态所需的配置与运行数据。
    struct RHIPipelineVertexInputStateCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIPipelineVertexInputStateCreateFlags flags;
        /// 保存当前对象使用的顶点。
        uint32_t vertexBindingDescriptionCount;
        /// 引用当前流程使用的顶点。
        const RHIVertexInputBindingDescription* pVertexBindingDescriptions;
        /// 保存当前对象使用的顶点。
        uint32_t vertexAttributeDescriptionCount;
        /// 引用当前流程使用的顶点。
        const RHIVertexInputAttributeDescription* pVertexAttributeDescriptions;
    };

    /// 保存状态所需的配置与运行数据。
    struct RHIPipelineViewportStateCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIPipelineViewportStateCreateFlags flags;
        /// 保存当前对象使用的viewportCount 数据。
        uint32_t viewportCount;
        /// 引用当前流程使用的pViewports 数据。
        const RHIViewport* pViewports;
        /// 保存当前对象使用的scissorCount 数据。
        uint32_t scissorCount;
        /// 引用当前流程使用的pScissors 数据。
        const RHIRect2D* pScissors;
    };

    /// 描述 RHIPushConstantRange 对应的 RHI 对象、范围或创建参数。
    struct RHIPushConstantRange
    {
        /// 保存当前对象使用的stageFlags 数据。
        RHIShaderStageFlags stageFlags;
        /// 保存当前对象使用的offset 数据。
        uint32_t offset;
        /// 保存当前对象使用的size 数据。
        uint32_t size;
    };

    /// 描述 RHIQueueFamilyProperties 对应的 RHI 对象、范围或创建参数。
    struct RHIQueueFamilyProperties
    {
        /// 保存当前对象使用的queueFlags 数据。
        RHIQueueFlags queueFlags;
        /// 保存当前对象使用的queueCount 数据。
        uint32_t queueCount;
        /// 保存当前对象使用的timestampValidBits 数据。
        uint32_t timestampValidBits;
        /// 保存当前对象使用的图像。
        RHIExtent3D minImageTransferGranularity;
    };

    /// 保存渲染 Pass所需的配置与运行数据。
    struct RHIRenderPassCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIRenderPassCreateFlags flags;
        /// 保存当前对象使用的附件。
        uint32_t attachmentCount;
        /// 引用当前流程使用的pAttachments 数据。
        const RHIAttachmentDescription* pAttachments;
        /// 保存当前对象使用的subpassCount 数据。
        uint32_t subpassCount;
        /// 引用当前流程使用的pSubpasses 数据。
        const RHISubpassDescription* pSubpasses;
        /// 保存当前对象使用的dependencyCount 数据。
        uint32_t dependencyCount;
        /// 引用当前流程使用的pDependencies 数据。
        const RHISubpassDependency* pDependencies;
    };

    /// 保存 RHISamplerCreateInfo 创建或提交所需的参数。
    struct RHISamplerCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHISamplerCreateFlags flags;
        /// 保存当前对象使用的magFilter 数据。
        RHIFilter magFilter;
        /// 保存当前对象使用的minFilter 数据。
        RHIFilter minFilter;
        /// 保存当前流程维护的mipmapMode 数据集合。
        RHISamplerMipmapMode mipmapMode;
        /// 保存当前对象使用的addressModeU 数据。
        RHISamplerAddressMode addressModeU;
        /// 保存当前对象使用的addressModeV 数据。
        RHISamplerAddressMode addressModeV;
        /// 保存当前对象使用的addressModeW 数据。
        RHISamplerAddressMode addressModeW;
        /// 保存当前对象使用的mipLodBias 数据。
        float mipLodBias;
        /// 保存当前对象使用的anisotropyEnable 数据。
        RHIBool32 anisotropyEnable;
        /// 保存当前对象使用的maxAnisotropy 数据。
        float maxAnisotropy;
        /// 保存当前对象使用的compareEnable 数据。
        RHIBool32 compareEnable;
        /// 保存当前对象使用的compareOp 数据。
        RHICompareOp compareOp;
        /// 保存当前对象使用的minLod 数据。
        float minLod;
        /// 保存当前对象使用的maxLod 数据。
        float maxLod;
        /// 保存当前对象使用的borderColor 数据。
        RHIBorderColor borderColor;
        /// 保存当前对象使用的unnormalizedCoordinates 数据。
        RHIBool32 unnormalizedCoordinates;
    };

    /// 保存 RHISemaphoreCreateInfo 创建或提交所需的参数。
    struct RHISemaphoreCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前流程维护的flags 数据集合。
        RHISemaphoreCreateFlags flags;
    };

    /// 保存 RHIShaderModuleCreateInfo 创建或提交所需的参数。
    struct RHIShaderModuleCreateInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的flags 数据。
        RHIShaderModuleCreateFlags flags;
        /// 保存当前对象使用的codeSize 数据。
        size_t codeSize;
        /// 引用当前流程使用的pCode 数据。
        const uint32_t* pCode;
    };

    /// 保存 RHISubmitInfo 创建或提交所需的参数。
    struct RHISubmitInfo
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 保存当前对象使用的waitSemaphoreCount 数据。
        uint32_t waitSemaphoreCount;
        /// 引用当前流程使用的pWaitSemaphores 数据。
        RHISemaphore** pWaitSemaphores;
        /// 引用当前流程使用的pWaitDstStageMask 数据。
        const RHIPipelineStageFlags* pWaitDstStageMask;
        /// 保存当前对象使用的命令缓冲区。
        uint32_t commandBufferCount;
        /// 引用当前流程使用的命令。
        RHICommandBuffer* const* pCommandBuffers;
        /// 保存当前对象使用的signalSemaphoreCount 数据。
        uint32_t signalSemaphoreCount;
        /// 引用当前流程使用的pSignalSemaphores 数据。
        const RHISemaphore** pSignalSemaphores;
    };

    /// 描述 RHISubpassDependency 对应的 RHI 对象、范围或创建参数。
    struct RHISubpassDependency
    {
        /// 保存当前对象使用的srcSubpass 数据。
        uint32_t srcSubpass;
        /// 保存当前对象使用的dstSubpass 数据。
        uint32_t dstSubpass;
        /// 保存当前对象使用的srcStageMask 数据。
        RHIPipelineStageFlags srcStageMask;
        /// 保存当前对象使用的dstStageMask 数据。
        RHIPipelineStageFlags dstStageMask;
        /// 保存当前对象使用的srcAccessMask 数据。
        RHIAccessFlags srcAccessMask;
        /// 保存当前对象使用的dstAccessMask 数据。
        RHIAccessFlags dstAccessMask;
        /// 保存当前对象使用的dependencyFlags 数据。
        RHIDependencyFlags dependencyFlags;
    };

    /// 描述 RHISubpassDescription 对应的 RHI 对象、范围或创建参数。
    struct RHISubpassDescription
    {
        /// 保存当前对象使用的flags 数据。
        RHISubpassDescriptionFlags flags;
        /// 保存当前对象使用的管线。
        RHIPipelineBindPoint pipelineBindPoint;
        /// 保存当前对象使用的输入附件。
        uint32_t inputAttachmentCount;
        /// 引用当前流程使用的输入。
        const RHIAttachmentReference* pInputAttachments;
        /// 保存当前对象使用的附件。
        uint32_t colorAttachmentCount;
        /// 引用当前流程使用的pColorAttachments 数据。
        const RHIAttachmentReference* pColorAttachments;
        /// 引用当前流程使用的pResolveAttachments 数据。
        const RHIAttachmentReference* pResolveAttachments;
        /// 引用当前流程使用的附件。
        const RHIAttachmentReference* pDepthStencilAttachment;
        /// 保存当前对象使用的附件。
        uint32_t preserveAttachmentCount;
        /// 引用当前流程使用的pPreserveAttachments 数据。
        const uint32_t* pPreserveAttachments;
    };

    /// 描述 RHIWriteDescriptorSet 对应的 RHI 对象、范围或创建参数。
    struct RHIWriteDescriptorSet
    {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 引用当前流程使用的dstSet 数据。
        RHIDescriptorSet* dstSet;
        /// 保存当前对象使用的dstBinding 数据。
        uint32_t dstBinding;
        /// 保存当前对象使用的数组。
        uint32_t dstArrayElement;
        /// 保存当前对象使用的描述符。
        uint32_t descriptorCount;
        /// 保存当前对象使用的描述符类型。
        RHIDescriptorType descriptorType;
        /// 引用当前流程使用的nullptr 数据。
        RHIDescriptorImageInfo* pImageInfo = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIDescriptorBufferInfo* pBufferInfo = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHIBufferView* pTexelBufferView = nullptr;
    };

    /// 描述 RHIAttachmentReference 对应的 RHI 对象、范围或创建参数。
    struct RHIAttachmentReference
    {
        /// 保存当前对象使用的附件。
        uint32_t attachment;
        /// 保存当前对象使用的布局。
        RHIImageLayout layout;
    };

    /// 描述 RHIPipelineColorBlendAttachmentState 对应的 RHI 对象、范围或创建参数。
    struct RHIPipelineColorBlendAttachmentState
    {
        /// 保存当前对象使用的blendEnable 数据。
        RHIBool32 blendEnable;
        /// 保存当前对象使用的srcColorBlendFactor 数据。
        RHIBlendFactor srcColorBlendFactor;
        /// 保存当前对象使用的dstColorBlendFactor 数据。
        RHIBlendFactor dstColorBlendFactor;
        /// 保存当前对象使用的colorBlendOp 数据。
        RHIBlendOp colorBlendOp;
        /// 保存当前对象使用的srcAlphaBlendFactor 数据。
        RHIBlendFactor srcAlphaBlendFactor;
        /// 保存当前对象使用的dstAlphaBlendFactor 数据。
        RHIBlendFactor dstAlphaBlendFactor;
        /// 保存当前对象使用的alphaBlendOp 数据。
        RHIBlendOp alphaBlendOp;
        /// 保存当前对象使用的colorWriteMask 数据。
        RHIColorComponentFlags colorWriteMask;
    };

    /// 描述 RHIRect2D 对应的 RHI 对象、范围或创建参数。
    struct RHIRect2D
    {
        /// 保存当前流程维护的offset 数据集合。
        RHIOffset2D offset;
        /// 保存当前对象使用的范围。
        RHIExtent2D extent;
    };

    /// 保存 RHISpecializationInfo 创建或提交所需的参数。
    struct RHISpecializationInfo
    {
        /// 保存当前对象使用的映射表。
        uint32_t mapEntryCount;
        /// 引用当前流程使用的映射表。
        const RHISpecializationMapEntry** pMapEntries;
        /// 保存当前对象使用的dataSize 数据。
        size_t dataSize;
        /// 引用当前流程使用的pData 数据。
        const void* pData;
    };

    /// 描述 RHIVertexInputAttributeDescription 对应的 RHI 对象、范围或创建参数。
    struct RHIVertexInputAttributeDescription
    {
        /// 保存当前对象使用的location 数据。
        uint32_t location;
        /// 保存当前对象使用的binding 数据。
        uint32_t binding;
        /// 保存当前对象使用的format 数据。
        RHIFormat format;
        /// 保存当前对象使用的offset 数据。
        uint32_t offset;
    };

    /// 描述 RHIVertexInputBindingDescription 对应的 RHI 对象、范围或创建参数。
    struct RHIVertexInputBindingDescription
    {
        /// 保存当前对象使用的binding 数据。
        uint32_t binding;
        /// 保存当前对象使用的stride 数据。
        uint32_t stride;
        /// 保存当前对象使用的输入。
        RHIVertexInputRate inputRate;
    };

    /// 描述 RHIViewport 对应的 RHI 对象、范围或创建参数。
    struct RHIViewport
    {
        /// 保存X 轴分量。
        float x;
        /// 保存Y 轴分量。
        float y;
        /// 保存当前对象使用的width 数据。
        float width;
        /// 保存当前对象使用的height 数据。
        float height;
        /// 保存当前对象使用的minDepth 数据。
        float minDepth;
        /// 保存当前对象使用的maxDepth 数据。
        float maxDepth;
    };

    /// 保存渲染 Pass所需的配置与运行数据。
    struct RHIRenderPassBeginInfo {
        /// 保存当前对象使用的类型。
        RHIStructureType sType;
        /// 引用当前流程使用的pNext 数据。
        const void* pNext;
        /// 引用当前流程使用的渲染渲染 Pass。
        RHIRenderPass* renderPass;
        /// 引用当前流程使用的帧缓冲。
        RHIFramebuffer* framebuffer;
        /// 保存当前对象使用的渲染。
        RHIRect2D renderArea;
        /// 保存当前对象使用的数值。
        uint32_t clearValueCount;
        /// 引用当前流程使用的pClearValues 数据。
        const RHIClearValue* pClearValues;
    };

    /// 描述 RHIClearDepthStencilValue 对应的 RHI 对象、范围或创建参数。
    struct RHIClearDepthStencilValue {
        /// 保存当前对象使用的depth 数据。
        float depth;
        /// 保存当前对象使用的stencil 数据。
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
        /// 保存当前对象使用的rect 数据。
        RHIRect2D rect;
        /// 保存当前对象使用的数组。
        uint32_t baseArrayLayer;
        /// 保存当前对象使用的layerCount 数据。
        uint32_t layerCount;
    };

    /// 描述 RHIClearAttachment 对应的 RHI 对象、范围或创建参数。
    struct RHIClearAttachment {
        /// 保存当前对象使用的aspectMask 数据。
        RHIImageAspectFlags aspectMask;
        /// 保存当前对象使用的附件。
        uint32_t colorAttachment;
        /// 保存当前对象使用的数值。
        RHIClearValue clearValue;
    };

    /// 保存 RHISwapChainDesc 创建或提交所需的参数。
    struct RHISwapChainDesc
    {
        /// 保存当前对象使用的范围。
        RHIExtent2D extent;
        /// 保存当前对象使用的图像。
        RHIFormat   image_format;
        /// 引用当前流程使用的viewport 数据。
        RHIViewport* viewport;
        /// 引用当前流程使用的scissor 数据。
        RHIRect2D* scissor;
        /// 引用当前流程使用的图像。
        std::vector<RHIImageView*> imageViews;
    };

    /// 保存图像所需的配置与运行数据。
    struct RHIDepthImageDesc
    {
        /// 引用当前流程使用的VK_NULL_HANDLE 数据。
        RHIImage* depth_image = VK_NULL_HANDLE;
        /// 引用当前流程使用的VK_NULL_HANDLE 数据。
        RHIImageView* depth_image_view = VK_NULL_HANDLE;
        /// 保存当前对象使用的图像。
        RHIFormat        depth_image_format;
    };

    /// 封装 QueueFamilyIndices 类型相关的数据和操作。
    struct QueueFamilyIndices
    {
        /// 保存当前对象使用的graphics_family 数据。
        std::optional<uint32_t> graphics_family;
        /// 保存当前对象使用的present_family 数据。
        std::optional<uint32_t> present_family;
        /// 保存当前对象使用的m_compute_family 数据。
        std::optional<uint32_t> m_compute_family;

        /// 检查complete 数据。
        bool isComplete() { return graphics_family.has_value() && present_family.has_value() && m_compute_family.has_value();; }
    };

    /// 封装 SwapChainSupportDetails 类型相关的数据和操作。
    struct SwapChainSupportDetails
    {
        /// 保存当前对象使用的capabilities 数据。
        VkSurfaceCapabilitiesKHR        capabilities;
        /// 保存当前流程维护的formats 数据集合。
        std::vector<VkSurfaceFormatKHR> formats;
        /// 保存当前流程维护的presentModes 数据集合。
        std::vector<VkPresentModeKHR>   presentModes;
    };
}