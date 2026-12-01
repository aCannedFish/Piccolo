#pragma once

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <vk_mem_alloc.h>

#include <memory>
#include <vector>
#include <functional>

#include "rhi_struct.h"
namespace Piccolo
{
    /// 组织窗口系统的初始化、逐帧更新与清理流程。
    class WindowSystem;

    /// 保存 RHIInitInfo 创建或提交所需的参数。
    struct RHIInitInfo
    {
        /// 引用当前流程使用的窗口系统。
        std::shared_ptr<WindowSystem> window_system;
    };
    
    /// 定义渲染后端统一接口，隔离上层 Pass 与 Vulkan 原生对象和命令。
    class RHI
    {
    public:
        /// 通过派生后端析构资源包装对象。
        virtual ~RHI() = 0;

        /// 使用窗口创建图形实例、设备、队列、交换链和帧级同步资源。
        virtual void initialize(RHIInitInfo initialize_info) = 0;
        /// 在渲染开始前准备后端上下文和默认资源。
        virtual void prepareContext() = 0;

        /// 返回设备是否启用点光源阴影所需的几何着色能力。
        virtual bool isPointLightShadowEnabled() = 0;
        // allocate and create
        /// 分配命令。
        virtual bool allocateCommandBuffers(const RHICommandBufferAllocateInfo* pAllocateInfo, RHICommandBuffer* &pCommandBuffers) = 0;
        /// 分配描述符。
        virtual bool allocateDescriptorSets(const RHIDescriptorSetAllocateInfo* pAllocateInfo, RHIDescriptorSet* &pDescriptorSets) = 0;
        /// 创建交换链。
        virtual void createSwapchain() = 0;
        /// 重新创建交换链。
        virtual void recreateSwapchain() = 0;
        /// 创建交换链图像。
        virtual void createSwapchainImageViews() = 0;
        /// 创建帧缓冲图像。
        virtual void createFramebufferImageAndView() = 0;
        /// 获取指定类型的默认采样器；首次调用时创建并缓存。
        virtual RHISampler* getOrCreateDefaultSampler(RHIDefaultSamplerType type) = 0;
        /// 获取匹配纹理尺寸的 mipmap 采样器；首次调用时创建并缓存。
        virtual RHISampler* getOrCreateMipmapSampler(uint32_t width, uint32_t height) = 0;
        /// 创建着色器。
        virtual RHIShader* createShaderModule(const std::vector<unsigned char>& shader_code) = 0;
        /// 创建缓冲区。
        virtual void createBuffer(RHIDeviceSize size, RHIBufferUsageFlags usage, RHIMemoryPropertyFlags properties, RHIBuffer* &buffer, RHIDeviceMemory* &buffer_memory) = 0;
        /// 创建缓冲区。
        virtual void createBufferAndInitialize(RHIBufferUsageFlags usage, RHIMemoryPropertyFlags properties, RHIBuffer*& buffer, RHIDeviceMemory*& buffer_memory, RHIDeviceSize size, void* data = nullptr, int datasize = 0) = 0;
        /// 创建缓冲区。
        virtual bool createBufferVMA(VmaAllocator allocator,
            const RHIBufferCreateInfo* pBufferCreateInfo,
            const VmaAllocationCreateInfo* pAllocationCreateInfo,
            RHIBuffer* &pBuffer,
            VmaAllocation* pAllocation,
            VmaAllocationInfo* pAllocationInfo) = 0;
        /// 创建缓冲区。
        virtual bool createBufferWithAlignmentVMA(
            VmaAllocator allocator,
            const RHIBufferCreateInfo* pBufferCreateInfo,
            const VmaAllocationCreateInfo* pAllocationCreateInfo,
            RHIDeviceSize minAlignment,
            RHIBuffer* &pBuffer,
            VmaAllocation* pAllocation,
            VmaAllocationInfo* pAllocationInfo) = 0;
        /// 复制缓冲区。
        virtual void copyBuffer(RHIBuffer* srcBuffer, RHIBuffer* dstBuffer, RHIDeviceSize srcOffset, RHIDeviceSize dstOffset, RHIDeviceSize size) = 0;
        /// 创建图像。
        virtual void createImage(uint32_t image_width, uint32_t image_height, RHIFormat format, RHIImageTiling image_tiling, RHIImageUsageFlags image_usage_flags, RHIMemoryPropertyFlags memory_property_flags,
            RHIImage* &image, RHIDeviceMemory* &memory, RHIImageCreateFlags image_create_flags, uint32_t array_layers, uint32_t miplevels) = 0;
        /// 创建图像。
        virtual void createImageView(RHIImage* image, RHIFormat format, RHIImageAspectFlags image_aspect_flags, RHIImageViewType view_type, uint32_t layout_count, uint32_t miplevels,
            RHIImageView* &image_view) = 0;
        /// 创建全局纹理、上传像素、生成 mipmap，并返回图像视图和 VMA 分配。
        virtual void createGlobalImage(RHIImage* &image, RHIImageView* &image_view, VmaAllocation& image_allocation, uint32_t texture_image_width, uint32_t texture_image_height, void* texture_image_pixels, RHIFormat texture_image_format, uint32_t miplevels = 0) = 0;
        /// 上传六个面的像素并创建立方体纹理及其视图。
        virtual void createCubeMap(RHIImage* &image, RHIImageView* &image_view, VmaAllocation& image_allocation, uint32_t texture_image_width, uint32_t texture_image_height, std::array<void*, 6> texture_image_pixels, RHIFormat texture_image_format, uint32_t miplevels) = 0;
        /// 创建命令。
        virtual void createCommandPool() = 0;
        /// 创建命令。
        virtual bool createCommandPool(const RHICommandPoolCreateInfo* pCreateInfo, RHICommandPool*& pCommandPool) = 0;
        /// 创建描述符。
        virtual bool createDescriptorPool(const RHIDescriptorPoolCreateInfo* pCreateInfo, RHIDescriptorPool* &pDescriptorPool) = 0;
        /// 创建描述符布局。
        virtual bool createDescriptorSetLayout(const RHIDescriptorSetLayoutCreateInfo* pCreateInfo, RHIDescriptorSetLayout* &pSetLayout) = 0;
        /// 创建fence 数据。
        virtual bool createFence(const RHIFenceCreateInfo* pCreateInfo, RHIFence* &pFence) = 0;
        /// 创建帧缓冲。
        virtual bool createFramebuffer(const RHIFramebufferCreateInfo* pCreateInfo, RHIFramebuffer* &pFramebuffer) = 0;
        /// 创建graphics_pipelines 数据。
        virtual bool createGraphicsPipelines(RHIPipelineCache* pipelineCache, uint32_t createInfoCount, const RHIGraphicsPipelineCreateInfo* pCreateInfos, RHIPipeline* &pPipelines) = 0;
        /// 创建compute_pipelines 数据。
        virtual bool createComputePipelines(RHIPipelineCache* pipelineCache, uint32_t createInfoCount, const RHIComputePipelineCreateInfo* pCreateInfos, RHIPipeline* &pPipelines) = 0;
        /// 创建管线布局。
        virtual bool createPipelineLayout(const RHIPipelineLayoutCreateInfo* pCreateInfo, RHIPipelineLayout* &pPipelineLayout) = 0;
        /// 创建渲染渲染 Pass。
        virtual bool createRenderPass(const RHIRenderPassCreateInfo* pCreateInfo, RHIRenderPass* &pRenderPass) = 0;
        /// 创建sampler 数据。
        virtual bool createSampler(const RHISamplerCreateInfo* pCreateInfo, RHISampler* &pSampler) = 0;
        /// 创建semaphore 数据。
        virtual bool createSemaphore(const RHISemaphoreCreateInfo* pCreateInfo, RHISemaphore* &pSemaphore) = 0;

