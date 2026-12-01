#pragma once

#include "runtime/function/render/interface/rhi.h"
#include "runtime/function/render/interface/vulkan/vulkan_rhi_resource.h"

#include <vk_mem_alloc.h>
#include <vulkan/vulkan.h>

#include <functional>
#include <map>
#include <vector>

namespace Piccolo
{
    

    /// 封装 VulkanRHI 类型相关的数据和操作。
    class VulkanRHI final : public RHI
    {
    public:
        // initialize
        /// 初始化当前对象。
        virtual void initialize(RHIInitInfo init_info) override final;
        /// 准备上下文。
        virtual void prepareContext() override final;

        // allocate and create
        /// 分配命令。
        bool allocateCommandBuffers(const RHICommandBufferAllocateInfo* pAllocateInfo, RHICommandBuffer* &pCommandBuffers) override;
        /// 分配描述符。
        bool allocateDescriptorSets(const RHIDescriptorSetAllocateInfo* pAllocateInfo, RHIDescriptorSet* &pDescriptorSets) override;
        /// 创建交换链。
        void createSwapchain() override;
        /// 重新创建交换链。
        void recreateSwapchain() override;
        /// 创建交换链图像。
        void createSwapchainImageViews() override;
        /// 创建帧缓冲图像。
        void createFramebufferImageAndView() override;
        /// 返回or_create_default_sampler 数据。
        RHISampler* getOrCreateDefaultSampler(RHIDefaultSamplerType type) override;
        /// 返回or_create_mipmap_sampler 数据。
        RHISampler* getOrCreateMipmapSampler(uint32_t width, uint32_t height) override;
        /// 创建着色器。
        RHIShader* createShaderModule(const std::vector<unsigned char>& shader_code) override;
        /// 创建缓冲区。
        void createBuffer(RHIDeviceSize size, RHIBufferUsageFlags usage, RHIMemoryPropertyFlags properties, RHIBuffer* &buffer, RHIDeviceMemory* &buffer_memory) override;
        /// 创建缓冲区。
        void createBufferAndInitialize(RHIBufferUsageFlags usage, RHIMemoryPropertyFlags properties, RHIBuffer*& buffer, RHIDeviceMemory*& buffer_memory, RHIDeviceSize size, void* data = nullptr, int datasize = 0) override;
        /// 创建缓冲区。
        bool createBufferVMA(VmaAllocator allocator,
            const RHIBufferCreateInfo* pBufferCreateInfo,
            const VmaAllocationCreateInfo* pAllocationCreateInfo,
            RHIBuffer* &pBuffer,
            VmaAllocation* pAllocation,
            VmaAllocationInfo* pAllocationInfo) override;
        /// 创建缓冲区。
        bool createBufferWithAlignmentVMA(
            VmaAllocator allocator,
            const RHIBufferCreateInfo* pBufferCreateInfo,
            const VmaAllocationCreateInfo* pAllocationCreateInfo,
            RHIDeviceSize minAlignment,
            RHIBuffer* &pBuffer,
            VmaAllocation* pAllocation,
            VmaAllocationInfo* pAllocationInfo) override;
        /// 复制缓冲区。
        void copyBuffer(RHIBuffer* srcBuffer, RHIBuffer* dstBuffer, RHIDeviceSize srcOffset, RHIDeviceSize dstOffset, RHIDeviceSize size) override;
        /// 创建图像。
        void createImage(uint32_t image_width, uint32_t image_height, RHIFormat format, RHIImageTiling image_tiling, RHIImageUsageFlags image_usage_flags, RHIMemoryPropertyFlags memory_property_flags,
            RHIImage* &image, RHIDeviceMemory* &memory, RHIImageCreateFlags image_create_flags, uint32_t array_layers, uint32_t miplevels) override;
        /// 创建图像。
        void createImageView(RHIImage* image, RHIFormat format, RHIImageAspectFlags image_aspect_flags, RHIImageViewType view_type, uint32_t layout_count, uint32_t miplevels,
            RHIImageView* &image_view) override;
        /// 创建全局图像。
        void createGlobalImage(RHIImage* &image, RHIImageView* &image_view, VmaAllocation& image_allocation, uint32_t texture_image_width, uint32_t texture_image_height, void* texture_image_pixels, RHIFormat texture_image_format, uint32_t miplevels = 0) override;
        /// 创建映射表。
        void createCubeMap(RHIImage* &image, RHIImageView* &image_view, VmaAllocation& image_allocation, uint32_t texture_image_width, uint32_t texture_image_height, std::array<void*, 6> texture_image_pixels, RHIFormat texture_image_format, uint32_t miplevels) override;
        /// 创建命令。
        bool createCommandPool(const RHICommandPoolCreateInfo* pCreateInfo, RHICommandPool* &pCommandPool) override;
        /// 创建描述符。
        bool createDescriptorPool(const RHIDescriptorPoolCreateInfo* pCreateInfo, RHIDescriptorPool* &pDescriptorPool) override;
        /// 创建描述符布局。
        bool createDescriptorSetLayout(const RHIDescriptorSetLayoutCreateInfo* pCreateInfo, RHIDescriptorSetLayout* &pSetLayout) override;
        /// 创建fence 数据。
        bool createFence(const RHIFenceCreateInfo* pCreateInfo, RHIFence* &pFence) override;
        /// 创建帧缓冲。
        bool createFramebuffer(const RHIFramebufferCreateInfo* pCreateInfo, RHIFramebuffer* &pFramebuffer) override;
        /// 创建graphics_pipelines 数据。
        bool createGraphicsPipelines(RHIPipelineCache* pipelineCache, uint32_t createInfoCount, const RHIGraphicsPipelineCreateInfo* pCreateInfos, RHIPipeline* &pPipelines) override;
        /// 创建compute_pipelines 数据。
        bool createComputePipelines(RHIPipelineCache* pipelineCache, uint32_t createInfoCount, const RHIComputePipelineCreateInfo* pCreateInfos, RHIPipeline*& pPipelines) override;
        /// 创建管线布局。
        bool createPipelineLayout(const RHIPipelineLayoutCreateInfo* pCreateInfo, RHIPipelineLayout* &pPipelineLayout) override;
        /// 创建渲染渲染 Pass。
        bool createRenderPass(const RHIRenderPassCreateInfo* pCreateInfo, RHIRenderPass* &pRenderPass) override;
        /// 创建sampler 数据。
        bool createSampler(const RHISamplerCreateInfo* pCreateInfo, RHISampler* &pSampler) override;
        /// 创建semaphore 数据。
        bool createSemaphore(const RHISemaphoreCreateInfo* pCreateInfo, RHISemaphore* &pSemaphore) override;

