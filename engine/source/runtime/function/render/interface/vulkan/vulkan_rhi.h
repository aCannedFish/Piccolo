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
        /// 创建RenderPass。
        bool createRenderPass(const RHIRenderPassCreateInfo* pCreateInfo, RHIRenderPass* &pRenderPass) override;
        /// 创建sampler 数据。
        bool createSampler(const RHISamplerCreateInfo* pCreateInfo, RHISampler* &pSampler) override;
        /// 创建semaphore 数据。
        bool createSemaphore(const RHISemaphoreCreateInfo* pCreateInfo, RHISemaphore* &pSemaphore) override;

        // command and command write
        /// 等待for_fences_pfn 数据。
        bool waitForFencesPFN(uint32_t fenceCount, RHIFence* const* pFence, RHIBool32 waitAll, uint64_t timeout) override;
        /// 重置fences_pfn 数据。
        bool resetFencesPFN(uint32_t fenceCount, RHIFence* const* pFences) override;
        /// 重置命令。
        bool resetCommandPoolPFN(RHICommandPool* commandPool, RHICommandPoolResetFlags flags) override;
        /// 开始处理命令缓冲区。
        bool beginCommandBufferPFN(RHICommandBuffer* commandBuffer, const RHICommandBufferBeginInfo* pBeginInfo) override;
        /// 结束处理命令缓冲区。
        bool endCommandBufferPFN(RHICommandBuffer* commandBuffer) override;
        /// 向命令缓冲记录RenderPass。
        void cmdBeginRenderPassPFN(RHICommandBuffer* commandBuffer, const RHIRenderPassBeginInfo* pRenderPassBegin, RHISubpassContents contents) override;
        /// 向命令缓冲记录next_subpass_pfn 数据。
        void cmdNextSubpassPFN(RHICommandBuffer* commandBuffer, RHISubpassContents contents) override;
        /// 向命令缓冲记录RenderPass。
        void cmdEndRenderPassPFN(RHICommandBuffer* commandBuffer) override;
        /// 向命令缓冲记录管线。
        void cmdBindPipelinePFN(RHICommandBuffer* commandBuffer, RHIPipelineBindPoint pipelineBindPoint, RHIPipeline* pipeline) override;
        /// 向命令缓冲记录视口。
        void cmdSetViewportPFN(RHICommandBuffer* commandBuffer, uint32_t firstViewport, uint32_t viewportCount, const RHIViewport* pViewports) override;
        /// 向命令缓冲记录set_scissor_pfn 数据。
        void cmdSetScissorPFN(RHICommandBuffer* commandBuffer, uint32_t firstScissor, uint32_t scissorCount, const RHIRect2D* pScissors) override;
        /// 向命令缓冲记录顶点。
        void cmdBindVertexBuffersPFN(
            RHICommandBuffer* commandBuffer,
            uint32_t firstBinding,
            uint32_t bindingCount,
            RHIBuffer* const* pBuffers,
            const RHIDeviceSize* pOffsets) override;
        /// 向命令缓冲记录索引缓冲区。
        void cmdBindIndexBufferPFN(RHICommandBuffer* commandBuffer, RHIBuffer* buffer, RHIDeviceSize offset, RHIIndexType indexType) override;
        /// 向命令缓冲记录描述符。
        void cmdBindDescriptorSetsPFN(
            RHICommandBuffer* commandBuffer,
            RHIPipelineBindPoint pipelineBindPoint,
            RHIPipelineLayout* layout,
            uint32_t firstSet,
            uint32_t descriptorSetCount,
            const RHIDescriptorSet* const* pDescriptorSets,
            uint32_t dynamicOffsetCount,
            const uint32_t* pDynamicOffsets) override;
        /// 向命令缓冲记录draw_indexed_pfn 数据。
        void cmdDrawIndexedPFN(RHICommandBuffer* commandBuffer, uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t vertexOffset, uint32_t firstInstance) override;
        /// 向命令缓冲记录clear_attachments_pfn 数据。
        void cmdClearAttachmentsPFN(RHICommandBuffer* commandBuffer, uint32_t attachmentCount, const RHIClearAttachment* pAttachments, uint32_t rectCount, const RHIClearRect* pRects) override;

        /// 开始处理命令缓冲区。
        bool beginCommandBuffer(RHICommandBuffer* commandBuffer, const RHICommandBufferBeginInfo* pBeginInfo) override;
        /// 向命令缓冲记录图像缓冲区。
        void cmdCopyImageToBuffer(RHICommandBuffer* commandBuffer, RHIImage* srcImage, RHIImageLayout srcImageLayout, RHIBuffer* dstBuffer, uint32_t regionCount, const RHIBufferImageCopy* pRegions) override;
        /// 向命令缓冲记录图像图像。
        void cmdCopyImageToImage(RHICommandBuffer* commandBuffer, RHIImage* srcImage, RHIImageAspectFlagBits srcFlag, RHIImage* dstImage, RHIImageAspectFlagBits dstFlag, uint32_t width, uint32_t height) override;
        /// 向命令缓冲记录缓冲区。
        void cmdCopyBuffer(RHICommandBuffer* commandBuffer, RHIBuffer* srcBuffer, RHIBuffer* dstBuffer, uint32_t regionCount, RHIBufferCopy* pRegions) override;
        /// 向命令缓冲记录draw 数据。
        void cmdDraw(RHICommandBuffer* commandBuffer, uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance) override;
        /// 向命令缓冲记录push_constants 数据。
        void cmdPushConstants(RHICommandBuffer* command_buffer,
                              RHIPipelineLayout* layout,
                              RHIShaderStageFlags stage_flags,
                              uint32_t offset,
                              uint32_t size,
                              const void* values) override;
        /// 向命令缓冲记录dispatch 数据。
        void cmdDispatch(RHICommandBuffer* commandBuffer, uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ) override;
        /// 向命令缓冲记录dispatch_indirect 数据。
        void cmdDispatchIndirect(RHICommandBuffer* commandBuffer, RHIBuffer* buffer, RHIDeviceSize offset) override;
        /// 向命令缓冲记录管线。
        void cmdPipelineBarrier(RHICommandBuffer* commandBuffer, RHIPipelineStageFlags srcStageMask, RHIPipelineStageFlags dstStageMask, RHIDependencyFlags dependencyFlags, uint32_t memoryBarrierCount, const RHIMemoryBarrier* pMemoryBarriers, uint32_t bufferMemoryBarrierCount, const RHIBufferMemoryBarrier* pBufferMemoryBarriers, uint32_t imageMemoryBarrierCount, const RHIImageMemoryBarrier* pImageMemoryBarriers) override;
        /// 结束处理命令缓冲区。
        bool endCommandBuffer(RHICommandBuffer* commandBuffer) override;
        /// 更新描述符。
        void updateDescriptorSets(uint32_t descriptorWriteCount, const RHIWriteDescriptorSet* pDescriptorWrites, uint32_t descriptorCopyCount, const RHICopyDescriptorSet* pDescriptorCopies) override;
        /// 提交到队列submit 数据。
        bool queueSubmit(RHIQueue* queue, uint32_t submitCount, const RHISubmitInfo* pSubmits, RHIFence* fence) override;
        /// 提交到队列wait_idle 数据。
        bool queueWaitIdle(RHIQueue* queue) override;
        /// 重置命令。
        void resetCommandPool() override;
        /// 等待for_fences 数据。
        void waitForFences() override;
        /// 等待for_fences 数据。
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
        /// 压入事件。
        void pushEvent(RHICommandBuffer* commond_buffer, const char* name, const float* color) override;
        /// 弹出事件。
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
        /// 释放命令。
        void freeCommandBuffers(RHICommandPool* commandPool, uint32_t commandBufferCount, RHICommandBuffer* pCommandBuffers) override;

        // memory
        /// 释放内存。
        void freeMemory(RHIDeviceMemory* &memory) override;
        /// 把指定设备内存范围映射到主机地址空间。
        bool mapMemory(RHIDeviceMemory* memory, RHIDeviceSize offset, RHIDeviceSize size, RHIMemoryMapFlags flags, void** ppData) override;
        /// 结束指定设备内存的主机映射。
        void unmapMemory(RHIDeviceMemory* memory) override;
        /// 使主机映射范围失效，以便读取设备写入的数据。
        void invalidateMappedMemoryRanges(void* pNext, RHIDeviceMemory* memory, RHIDeviceSize offset, RHIDeviceSize size) override;
        /// 刷新内存。
        void flushMappedMemoryRanges(void* pNext, RHIDeviceMemory* memory, RHIDeviceSize offset, RHIDeviceSize size) override;
        
        //semaphores
        /// 返回纹理。
        RHISemaphore* &getTextureCopySemaphore(uint32_t index) override;
    public:
        /// 保存最大值帧在途帧。
        static uint8_t const k_max_frames_in_flight {3};

        
        /// 持有图形队列队列的引用或句柄。
        RHIQueue* m_graphics_queue{ nullptr };
        /// 持有计算管线队列的引用或句柄。
        RHIQueue* m_compute_queue{ nullptr };

        /// 保存交换链图像。
        RHIFormat m_swapchain_image_format{ RHI_FORMAT_UNDEFINED };
        /// 持有交换链的引用或句柄。
        std::vector<RHIImageView*> m_swapchain_imageviews;
        /// 保存交换链范围。
        RHIExtent2D m_swapchain_extent;
        /// 保存视口。
        RHIViewport m_viewport;
        /// 保存裁剪矩形。
        RHIRect2D m_scissor;

        /// 保存图像。
        RHIFormat m_depth_image_format{ RHI_FORMAT_UNDEFINED };
        RHIImageView* m_depth_image_view = new VulkanImageView();

        /// 引用当前流程使用的RHI 后端状态帧在途帧。
        RHIFence* m_rhi_is_frame_in_flight_fences[k_max_frames_in_flight];

        RHIDescriptorPool* m_descriptor_pool = new VulkanDescriptorPool();

        /// 持有命令的引用或句柄。
        RHICommandPool* m_rhi_command_pool; 

        /// 引用当前流程使用的命令。
        RHICommandBuffer* m_command_buffers[k_max_frames_in_flight];
        RHICommandBuffer* m_current_command_buffer = new VulkanCommandBuffer();

        /// 保存队列索引。
        QueueFamilyIndices m_queue_indices;

        /// 持有窗口的引用或句柄。
        GLFWwindow*        m_window {nullptr};
        /// 保存实例。
        VkInstance         m_instance {nullptr};
        /// 保存表面。
        VkSurfaceKHR       m_surface {nullptr};
        /// 保存设备。
        VkPhysicalDevice   m_physical_device {nullptr};
        /// 保存设备。
        VkDevice           m_device {nullptr};
        /// 保存呈现模式队列。
        VkQueue            m_present_queue {nullptr};

        /// 保存交换链。
        VkSwapchainKHR           m_swapchain {nullptr};
        /// 保存交换链集合。
        std::vector<VkImage>     m_swapchain_images;

        RHIImage*        m_depth_image = new VulkanImage();
        /// 保存图像内存。
        VkDeviceMemory m_depth_image_memory {nullptr};

        /// 保存交换链集合。
        std::vector<VkFramebuffer> m_swapchain_framebuffers;

        // asset allocator use VMA library
        /// 保存分配器集合。
        VmaAllocator m_assets_allocator;

        // function pointers
        /// 保存Vulkan 对象调试状态标签。
        PFN_vkCmdBeginDebugUtilsLabelEXT _vkCmdBeginDebugUtilsLabelEXT;
        /// 保存Vulkan 对象调试状态标签。
        PFN_vkCmdEndDebugUtilsLabelEXT   _vkCmdEndDebugUtilsLabelEXT;
        /// 保存Vulkan 对象等待条件。
        PFN_vkWaitForFences         _vkWaitForFences;
        /// 保存Vulkan 对象集合。
        PFN_vkResetFences           _vkResetFences;
        /// 保存命令集合。
        PFN_vkResetCommandPool      _vkResetCommandPool;
        /// 保存命令缓冲区。
        PFN_vkBeginCommandBuffer    _vkBeginCommandBuffer;
        /// 保存命令缓冲区。
        PFN_vkEndCommandBuffer      _vkEndCommandBuffer;
        /// 保存RenderPass。
        PFN_vkCmdBeginRenderPass    _vkCmdBeginRenderPass;
        /// 保存Vulkan 对象下一个值subpass。
        PFN_vkCmdNextSubpass        _vkCmdNextSubpass;
        /// 保存RenderPass。
        PFN_vkCmdEndRenderPass      _vkCmdEndRenderPass;
        /// 保存管线。
        PFN_vkCmdBindPipeline       _vkCmdBindPipeline;
        /// 保存Vulkan 对象视口。
        PFN_vkCmdSetViewport        _vkCmdSetViewport;
        /// 保存Vulkan 对象裁剪矩形。
        PFN_vkCmdSetScissor         _vkCmdSetScissor;
        /// 保存顶点。
        PFN_vkCmdBindVertexBuffers  _vkCmdBindVertexBuffers;
        /// 保存索引缓冲区。
        PFN_vkCmdBindIndexBuffer    _vkCmdBindIndexBuffer;
        /// 保存描述符。
        PFN_vkCmdBindDescriptorSets _vkCmdBindDescriptorSets;
        /// 保存Vulkan 对象绘制参数。
        PFN_vkCmdDrawIndexed        _vkCmdDrawIndexed;
        /// 保存Vulkan 对象清除参数。
        PFN_vkCmdClearAttachments   _vkCmdClearAttachments;

        // global descriptor pool
        /// 保存描述符。
        VkDescriptorPool m_vk_descriptor_pool;

        // command pool and buffers
        /// 保存帧索引。
        uint8_t              m_current_frame_index {0};
        /// 保存当前对象使用的命令。
        VkCommandPool        m_command_pools[k_max_frames_in_flight];
        /// 保存当前对象使用的Vulkan 对象命令。
        VkCommandBuffer      m_vk_command_buffers[k_max_frames_in_flight];
        /// 保存当前流程维护的图像渲染信号量集合。
        VkSemaphore          m_image_available_for_render_semaphores[k_max_frames_in_flight];
        /// 保存当前流程维护的图像信号量集合。
        VkSemaphore          m_image_finished_for_presentation_semaphores[k_max_frames_in_flight];
        /// 引用当前流程使用的图像信号量。
        RHISemaphore*        m_image_available_for_texturescopy_semaphores[k_max_frames_in_flight];
        /// 记录状态帧在途帧是否成立或启用。
        VkFence              m_is_frame_in_flight_fences[k_max_frames_in_flight];

        // TODO: set
        /// 保存命令缓冲区。
        VkCommandBuffer   m_vk_current_command_buffer;

        /// 保存交换链图像索引。
        uint32_t m_current_swapchain_image_index;

    private:
        /// 持有验证层的引用或句柄。
        const std::vector<char const*> m_validation_layers {"VK_LAYER_KHRONOS_validation"};
        /// 保存Vulkan 对象API 版本。
        uint32_t                       m_vulkan_api_version {VK_API_VERSION_1_0};

        /// 引用当前流程使用的设备。
        std::vector<char const*> m_device_extensions = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};

        // default sampler cache
        /// 持有线性采样器采样器的引用或句柄。
        RHISampler* m_linear_sampler = nullptr;
        /// 持有最近点采样器采样器的引用或句柄。
        RHISampler* m_nearest_sampler = nullptr;
        /// 持有映射表的引用或句柄。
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
        /// 标记验证层是否启用。
        bool m_enable_validation_Layers{ true };
        /// 标记调试状态标签是否启用。
        bool m_enable_debug_utils_label{ true };
        /// 标记光源阴影是否启用。
        bool m_enable_point_light_shadow{ true };

        // used in descriptor pool creation
        /// 保存顶点网格。
        uint32_t m_max_vertex_blending_mesh_count{ 256 };
        /// 保存材质。
        uint32_t m_max_material_count{ 256 };

        /// 检查validation_layer_support 数据。
        bool                     checkValidationLayerSupport();
        /// 返回required_extensions 数据。
        std::vector<const char*> getRequiredExtensions();
        /// 填充debug_messenger_create_info 数据。
        void                     populateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo);

        /// 保存调试状态。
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
        /// 查询交换缓冲。
        SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice physical_device);

        /// 查找depth_format 数据。
        VkFormat findDepthFormat();
        /// 查找supported_format 数据。
        VkFormat findSupportedFormat(const std::vector<VkFormat>& candidates,
                                     VkImageTiling                tiling,
                                     VkFormatFeatureFlags         features);

        VkSurfaceFormatKHR
        /// 选择交换链。
        chooseSwapchainSurfaceFormatFromDetails(const std::vector<VkSurfaceFormatKHR>& available_surface_formats);
        VkPresentModeKHR
                   /// 选择交换链呈现模式。
                   chooseSwapchainPresentModeFromDetails(const std::vector<VkPresentModeKHR>& available_present_modes);
        /// 选择交换链范围。
        VkExtent2D chooseSwapchainExtentFromDetails(const VkSurfaceCapabilitiesKHR& capabilities);
    };
} // namespace Piccolo