        // 以下 PFN 接口走缓存的 Vulkan 函数指针，减少高频命令记录的查找成本。
        /// 执行 waitForFencesPFN 对应的处理流程。
        virtual bool waitForFencesPFN(uint32_t fenceCount, RHIFence* const* pFence, RHIBool32 waitAll, uint64_t timeout) = 0;
        /// 重置fences_pfn 数据。
        virtual bool resetFencesPFN(uint32_t fenceCount, RHIFence* const* pFences) = 0;
        /// 重置命令。
        virtual bool resetCommandPoolPFN(RHICommandPool* commandPool, RHICommandPoolResetFlags flags) = 0;
        /// 开始处理命令缓冲区。
        virtual bool beginCommandBufferPFN(RHICommandBuffer* commandBuffer, const RHICommandBufferBeginInfo* pBeginInfo) = 0;
        /// 结束处理命令缓冲区。
        virtual bool endCommandBufferPFN(RHICommandBuffer* commandBuffer) = 0;
        /// 执行 cmdBeginRenderPassPFN 对应的处理流程。
        virtual void cmdBeginRenderPassPFN(RHICommandBuffer* commandBuffer, const RHIRenderPassBeginInfo* pRenderPassBegin, RHISubpassContents contents) = 0;
        /// 执行 cmdNextSubpassPFN 对应的处理流程。
        virtual void cmdNextSubpassPFN(RHICommandBuffer* commandBuffer, RHISubpassContents contents) = 0;
        /// 执行 cmdEndRenderPassPFN 对应的处理流程。
        virtual void cmdEndRenderPassPFN(RHICommandBuffer* commandBuffer) = 0;
        /// 执行 cmdBindPipelinePFN 对应的处理流程。
        virtual void cmdBindPipelinePFN(RHICommandBuffer* commandBuffer, RHIPipelineBindPoint pipelineBindPoint, RHIPipeline* pipeline) = 0;
        /// 执行 cmdSetViewportPFN 对应的处理流程。
        virtual void cmdSetViewportPFN(RHICommandBuffer* commandBuffer, uint32_t firstViewport, uint32_t viewportCount, const RHIViewport* pViewports) = 0;
        /// 执行 cmdSetScissorPFN 对应的处理流程。
        virtual void cmdSetScissorPFN(RHICommandBuffer* commandBuffer, uint32_t firstScissor, uint32_t scissorCount, const RHIRect2D* pScissors) = 0;
        /// 执行 cmdBindVertexBuffersPFN 对应的处理流程。
        virtual void cmdBindVertexBuffersPFN(
            RHICommandBuffer* commandBuffer,
            uint32_t firstBinding,
            uint32_t bindingCount,
            RHIBuffer* const* pBuffers,
            const RHIDeviceSize* pOffsets) = 0;
        /// 执行 cmdBindIndexBufferPFN 对应的处理流程。
        virtual void cmdBindIndexBufferPFN(RHICommandBuffer* commandBuffer, RHIBuffer* buffer, RHIDeviceSize offset, RHIIndexType indexType) = 0;
        /// 执行 cmdBindDescriptorSetsPFN 对应的处理流程。
        virtual void cmdBindDescriptorSetsPFN(
            RHICommandBuffer* commandBuffer,
            RHIPipelineBindPoint pipelineBindPoint,
            RHIPipelineLayout* layout,
            uint32_t firstSet,
            uint32_t descriptorSetCount,
            const RHIDescriptorSet* const* pDescriptorSets,
            uint32_t dynamicOffsetCount,
            const uint32_t* pDynamicOffsets) = 0;
        /// 执行 cmdDrawIndexedPFN 对应的处理流程。
        virtual void cmdDrawIndexedPFN(RHICommandBuffer* commandBuffer, uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t vertexOffset, uint32_t firstInstance) = 0;
        /// 执行 cmdClearAttachmentsPFN 对应的处理流程。
        virtual void cmdClearAttachmentsPFN(RHICommandBuffer* commandBuffer, uint32_t attachmentCount, const RHIClearAttachment* pAttachments, uint32_t rectCount, const RHIClearRect* pRects) = 0;