        // command and command write
        /// 执行 waitForFencesPFN 对应的处理流程。
        bool waitForFencesPFN(uint32_t fenceCount, RHIFence* const* pFence, RHIBool32 waitAll, uint64_t timeout) override;
        /// 重置fences_pfn 数据。
        bool resetFencesPFN(uint32_t fenceCount, RHIFence* const* pFences) override;
        /// 重置命令。
        bool resetCommandPoolPFN(RHICommandPool* commandPool, RHICommandPoolResetFlags flags) override;
        /// 开始处理命令缓冲区。
        bool beginCommandBufferPFN(RHICommandBuffer* commandBuffer, const RHICommandBufferBeginInfo* pBeginInfo) override;
        /// 结束处理命令缓冲区。
        bool endCommandBufferPFN(RHICommandBuffer* commandBuffer) override;
        /// 执行 cmdBeginRenderPassPFN 对应的处理流程。
        void cmdBeginRenderPassPFN(RHICommandBuffer* commandBuffer, const RHIRenderPassBeginInfo* pRenderPassBegin, RHISubpassContents contents) override;
        /// 执行 cmdNextSubpassPFN 对应的处理流程。
        void cmdNextSubpassPFN(RHICommandBuffer* commandBuffer, RHISubpassContents contents) override;
        /// 执行 cmdEndRenderPassPFN 对应的处理流程。
        void cmdEndRenderPassPFN(RHICommandBuffer* commandBuffer) override;
        /// 执行 cmdBindPipelinePFN 对应的处理流程。
        void cmdBindPipelinePFN(RHICommandBuffer* commandBuffer, RHIPipelineBindPoint pipelineBindPoint, RHIPipeline* pipeline) override;
        /// 执行 cmdSetViewportPFN 对应的处理流程。
        void cmdSetViewportPFN(RHICommandBuffer* commandBuffer, uint32_t firstViewport, uint32_t viewportCount, const RHIViewport* pViewports) override;
        /// 执行 cmdSetScissorPFN 对应的处理流程。
        void cmdSetScissorPFN(RHICommandBuffer* commandBuffer, uint32_t firstScissor, uint32_t scissorCount, const RHIRect2D* pScissors) override;
        /// 执行 cmdBindVertexBuffersPFN 对应的处理流程。
        void cmdBindVertexBuffersPFN(
            RHICommandBuffer* commandBuffer,
            uint32_t firstBinding,
            uint32_t bindingCount,
            RHIBuffer* const* pBuffers,
            const RHIDeviceSize* pOffsets) override;
        /// 执行 cmdBindIndexBufferPFN 对应的处理流程。
        void cmdBindIndexBufferPFN(RHICommandBuffer* commandBuffer, RHIBuffer* buffer, RHIDeviceSize offset, RHIIndexType indexType) override;
        /// 执行 cmdBindDescriptorSetsPFN 对应的处理流程。
        void cmdBindDescriptorSetsPFN(
            RHICommandBuffer* commandBuffer,
            RHIPipelineBindPoint pipelineBindPoint,
            RHIPipelineLayout* layout,
            uint32_t firstSet,
            uint32_t descriptorSetCount,
            const RHIDescriptorSet* const* pDescriptorSets,
            uint32_t dynamicOffsetCount,
            const uint32_t* pDynamicOffsets) override;
        /// 执行 cmdDrawIndexedPFN 对应的处理流程。
        void cmdDrawIndexedPFN(RHICommandBuffer* commandBuffer, uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t vertexOffset, uint32_t firstInstance) override;
        /// 执行 cmdClearAttachmentsPFN 对应的处理流程。
        void cmdClearAttachmentsPFN(RHICommandBuffer* commandBuffer, uint32_t attachmentCount, const RHIClearAttachment* pAttachments, uint32_t rectCount, const RHIClearRect* pRects) override;

