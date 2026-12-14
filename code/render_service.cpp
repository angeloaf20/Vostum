#include "render_service.hpp"
#include "game.hpp"
#include <print>

#define VMA_IMPLEMENTATION
#include <vma/vk_mem_alloc.h>

namespace vk {
    static void Check(vk::Result res)
    {
        if (vk::Result::eSuccess != res)
        {
            throw new std::runtime_error(std::format("Vulkan function failed: {}", vk::to_string(res)));
        }
    }
}

namespace ve {
    RenderService::RenderService() :
        m_window{ std::make_shared<RenderWindow>(Game::Get().GetWindow()) }
    {
        InitVulkan();
        InitSwapchain();
        InitCommands();
        InitSyncStructures();
    }

    RenderService::~RenderService()
    {
        m_device.waitIdle();

        for (auto i = 0; i < s_maxFramesInFlight; i++)
        {
            m_device.destroySemaphore(m_frames[i].renderSemaphore);
            m_device.destroySemaphore(m_frames[i].swapchainSemaphore);
            m_device.destroyFence(m_frames[i].renderFence);
        }

        m_deletionQueue.Flush();

        for (auto i = 0; i < s_maxFramesInFlight; i++)
        {
            m_device.destroyCommandPool(m_frames[i].commandPool);
        }

        DestroySwapchain();

        m_instance.destroySurfaceKHR(m_surface);
        m_device.destroy();

        vkb::destroy_debug_utils_messenger(m_instance, m_debugMessenger);
        
        m_instance.destroy();
    }

    void RenderService::Render()
    {
        // Wait for fence and reset
        vk::Check(m_device.waitForFences(1, &GetCurrentFrame().renderFence, true, 1000000000));
        vk::Check(m_device.resetFences(1, &GetCurrentFrame().renderFence));

        GetCurrentFrame().deletionQueue.Flush();

        // Get next swapchain image
        uint32_t swapchainImageIndex;
        vk::Check(m_device.acquireNextImageKHR(m_swapchain, 1000000000, GetCurrentFrame().swapchainSemaphore, nullptr, &swapchainImageIndex));

        // Get frame's command buffer and begin
        vk::CommandBuffer cmd = GetCurrentFrame().commandBuffer;
        cmd.reset();

        vk::CommandBufferBeginInfo cmdbufBeginInfo = CreateCommandBufferBeginInfo(vk::CommandBufferUsageFlagBits::eOneTimeSubmit);

        vk::Check(cmd.begin(&cmdbufBeginInfo));

        TransitionImage(cmd, m_swapchainImages[swapchainImageIndex], vk::ImageLayout::eUndefined, vk::ImageLayout::eGeneral);

        vk::ImageSubresourceRange clearRange = ImageSubsurfaceRange(vk::ImageAspectFlagBits::eColor);
        vk::ClearColorValue clearColor = { 0.1f, 0.2f, 0.3f, 1.0f };
        cmd.clearColorImage(m_swapchainImages[swapchainImageIndex], vk::ImageLayout::eGeneral, &clearColor, 1, &clearRange);
         
        TransitionImage(cmd, m_swapchainImages[swapchainImageIndex], vk::ImageLayout::eGeneral, vk::ImageLayout::ePresentSrcKHR);

        cmd.end();

        vk::CommandBufferSubmitInfo cmdInfo = CommandBufferSubmitInfo(cmd);
        vk::SemaphoreSubmitInfo waitInfo = SemaphoreSubmitInfo(vk::PipelineStageFlagBits2::eColorAttachmentOutputKHR, GetCurrentFrame().swapchainSemaphore);
        vk::SemaphoreSubmitInfo submitInfo = SemaphoreSubmitInfo(vk::PipelineStageFlagBits2::eAllGraphics, GetCurrentFrame().renderSemaphore);

        vk::SubmitInfo2 submit = SubmitInfo(&cmdInfo, &submitInfo, &waitInfo);

        vk::Check(m_graphicsQueue.submit2(1, &submit, GetCurrentFrame().renderFence));

        vk::PresentInfoKHR presentInfo{};
        presentInfo.sType = vk::StructureType::ePresentInfoKHR;
        presentInfo.pNext = nullptr;
        presentInfo.pSwapchains = &m_swapchain;
        presentInfo.swapchainCount = 1;

        presentInfo.pWaitSemaphores = &GetCurrentFrame().renderSemaphore;
        presentInfo.waitSemaphoreCount = 1;

        presentInfo.pImageIndices = &swapchainImageIndex;

        vk::Check(m_graphicsQueue.presentKHR(&presentInfo));

        m_frameNumber++;

        std::println("Swapchain index: {}, frame index: {}", swapchainImageIndex, m_frameNumber % s_maxFramesInFlight);

        {
            std::string title{ std::format("Vostum | {}", m_frameNumber) };
            SDL_SetWindowTitle(m_window->Handle(), title.c_str());
        }
    }

