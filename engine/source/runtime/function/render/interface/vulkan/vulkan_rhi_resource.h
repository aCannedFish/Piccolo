#pragma once

#include "runtime/function/render/interface/rhi.h"

#include <vulkan/vulkan.h>
#include <optional>

namespace Piccolo
{
    /// 封装 VulkanBuffer 类型相关的数据和操作。
    class VulkanBuffer : public RHIBuffer
    {
    public:
        /// 设置资源。
        void setResource(VkBuffer res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkBuffer getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkBuffer m_resource;
    };
    /// 封装 VulkanBufferView 类型相关的数据和操作。
    class VulkanBufferView : public RHIBufferView
    {
    public:
        /// 设置资源。
        void setResource(VkBufferView res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkBufferView getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkBufferView m_resource;
    };
    /// 封装 VulkanCommandBuffer 类型相关的数据和操作。
    class VulkanCommandBuffer : public RHICommandBuffer
    {
    public:
        /// 设置资源。
        void setResource(VkCommandBuffer res)
        {
            m_resource = res;
        }
        /// 返回资源。
        const VkCommandBuffer getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkCommandBuffer m_resource;
    };
    /// 封装 VulkanCommandPool 类型相关的数据和操作。
    class VulkanCommandPool : public RHICommandPool
    {
    public:
        /// 设置资源。
        void setResource(VkCommandPool res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkCommandPool getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkCommandPool m_resource;
    };
    /// 封装 VulkanDescriptorPool 类型相关的数据和操作。
    class VulkanDescriptorPool : public RHIDescriptorPool
    {
    public:
        /// 设置资源。
        void setResource(VkDescriptorPool res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkDescriptorPool getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkDescriptorPool m_resource;
    };
    /// 封装 VulkanDescriptorSet 类型相关的数据和操作。
    class VulkanDescriptorSet : public RHIDescriptorSet
    {
    public:
        /// 设置资源。
        void setResource(VkDescriptorSet res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkDescriptorSet getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkDescriptorSet m_resource;
    };
    /// 封装 VulkanDescriptorSetLayout 类型相关的数据和操作。
    class VulkanDescriptorSetLayout : public RHIDescriptorSetLayout
    {
    public:
        /// 设置资源。
        void setResource(VkDescriptorSetLayout res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkDescriptorSetLayout getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkDescriptorSetLayout m_resource;
    };
    /// 封装 VulkanDevice 类型相关的数据和操作。
    class VulkanDevice : public RHIDevice
    {
    public:
        /// 设置资源。
        void setResource(VkDevice res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkDevice getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkDevice m_resource;
    };
    /// 封装 VulkanDeviceMemory 类型相关的数据和操作。
    class VulkanDeviceMemory : public RHIDeviceMemory
    {
    public:
        /// 设置资源。
        void setResource(VkDeviceMemory res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkDeviceMemory getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkDeviceMemory m_resource;
    };
    /// 封装 VulkanEvent 类型相关的数据和操作。
    class VulkanEvent : public RHIEvent
    {
    public:
        /// 设置资源。
        void setResource(VkEvent res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkEvent getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkEvent m_resource;
    };
    /// 封装 VulkanFence 类型相关的数据和操作。
    class VulkanFence : public RHIFence
    {
    public:
        /// 设置资源。
        void setResource(VkFence res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkFence getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkFence m_resource;
    };
    /// 封装 VulkanFramebuffer 类型相关的数据和操作。
    class VulkanFramebuffer : public RHIFramebuffer
    {
    public:
        /// 设置资源。
        void setResource(VkFramebuffer res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkFramebuffer getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkFramebuffer m_resource;
    };
    /// 封装 VulkanImage 类型相关的数据和操作。
    class VulkanImage : public RHIImage
    {
    public:
        /// 设置资源。
        void setResource(VkImage res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkImage &getResource()
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkImage m_resource;
    };
    /// 封装 VulkanImageView 类型相关的数据和操作。
    class VulkanImageView : public RHIImageView
    {
    public:
        /// 设置资源。
        void setResource(VkImageView res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkImageView getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkImageView m_resource;
    };
    /// 封装 VulkanInstance 类型相关的数据和操作。
    class VulkanInstance : public RHIInstance
    {
    public:
        /// 设置资源。
        void setResource(VkInstance res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkInstance getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkInstance m_resource;
    };
    /// 封装 VulkanQueue 类型相关的数据和操作。
    class VulkanQueue : public RHIQueue
    {
    public:
        /// 设置资源。
        void setResource(VkQueue res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkQueue getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkQueue m_resource;
    };
    /// 封装 VulkanPhysicalDevice 类型相关的数据和操作。
    class VulkanPhysicalDevice : public RHIPhysicalDevice
    {
    public:
        /// 设置资源。
        void setResource(VkPhysicalDevice res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkPhysicalDevice getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkPhysicalDevice m_resource;
    };
    /// 封装 VulkanPipeline 类型相关的数据和操作。
    class VulkanPipeline : public RHIPipeline
    {
    public:
        /// 设置资源。
        void setResource(VkPipeline res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkPipeline getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkPipeline m_resource;
    };
    /// 封装 VulkanPipelineCache 类型相关的数据和操作。
    class VulkanPipelineCache : public RHIPipelineCache
    {
    public:
        /// 设置资源。
        void setResource(VkPipelineCache res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkPipelineCache getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkPipelineCache m_resource;
    };
    /// 封装 VulkanPipelineLayout 类型相关的数据和操作。
    class VulkanPipelineLayout : public RHIPipelineLayout
    {
    public:
        /// 设置资源。
        void setResource(VkPipelineLayout res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkPipelineLayout getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkPipelineLayout m_resource;
    };
    /// 实现渲染渲染 Pass所需的资源绑定、管线配置与绘制命令。
    class VulkanRenderPass : public RHIRenderPass
    {
    public:
        /// 设置资源。
        void setResource(VkRenderPass res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkRenderPass getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkRenderPass m_resource;
    };
    /// 封装 VulkanSampler 类型相关的数据和操作。
    class VulkanSampler : public RHISampler
    {
    public:
        /// 设置资源。
        void setResource(VkSampler res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkSampler getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkSampler m_resource;
    };
    /// 封装 VulkanSemaphore 类型相关的数据和操作。
    class VulkanSemaphore : public RHISemaphore
    {
    public:
        /// 设置资源。
        void setResource(VkSemaphore res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkSemaphore &getResource()
        {
            return m_resource;
        }
    private:
        /// 保存当前流程维护的资源集合。
        VkSemaphore m_resource;
    };
    /// 封装 VulkanShader 类型相关的数据和操作。
    class VulkanShader : public RHIShader
    {
    public:
        /// 设置资源。
        void setResource(VkShaderModule res)
        {
            m_resource = res;
        }
        /// 返回资源。
        VkShaderModule getResource() const
        {
            return m_resource;
        }
    private:
        /// 保存当前对象使用的资源。
        VkShaderModule m_resource;
    };
}