        /// 开始处理命令缓冲区。
        bool beginCommandBuffer(RHICommandBuffer* commandBuffer, const RHICommandBufferBeginInfo* pBeginInfo) override;
        /// 执行 cmdCopyImageToBuffer 对应的处理流程。
        void cmdCopyImageToBuffer(RHICommandBuffer* commandBuffer, RHIImage* srcImage, RHIImageLayout srcImageLayout, RHIBuffer* dstBuffer, uint32_t regionCount, const RHIBufferImageCopy* pRegions) override;
        /// 执行 cmdCopyImageToImage 对应的处理流程。
        void cmdCopyImageToImage(RHICommandBuffer* commandBuffer, RHIImage* srcImage, RHIImageAspectFlagBits srcFlag, RHIImage* dstImage, RHIImageAspectFlagBits dstFlag, uint32_t width, uint32_t height) override;
        /// 执行 cmdCopyBuffer 对应的处理流程。
        void cmdCopyBuffer(RHICommandBuffer* commandBuffer, RHIBuffer* srcBuffer, RHIBuffer* dstBuffer, uint32_t regionCount, RHIBufferCopy* pRegions) override;
        /// 执行 cmdDraw 对应的处理流程。
        void cmdDraw(RHICommandBuffer* commandBuffer, uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance) override;
        /// 执行 cmdPushConstants 对应的处理流程。
        void cmdPushConstants(RHICommandBuffer* command_buffer,
                              RHIPipelineLayout* layout,
                              RHIShaderStageFlags stage_flags,
                              uint32_t offset,
                              uint32_t size,
                              const void* values) override;
        /// 执行 cmdDispatch 对应的处理流程。
        void cmdDispatch(RHICommandBuffer* commandBuffer, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ) override;
        /// 执行 cmdDispatchIndirect 对应的处理流程。
        void cmdDispatchIndirect(RHICommandBuffer* commandBuffer, RHIBuffer* buffer, RHIDeviceSize offset) override;
        /// 执行 cmdPipelineBarrier 对应的处理流程。
        void cmdPipelineBarrier(RHICommandBuffer* commandBuffer, RHIPipelineStageFlags srcStageMask, RHIPipelineStageFlags dstStageMask, RHIDependencyFlags dependencyFlags, uint32_t memoryBarrierCount, const RHIMemoryBarrier* pMemoryBarriers, uint32_t bufferMemoryBarrierCount, const RHIBufferMemoryBarrier* pBufferMemoryBarriers, uint32_t imageMemoryBarrierCount, const RHIImageMemoryBarrier* pImageMemoryBarriers) override;
        /// 结束处理命令缓冲区。
        bool endCommandBuffer(RHICommandBuffer* commandBuffer) override;
        /// 更新描述符。
        void updateDescriptorSets(uint32_t descriptorWriteCount, const RHIWriteDescriptorSet* pDescriptorWrites, uint32_t descriptorCopyCount, const RHICopyDescriptorSet* pDescriptorCopies) override;
        /// 执行 queueSubmit 对应的处理流程。
        bool queueSubmit(RHIQueue* queue, uint32_t submitCount, const RHISubmitInfo* pSubmits, RHIFence* fence) override;
        /// 执行 queueWaitIdle 对应的处理流程。
        bool queueWaitIdle(RHIQueue* queue) override;
        /// 重置命令。
        void resetCommandPool() override;
        /// 执行 waitForFences 对应的处理流程。
        void waitForFences() override;
        /// 执行 waitForFences 对应的处理流程。
        bool waitForFences(uint32_t fenceCount, const RHIFence* const* pFences, RHIBool32 waitAll, uint64_t timeout);