        /// 开始处理命令缓冲区。
        virtual bool beginCommandBuffer(RHICommandBuffer* commandBuffer, const RHICommandBufferBeginInfo* pBeginInfo) = 0;
        /// 执行 cmdCopyImageToBuffer 对应的处理流程。
        virtual void cmdCopyImageToBuffer(RHICommandBuffer* commandBuffer, RHIImage* srcImage, RHIImageLayout srcImageLayout, RHIBuffer* dstBuffer, uint32_t regionCount, const RHIBufferImageCopy* pRegions) = 0;
        /// 执行 cmdCopyImageToImage 对应的处理流程。
        virtual void cmdCopyImageToImage(RHICommandBuffer* commandBuffer, RHIImage* srcImage, RHIImageAspectFlagBits srcFlag, RHIImage* dstImage, RHIImageAspectFlagBits dstFlag, uint32_t width, uint32_t height) = 0;
        /// 执行 cmdCopyBuffer 对应的处理流程。
        virtual void cmdCopyBuffer(RHICommandBuffer* commandBuffer, RHIBuffer* srcBuffer, RHIBuffer* dstBuffer, uint32_t regionCount, RHIBufferCopy* pRegions) = 0;
        /// 执行 cmdDraw 对应的处理流程。
        virtual void cmdDraw(RHICommandBuffer* commandBuffer, uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance) = 0;
        /// 执行 cmdDispatch 对应的处理流程。
        virtual void cmdDispatch(RHICommandBuffer* commandBuffer, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ) = 0;
        /// 执行 cmdDispatchIndirect 对应的处理流程。
        virtual void cmdDispatchIndirect(RHICommandBuffer* commandBuffer, RHIBuffer* buffer, RHIDeviceSize offset) = 0;
        /// 执行 cmdPipelineBarrier 对应的处理流程。
        virtual void cmdPipelineBarrier(RHICommandBuffer* commandBuffer, RHIPipelineStageFlags srcStageMask, RHIPipelineStageFlags dstStageMask, RHIDependencyFlags dependencyFlags, uint32_t memoryBarrierCount, const RHIMemoryBarrier* pMemoryBarriers, uint32_t bufferMemoryBarrierCount, const RHIBufferMemoryBarrier* pBufferMemoryBarriers, uint32_t imageMemoryBarrierCount, const RHIImageMemoryBarrier* pImageMemoryBarriers) = 0;
        /// 结束处理命令缓冲区。
        virtual bool endCommandBuffer(RHICommandBuffer* commandBuffer) = 0;
        /// 更新描述符。
        virtual void updateDescriptorSets(uint32_t descriptorWriteCount, const RHIWriteDescriptorSet* pDescriptorWrites, uint32_t descriptorCopyCount, const RHICopyDescriptorSet* pDescriptorCopies) = 0;
        /// 执行 queueSubmit 对应的处理流程。
        virtual bool queueSubmit(RHIQueue* queue, uint32_t submitCount, const RHISubmitInfo* pSubmits, RHIFence* fence) = 0;
        /// 执行 queueWaitIdle 对应的处理流程。
        virtual bool queueWaitIdle(RHIQueue* queue) = 0;
        /// 重置命令。
        virtual void resetCommandPool() = 0;
        /// 执行 waitForFences 对应的处理流程。
        virtual void waitForFences() = 0;