    void RenderService::InitVulkan()
    {
        vkb::InstanceBuilder builder;

        auto instRet = builder.set_app_name("Vostum")
            .request_validation_layers(s_useValidationLayers)
            .use_default_debug_messenger()
            .require_api_version(1, 4, 0)
            .build();

        vkb::Instance vkbInst = instRet.value();

        m_instance = vk::Instance{ std::move(vkbInst.instance) };
        m_debugMessenger = vk::DebugUtilsMessengerEXT{ std::move(vkbInst.debug_messenger) };

        SDL_Vulkan_CreateSurface(m_window->Handle(), m_instance, nullptr, (VkSurfaceKHR*)&m_surface);

        vk::PhysicalDeviceVulkan14Features features14{};
        features14.sType = vk::StructureType::ePhysicalDeviceVulkan14Features;

        vk::PhysicalDeviceVulkan13Features features13{};
        features13.sType = vk::StructureType::ePhysicalDeviceVulkan13Features;
        features13.synchronization2 = true;
        features13.dynamicRendering = true;

        vk::PhysicalDeviceVulkan12Features features12{};
        features12.bufferDeviceAddress = true;
        features12.descriptorIndexing = true;

        vkb::PhysicalDeviceSelector selector{ vkbInst };
        vkb::PhysicalDevice physDevice = selector
            .set_minimum_version(1, 4)
            .set_required_features_14((VkPhysicalDeviceVulkan14Features)features14)
            .set_required_features_13((VkPhysicalDeviceVulkan13Features)features13)
            .set_required_features_12((VkPhysicalDeviceVulkan12Features)features12)
            .set_surface((VkSurfaceKHR)m_surface)
            .select()
            .value();

        vkb::DeviceBuilder deviceBuilder{ physDevice };
        vkb::Device device = deviceBuilder.build().value();

        m_device = device.device;
        m_physicalDevice = physDevice.physical_device;

        m_graphicsQueue = device.get_queue(vkb::QueueType::graphics).value();
        m_graphicsQueueFamilyIndex = device.get_queue_index(vkb::QueueType::graphics).value();

        VmaAllocatorCreateInfo allocInfo{};
        allocInfo.physicalDevice = m_physicalDevice;
        allocInfo.device = m_device;
        allocInfo.instance = m_instance;
        allocInfo.flags = VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT;
        vmaCreateAllocator(&allocInfo, &m_allocator);

        m_deletionQueue.Push([&]() {
            vmaDestroyAllocator(m_allocator);                       
        });
    }

    void RenderService::InitSwapchain()
    {
        CreateSwapchain(m_window->GetWidth(), m_window->GetHeight());

        vk::Extent3D drawImageExtent{};
        drawImageExtent.width = m_window->GetWidth();
        drawImageExtent.height = m_window->GetHeight();
        drawImageExtent.depth = 1;

        m_drawImage.imageFormat = vk::Format::eR16G16B16A16Sfloat;
        m_drawImage.imageExtent = drawImageExtent;

        vk::ImageUsageFlags drawImageUsages{};
        drawImageUsages |= vk::ImageUsageFlagBits::eTransferSrc;
        drawImageUsages |= vk::ImageUsageFlagBits::eTransferDst;
        drawImageUsages |= vk::ImageUsageFlagBits::eStorage;
        drawImageUsages |= vk::ImageUsageFlagBits::eColorAttachment;
    }