        // query
        /// 返回设备。
        void getPhysicalDeviceProperties(RHIPhysicalDeviceProperties* pProperties) override;
        /// 返回命令缓冲区。
        RHICommandBuffer* getCurrentCommandBuffer() const override;
        /// 返回命令缓冲区列表。
        RHICommandBuffer* const* getCommandBufferList() const override;
        /// 返回命令。
        RHICommandPool* getCommandPoor() const override;
        /// 返回描述符。
        RHIDescriptorPool* getDescriptorPoor()const override;
        /// 返回列表。
        RHIFence* const* getFenceList() const override;
        /// 返回queue_family_indices 数据。
        QueueFamilyIndices getQueueFamilyIndices() const override;
        /// 返回graphics_queue 数据。
        RHIQueue* getGraphicsQueue() const override;
        /// 返回compute_queue 数据。
        RHIQueue* getComputeQueue() const override;
        /// 返回交换链。
        RHISwapChainDesc getSwapchainInfo() override;
        /// 返回图像。
        RHIDepthImageDesc getDepthImageInfo() const override;
        /// 返回max_frames_in_flight 数据。
        uint8_t getMaxFramesInFlight() const override;
        /// 返回帧索引。
        uint8_t getCurrentFrameIndex() const override;
        /// 设置帧索引。
        void setCurrentFrameIndex(uint8_t index) override;

        // command write
        /// 开始处理single_time_commands 数据。
        RHICommandBuffer* beginSingleTimeCommands() override;
        /// 结束处理single_time_commands 数据。
        void            endSingleTimeCommands(RHICommandBuffer* command_buffer) override;
        /// 准备渲染 Pass。
        bool prepareBeforePass(std::function<void()> passUpdateAfterRecreateSwapchain) override;
        /// 提交rendering 数据。
        void submitRendering(std::function<void()> passUpdateAfterRecreateSwapchain) override;
        /// 执行 pushEvent 对应的处理流程。
        void pushEvent(RHICommandBuffer* commond_buffer, const char* name, const float* color) override;
        /// 执行 popEvent 对应的处理流程。
        void popEvent(RHICommandBuffer* commond_buffer) override;

        // destory
        /// 释放 VulkanRHI 实例所需的状态。
        virtual ~VulkanRHI() override final;
        /// 清理当前对象。
        void clear() override;
        /// 清理交换链。
        void clearSwapchain() override;
        /// 销毁default_sampler 数据。
        void destroyDefaultSampler(RHIDefaultSamplerType type) override;
        /// 销毁mipmapped_sampler 数据。
        void destroyMipmappedSampler() override;
        /// 销毁着色器。
        void destroyShaderModule(RHIShader* shader) override;
        /// 销毁semaphore 数据。
        void destroySemaphore(RHISemaphore* semaphore) override;
        /// 销毁sampler 数据。
        void destroySampler(RHISampler* sampler) override;
        /// 销毁实例。
        void destroyInstance(RHIInstance* instance) override;
        /// 销毁图像。
        void destroyImageView(RHIImageView* imageView) override;
        /// 销毁图像。
        void destroyImage(RHIImage* image) override;
        /// 销毁帧缓冲。
        void destroyFramebuffer(RHIFramebuffer* framebuffer) override;
        /// 销毁fence 数据。
        void destroyFence(RHIFence* fence) override;
        /// 销毁设备。
        void destroyDevice() override;
        /// 销毁命令。
        void destroyCommandPool(RHICommandPool* commandPool) override;
        /// 销毁缓冲区。
        void destroyBuffer(RHIBuffer* &buffer) override;
        /// 执行 freeCommandBuffers 对应的处理流程。
        void freeCommandBuffers(RHICommandPool* commandPool, uint32_t commandBufferCount, RHICommandBuffer* pCommandBuffers) override;