        // 把少量逐 draw 参数直接写入命令缓冲，避免额外分配 uniform buffer。
        /// 执行 cmdPushConstants 对应的处理流程。
        virtual void cmdPushConstants(RHICommandBuffer* command_buffer,
                                      RHIPipelineLayout* layout,
                                      RHIShaderStageFlags stage_flags,
                                      uint32_t offset,
                                      uint32_t size,
                                      const void* values) = 0;

        // query
        /// 返回设备。
        virtual void getPhysicalDeviceProperties(RHIPhysicalDeviceProperties* pProperties) = 0;
        /// 返回命令缓冲区。
        virtual RHICommandBuffer* getCurrentCommandBuffer() const = 0;
        /// 返回命令缓冲区列表。
        virtual RHICommandBuffer* const* getCommandBufferList() const = 0;
        /// 返回命令。
        virtual RHICommandPool* getCommandPoor() const = 0;
        /// 返回描述符。
        virtual RHIDescriptorPool* getDescriptorPoor() const = 0;
        /// 返回列表。
        virtual RHIFence* const* getFenceList() const = 0;
        /// 返回queue_family_indices 数据。
        virtual QueueFamilyIndices getQueueFamilyIndices() const = 0;
        /// 返回graphics_queue 数据。
        virtual RHIQueue* getGraphicsQueue() const = 0;
        /// 返回compute_queue 数据。
        virtual RHIQueue* getComputeQueue() const = 0;
        /// 返回交换链。
        virtual RHISwapChainDesc getSwapchainInfo() = 0;
        /// 返回图像。
        virtual RHIDepthImageDesc getDepthImageInfo() const = 0;
        /// 返回max_frames_in_flight 数据。
        virtual uint8_t getMaxFramesInFlight() const = 0;
        /// 返回帧索引。
        virtual uint8_t getCurrentFrameIndex() const = 0;
        /// 设置帧索引。
        virtual void setCurrentFrameIndex(uint8_t index) = 0;