    void RenderService::InitCommands()
    {
        vk::CommandPoolCreateInfo commandPoolCI{};
        commandPoolCI.sType = vk::StructureType::eCommandPoolCreateInfo;
        commandPoolCI.flags = vk::CommandPoolCreateFlagBits::eResetCommandBuffer;
        commandPoolCI.queueFamilyIndex = m_graphicsQueueFamilyIndex;

        for (auto i = 0; i < s_maxFramesInFlight; i++)
        {
            vk::Check(m_device.createCommandPool(&commandPoolCI, nullptr, &m_frames[i].commandPool));
        
            vk::CommandBufferAllocateInfo cmdbufAllocInfo{};
            cmdbufAllocInfo.sType = vk::StructureType::eCommandBufferAllocateInfo;
            cmdbufAllocInfo.commandPool = m_frames[i].commandPool;
            cmdbufAllocInfo.commandBufferCount = 1;
            cmdbufAllocInfo.level = vk::CommandBufferLevel::ePrimary;

            vk::Check(m_device.allocateCommandBuffers(&cmdbufAllocInfo, &m_frames[i].commandBuffer));
        }
    }

    void RenderService::InitSyncStructures()
    {
        vk::SemaphoreCreateInfo semaphoreCI{};
        semaphoreCI.sType = vk::StructureType::eSemaphoreCreateInfo;

        vk::FenceCreateInfo fenceCI{};
        fenceCI.flags = vk::FenceCreateFlagBits::eSignaled;

        for (auto i = 0; i < s_maxFramesInFlight; i++)
        {
            vk::Check(m_device.createSemaphore(&semaphoreCI, nullptr, &m_frames[i].renderSemaphore));
            vk::Check(m_device.createSemaphore(&semaphoreCI, nullptr, &m_frames[i].swapchainSemaphore));
            vk::Check(m_device.createFence(&fenceCI, nullptr, &m_frames[i].renderFence));
        }
    }

    void RenderService::CreateSwapchain(uint32_t width, uint32_t height)
    {
        vkb::SwapchainBuilder swapchainBuilder{ (VkPhysicalDevice)m_physicalDevice, (VkDevice)m_device, (VkSurfaceKHR)m_surface };
    
        m_swapchainImageFormat = vk::Format::eB8G8R8A8Unorm;

        vkb::Swapchain swapchain = swapchainBuilder
            .set_desired_format(VkSurfaceFormatKHR{ .format = (VkFormat)m_swapchainImageFormat, .colorSpace = VK_COLORSPACE_SRGB_NONLINEAR_KHR })
            .set_desired_present_mode((VkPresentModeKHR)vk::PresentModeKHR::eFifo)
            .set_desired_extent(width, height)
            .add_image_usage_flags(VK_IMAGE_USAGE_TRANSFER_DST_BIT)
            .build()
            .value();

        m_swapchain = vk::SwapchainKHR(swapchain.swapchain);
        m_swapchainExtent = swapchain.extent;
        
        for (const auto& image : swapchain.get_images().value())
        {
            m_swapchainImages.emplace_back(image);
        }
        
        for (const auto& imageView : swapchain.get_image_views().value())
        {
            m_swapchainImageViews.emplace_back(imageView);
        }  
    }

    void RenderService::DestroySwapchain()
    {
        m_device.destroySwapchainKHR(m_swapchain);

        for (size_t i = 0; i < m_swapchainImageViews.size(); i++) 
        {
            m_device.destroyImageView(m_swapchainImageViews[i]);
        }
    }

    void RenderService::TransitionImage(vk::CommandBuffer commandBuffer, vk::Image image, vk::ImageLayout currentLayout, vk::ImageLayout newLayout)
    {
        vk::ImageMemoryBarrier2 imageBarrier{};
        imageBarrier.sType = vk::StructureType::eImageMemoryBarrier2;
        imageBarrier.srcStageMask = vk::PipelineStageFlagBits2::eAllCommands;
        imageBarrier.srcAccessMask = vk::AccessFlagBits2::eMemoryWrite;
        imageBarrier.dstStageMask = vk::PipelineStageFlagBits2::eAllCommands;
        imageBarrier.dstAccessMask = vk::AccessFlagBits2::eMemoryWrite | vk::AccessFlagBits2::eMemoryRead;
        imageBarrier.oldLayout = currentLayout;
        imageBarrier.newLayout = newLayout;

        vk::ImageAspectFlags aspectMask = (newLayout == vk::ImageLayout::eDepthAttachmentOptimal) ? vk::ImageAspectFlagBits::eDepth : vk::ImageAspectFlagBits::eColor;
        
        imageBarrier.subresourceRange = ImageSubsurfaceRange(aspectMask);
        imageBarrier.image = image;

        vk::DependencyInfo depInfo{};
        depInfo.sType = vk::StructureType::eDependencyInfo;
        depInfo.imageMemoryBarrierCount = 1;
        depInfo.pImageMemoryBarriers = &imageBarrier;

        commandBuffer.pipelineBarrier2(&depInfo);
    }