        // memory
        /// 执行 freeMemory 对应的处理流程。
        void freeMemory(RHIDeviceMemory* &memory) override;
        /// 执行 mapMemory 对应的处理流程。
        bool mapMemory(RHIDeviceMemory* memory, RHIDeviceSize offset, RHIDeviceSize size, RHIMemoryMapFlags flags, void** ppData) override;
        /// 执行 unmapMemory 对应的处理流程。
        void unmapMemory(RHIDeviceMemory* memory) override;
        /// 执行 invalidateMappedMemoryRanges 对应的处理流程。
        void invalidateMappedMemoryRanges(void* pNext, RHIDeviceMemory* memory, RHIDeviceSize offset, RHIDeviceSize size) override;
        /// 执行 flushMappedMemoryRanges 对应的处理流程。
        void flushMappedMemoryRanges(void* pNext, RHIDeviceMemory* memory, RHIDeviceSize offset, RHIDeviceSize size) override;
        
        //semaphores
        /// 返回纹理。
        RHISemaphore* &getTextureCopySemaphore(uint32_t index) override;
    public:
        /// 保存当前对象使用的k_max_frames_in_flight 数据。
        static uint8_t const k_max_frames_in_flight {3};

        
        /// 引用当前流程使用的m_graphics_queue 数据。
        RHIQueue* m_graphics_queue{ nullptr };
        /// 引用当前流程使用的m_compute_queue 数据。
        RHIQueue* m_compute_queue{ nullptr };

        /// 保存当前对象使用的交换链图像。
        RHIFormat m_swapchain_image_format{ RHI_FORMAT_UNDEFINED };
        /// 引用当前流程使用的交换链。
        std::vector<RHIImageView*> m_swapchain_imageviews;
        /// 保存当前对象使用的交换链范围。
        RHIExtent2D m_swapchain_extent;
        /// 保存当前对象使用的m_viewport 数据。
        RHIViewport m_viewport;
        /// 保存当前对象使用的m_scissor 数据。
        RHIRect2D m_scissor;

        /// 保存当前对象使用的图像。
        RHIFormat m_depth_image_format{ RHI_FORMAT_UNDEFINED };
        RHIImageView* m_depth_image_view = new VulkanImageView();

        RHIFence* m_rhi_is_frame_in_flight_fences[k_max_frames_in_flight];

        RHIDescriptorPool* m_descriptor_pool = new VulkanDescriptorPool();

        /// 引用当前流程使用的命令。
        RHICommandPool* m_rhi_command_pool; 

        RHICommandBuffer* m_command_buffers[k_max_frames_in_flight];
        RHICommandBuffer* m_current_command_buffer = new VulkanCommandBuffer();

        /// 保存当前对象使用的m_queue_indices 数据。
        QueueFamilyIndices m_queue_indices;

        /// 引用当前流程使用的窗口。
        GLFWwindow*        m_window {nullptr};
        /// 保存当前对象使用的实例。
        VkInstance         m_instance {nullptr};
        /// 保存当前对象使用的m_surface 数据。
        VkSurfaceKHR       m_surface {nullptr};
        /// 保存当前对象使用的设备。
        VkPhysicalDevice   m_physical_device {nullptr};
        /// 保存当前对象使用的设备。
        VkDevice           m_device {nullptr};
        /// 保存当前对象使用的m_present_queue 数据。
        VkQueue            m_present_queue {nullptr};

        /// 保存当前对象使用的交换链。
        VkSwapchainKHR           m_swapchain {nullptr};
        /// 保存当前流程维护的交换链集合。
        std::vector<VkImage>     m_swapchain_images;