        // command write
        /// 开始处理single_time_commands 数据。
        virtual RHICommandBuffer* beginSingleTimeCommands() = 0;
        /// 结束处理single_time_commands 数据。
        virtual void            endSingleTimeCommands(RHICommandBuffer* command_buffer) = 0;
        /// 准备渲染 Pass。
        virtual bool prepareBeforePass(std::function<void()> passUpdateAfterRecreateSwapchain) = 0;
        /// 提交rendering 数据。
        virtual void submitRendering(std::function<void()> passUpdateAfterRecreateSwapchain) = 0;
        /// 执行 pushEvent 对应的处理流程。
        virtual void pushEvent(RHICommandBuffer* commond_buffer, const char* name, const float* color) = 0;
        /// 执行 popEvent 对应的处理流程。
        virtual void popEvent(RHICommandBuffer* commond_buffer) = 0;

        // destory
        /// 清理当前对象。
        virtual void clear() = 0;
        /// 清理交换链。
        virtual void clearSwapchain() = 0;
        /// 销毁default_sampler 数据。
        virtual void destroyDefaultSampler(RHIDefaultSamplerType type) = 0;
        /// 销毁mipmapped_sampler 数据。
        virtual void destroyMipmappedSampler() = 0;
        /// 销毁着色器。
        virtual void destroyShaderModule(RHIShader* shader) = 0;
        /// 销毁semaphore 数据。
        virtual void destroySemaphore(RHISemaphore* semaphore) = 0;
        /// 销毁sampler 数据。
        virtual void destroySampler(RHISampler* sampler) = 0;
        /// 销毁实例。
        virtual void destroyInstance(RHIInstance* instance) = 0;
        /// 销毁图像。
        virtual void destroyImageView(RHIImageView* imageView) = 0;
        /// 销毁图像。
        virtual void destroyImage(RHIImage* image) = 0;
        /// 销毁帧缓冲。
        virtual void destroyFramebuffer(RHIFramebuffer* framebuffer) = 0;
        /// 销毁fence 数据。
        virtual void destroyFence(RHIFence* fence) = 0;
        /// 销毁设备。
        virtual void destroyDevice() = 0;
        /// 销毁命令。
        virtual void destroyCommandPool(RHICommandPool* commandPool) = 0;
        /// 销毁缓冲区。
        virtual void destroyBuffer(RHIBuffer* &buffer) = 0;
        /// 执行 freeCommandBuffers 对应的处理流程。
        virtual void freeCommandBuffers(RHICommandPool* commandPool, uint32_t commandBufferCount, RHICommandBuffer* pCommandBuffers) = 0;

        // memory
        /// 执行 freeMemory 对应的处理流程。
        virtual void freeMemory(RHIDeviceMemory* &memory) = 0;
        /// 执行 mapMemory 对应的处理流程。
        virtual bool mapMemory(RHIDeviceMemory* memory, RHIDeviceSize offset, RHIDeviceSize size, RHIMemoryMapFlags flags, void** ppData) = 0;
        /// 执行 unmapMemory 对应的处理流程。
        virtual void unmapMemory(RHIDeviceMemory* memory) = 0;
        /// 执行 invalidateMappedMemoryRanges 对应的处理流程。
        virtual void invalidateMappedMemoryRanges(void* pNext, RHIDeviceMemory* memory, RHIDeviceSize offset, RHIDeviceSize size) = 0;
        /// 执行 flushMappedMemoryRanges 对应的处理流程。
        virtual void flushMappedMemoryRanges(void* pNext, RHIDeviceMemory* memory, RHIDeviceSize offset, RHIDeviceSize size) = 0;

        //semaphores
        /// 返回纹理。
        virtual RHISemaphore* &getTextureCopySemaphore(uint32_t index) = 0;

    private:
    };

    /// 定义 ~RHI 静态常量。
    inline RHI::~RHI() = default;
} // namespace Piccolo