    vk::CommandBufferBeginInfo RenderService::CreateCommandBufferBeginInfo(vk::CommandBufferUsageFlags flags)
    {
        vk::CommandBufferBeginInfo info{};
        info.sType = vk::StructureType::eCommandBufferBeginInfo;
        info.pInheritanceInfo = nullptr;
        info.flags = flags;

        return info;
    }

    vk::ImageSubresourceRange RenderService::ImageSubsurfaceRange(vk::ImageAspectFlags aspectMask)
    {
        vk::ImageSubresourceRange subImage{};
        subImage.aspectMask = aspectMask;
        subImage.baseMipLevel = 0;
        subImage.levelCount = vk::RemainingMipLevels;
        subImage.baseArrayLayer = 0;
        subImage.layerCount = vk::RemainingArrayLayers;

        return subImage;
    }

    vk::SemaphoreSubmitInfo RenderService::SemaphoreSubmitInfo(vk::PipelineStageFlags2 stageMask, vk::Semaphore semaphore)
    {
        vk::SemaphoreSubmitInfo submitInfo{};
        submitInfo.sType = vk::StructureType::eSemaphoreSubmitInfo;
        submitInfo.pNext = nullptr;
        submitInfo.semaphore = semaphore;
        submitInfo.stageMask = stageMask;
        submitInfo.deviceIndex = 0;
        submitInfo.value = 1;

        return submitInfo;
    }

    vk::CommandBufferSubmitInfo RenderService::CommandBufferSubmitInfo(vk::CommandBuffer commandBuffer)
    {
        vk::CommandBufferSubmitInfo submitInfo{};
        submitInfo.sType = vk::StructureType::eCommandBufferSubmitInfo;
        submitInfo.commandBuffer = commandBuffer;
        submitInfo.deviceMask = 0;

        return submitInfo;
    }

    vk::SubmitInfo2 RenderService::SubmitInfo(vk::CommandBufferSubmitInfo* command, vk::SemaphoreSubmitInfo* signalSemaphoreInfo, vk::SemaphoreSubmitInfo* waitSemaphoreInfo)
    {
        vk::SubmitInfo2 submitInfo{};
        submitInfo.sType = vk::StructureType::eSubmitInfo2;
        submitInfo.waitSemaphoreInfoCount = waitSemaphoreInfo == nullptr ? 0 : 1;
        submitInfo.pWaitSemaphoreInfos = waitSemaphoreInfo;
        submitInfo.signalSemaphoreInfoCount = signalSemaphoreInfo == nullptr ? 0 : 1;
        submitInfo.pSignalSemaphoreInfos = signalSemaphoreInfo;
        submitInfo.commandBufferInfoCount = 1;
        submitInfo.pCommandBufferInfos = command;

        return submitInfo;
    }

    vk::ImageCreateInfo RenderService::CreateImageCreateInfo(vk::Format format, vk::ImageUsageFlags flags, vk::Extent3D extents)
    {
        vk::ImageCreateInfo createInfo{};

        createInfo.sType = vk::StructureType::eImageCreateInfo;
        createInfo.imageType = vk::ImageType::e2D;
        createInfo.format = format;
        createInfo.extent = extents;
        createInfo.mipLevels = 1;
        createInfo.arrayLayers = 1;
        createInfo.samples = vk::SampleCountFlagBits::e1;
        createInfo.tiling = vk::ImageTiling::eOptimal;
        createInfo.usage = flags;

        return createInfo;
    }

    vk::ImageViewCreateInfo RenderService::CreateImageViewCreateInfo(vk::Format format, vk::Image image, vk::ImageAspectFlags flags)
    {
        vk::ImageViewCreateInfo createInfo;

        createInfo.sType = vk::StructureType::eImageViewCreateInfo;
        createInfo.viewType = vk::ImageViewType::e2D;
        createInfo.image = image;
        createInfo.format = format;
        createInfo.subresourceRange.baseMipLevel = 0;
        createInfo.subresourceRange.baseArrayLayer = 1;
        createInfo.subresourceRange.levelCount = 1;
        createInfo.subresourceRange.layerCount = 1;
        createInfo.subresourceRange.aspectMask = flags;

        return createInfo;
    }
}