        RHIImage*        m_depth_image = new VulkanImage();
        /// 保存当前对象使用的图像内存。
        VkDeviceMemory m_depth_image_memory {nullptr};

        /// 保存当前流程维护的交换链集合。
        std::vector<VkFramebuffer> m_swapchain_framebuffers;

        // asset allocator use VMA library
        /// 保存当前对象使用的m_assets_allocator 数据。
        VmaAllocator m_assets_allocator;

        // function pointers
        /// 保存当前对象使用的_vkCmdBeginDebugUtilsLabelEXT 数据。
        PFN_vkCmdBeginDebugUtilsLabelEXT _vkCmdBeginDebugUtilsLabelEXT;
        /// 保存当前对象使用的_vkCmdEndDebugUtilsLabelEXT 数据。
        PFN_vkCmdEndDebugUtilsLabelEXT   _vkCmdEndDebugUtilsLabelEXT;
        /// 保存当前对象使用的_vkWaitForFences 数据。
        PFN_vkWaitForFences         _vkWaitForFences;
        /// 保存当前流程维护的_vkResetFences 数据集合。
        PFN_vkResetFences           _vkResetFences;
        /// 保存当前流程维护的命令集合。
        PFN_vkResetCommandPool      _vkResetCommandPool;
        /// 保存当前对象使用的命令缓冲区。
        PFN_vkBeginCommandBuffer    _vkBeginCommandBuffer;
        /// 保存当前对象使用的命令缓冲区。
        PFN_vkEndCommandBuffer      _vkEndCommandBuffer;
        /// 保存当前对象使用的渲染渲染 Pass。
        PFN_vkCmdBeginRenderPass    _vkCmdBeginRenderPass;
        /// 保存当前对象使用的_vkCmdNextSubpass 数据。
        PFN_vkCmdNextSubpass        _vkCmdNextSubpass;
        /// 保存当前对象使用的渲染渲染 Pass。
        PFN_vkCmdEndRenderPass      _vkCmdEndRenderPass;
        /// 保存当前对象使用的管线。
        PFN_vkCmdBindPipeline       _vkCmdBindPipeline;
        /// 保存当前对象使用的_vkCmdSetViewport 数据。
        PFN_vkCmdSetViewport        _vkCmdSetViewport;
        /// 保存当前对象使用的_vkCmdSetScissor 数据。
        PFN_vkCmdSetScissor         _vkCmdSetScissor;
        /// 保存当前对象使用的顶点。
        PFN_vkCmdBindVertexBuffers  _vkCmdBindVertexBuffers;
        /// 保存当前对象使用的索引缓冲区。
        PFN_vkCmdBindIndexBuffer    _vkCmdBindIndexBuffer;
        /// 保存当前对象使用的描述符。
        PFN_vkCmdBindDescriptorSets _vkCmdBindDescriptorSets;
        /// 保存当前对象使用的_vkCmdDrawIndexed 数据。
        PFN_vkCmdDrawIndexed        _vkCmdDrawIndexed;
        /// 保存当前对象使用的_vkCmdClearAttachments 数据。
        PFN_vkCmdClearAttachments   _vkCmdClearAttachments;

        // global descriptor pool
        /// 保存当前对象使用的描述符。
        VkDescriptorPool m_vk_descriptor_pool;

        // command pool and buffers
        /// 保存当前对象使用的帧索引。
        uint8_t              m_current_frame_index {0};
        VkCommandPool        m_command_pools[k_max_frames_in_flight];
        VkCommandBuffer      m_vk_command_buffers[k_max_frames_in_flight];
        VkSemaphore          m_image_available_for_render_semaphores[k_max_frames_in_flight];
        VkSemaphore          m_image_finished_for_presentation_semaphores[k_max_frames_in_flight];
        RHISemaphore*        m_image_available_for_texturescopy_semaphores[k_max_frames_in_flight];
        VkFence              m_is_frame_in_flight_fences[k_max_frames_in_flight];

        // TODO: set
        /// 保存当前对象使用的命令缓冲区。
        VkCommandBuffer   m_vk_current_command_buffer;

        /// 保存当前对象使用的交换链图像索引。
        uint32_t m_current_swapchain_image_index;

    private:
        /// 引用当前流程使用的m_validation_layers 数据。
        const std::vector<char const*> m_validation_layers {"VK_LAYER_KHRONOS_validation"};
        /// 保存当前对象使用的m_vulkan_api_version 数据。
        uint32_t                       m_vulkan_api_version {VK_API_VERSION_1_0};

        std::vector<char const*> m_device_extensions = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};

        // default sampler cache
        /// 引用当前流程使用的nullptr 数据。
        RHISampler* m_linear_sampler = nullptr;
        /// 引用当前流程使用的nullptr 数据。
        RHISampler* m_nearest_sampler = nullptr;
        /// 引用当前流程使用的映射表。
        std::map<uint32_t, RHISampler*> m_mipmap_sampler_map;

    private:
        /// 创建实例。
        void createInstance();
        /// 初始化debug_messenger 数据。
        void initializeDebugMessenger();
        /// 创建窗口。
        void createWindowSurface();
        /// 初始化设备。
        void initializePhysicalDevice();
        /// 创建设备。
        void createLogicalDevice();
        /// 创建命令。
        void createCommandPool() override;;
        /// 创建命令。
        void createCommandBuffers();
        /// 创建描述符。
        void createDescriptorPool();
        /// 创建sync_primitives 数据。
        void createSyncPrimitives();
        /// 创建资产。
        void createAssetAllocator();

    public:
        /// 检查光源阴影。
        bool isPointLightShadowEnabled() override;

    private:
        /// 记录m_enable_validation_Layers 数据是否成立或启用。
        bool m_enable_validation_Layers{ true };
        /// 记录m_enable_debug_utils_label 数据是否成立或启用。
        bool m_enable_debug_utils_label{ true };
        /// 记录光源阴影是否成立或启用。
        bool m_enable_point_light_shadow{ true };

        // used in descriptor pool creation
        /// 保存当前对象使用的顶点网格。
        uint32_t m_max_vertex_blending_mesh_count{ 256 };
        /// 保存当前对象使用的材质。
        uint32_t m_max_material_count{ 256 };

        /// 检查validation_layer_support 数据。
        bool                     checkValidationLayerSupport();
        /// 返回required_extensions 数据。
        std::vector<const char*> getRequiredExtensions();
        /// 执行 populateDebugMessengerCreateInfo 对应的处理流程。
        void                     populateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo);

        /// 保存当前对象使用的nullptr 数据。
        VkDebugUtilsMessengerEXT m_debug_messenger = nullptr;
        /// 创建debug_utils_messenger_ext 数据。
        VkResult                 createDebugUtilsMessengerEXT(VkInstance                                instance,
                                                              const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo,
                                                              const VkAllocationCallbacks*              pAllocator,
                                                              VkDebugUtilsMessengerEXT*                 pDebugMessenger);
        /// 销毁debug_utils_messenger_ext 数据。
        void                     destroyDebugUtilsMessengerEXT(VkInstance                   instance,
                                                               VkDebugUtilsMessengerEXT     debugMessenger,
                                                               const VkAllocationCallbacks* pAllocator);

        /// 查找queue_families 数据。
        QueueFamilyIndices      findQueueFamilies(VkPhysicalDevice physical_device);
        /// 检查设备。
        bool                    checkDeviceExtensionSupport(VkPhysicalDevice physical_device);
        /// 检查设备。
        bool                    isDeviceSuitable(VkPhysicalDevice physical_device);
        /// 执行 querySwapChainSupport 对应的处理流程。
        SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice physical_device);

        /// 查找depth_format 数据。
        VkFormat findDepthFormat();
        /// 查找supported_format 数据。
        VkFormat findSupportedFormat(const std::vector<VkFormat>& candidates,
                                     VkImageTiling                tiling,
                                     VkFormatFeatureFlags         features);

        VkSurfaceFormatKHR
        /// 执行 chooseSwapchainSurfaceFormatFromDetails 对应的处理流程。
        chooseSwapchainSurfaceFormatFromDetails(const std::vector<VkSurfaceFormatKHR>& available_surface_formats);
        VkPresentModeKHR
                   /// 执行 chooseSwapchainPresentModeFromDetails 对应的处理流程。
                   chooseSwapchainPresentModeFromDetails(const std::vector<VkPresentModeKHR>& available_present_modes);
        /// 执行 chooseSwapchainExtentFromDetails 对应的处理流程。
        VkExtent2D chooseSwapchainExtentFromDetails(const VkSurfaceCapabilitiesKHR& capabilities);
    };
} // namespace Piccolo
