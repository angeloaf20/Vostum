#ifndef RENDER_SERVICE_HPP
#define RENDER_SERVICE_HPP

#include "window_service.hpp"
#include "deletion_queue.hpp"
#include <vulkan/vulkan.hpp>
#include <VkBootstrap.h>
#include <SDL3/SDL_Vulkan.h>
#include <vma/vk_mem_alloc.h>
#include <shaderc/shaderc.hpp>

namespace ve {

	struct FrameData
	{
		vk::CommandPool commandPool;
		vk::CommandBuffer commandBuffer;
		vk::Semaphore swapchainSemaphore, renderSemaphore;
		vk::Fence renderFence;
		DeletionQueue deletionQueue;
	};

	struct AllocatedImage
	{
		vk::Image image;
		vk::ImageView imageView;
		VmaAllocation allocation;
		vk::Extent3D imageExtent;
		vk::Format imageFormat;	
	};

	class RenderService
	{
	public:
		RenderService();
		~RenderService();

		void Render();

	private:
		void InitVulkan();
		void InitSwapchain();
		void InitCommands();
		void InitSyncStructures();
		void CreateSwapchain(uint32_t width, uint32_t height);
		void DestroySwapchain();
		void TransitionImage(vk::CommandBuffer commandBuffer, vk::Image image, vk::ImageLayout currentLayout, vk::ImageLayout newLayout);
		vk::CommandBufferBeginInfo CreateCommandBufferBeginInfo(vk::CommandBufferUsageFlags flags);
		vk::ImageSubresourceRange ImageSubsurfaceRange(vk::ImageAspectFlags aspectMask);
		vk::SemaphoreSubmitInfo SemaphoreSubmitInfo(vk::PipelineStageFlags2 stageMask, vk::Semaphore semaphore);
		vk::CommandBufferSubmitInfo CommandBufferSubmitInfo(vk::CommandBuffer commandBuffer);
		vk::SubmitInfo2 SubmitInfo(vk::CommandBufferSubmitInfo* command, vk::SemaphoreSubmitInfo* signalSemaphoreInfo, vk::SemaphoreSubmitInfo* waitSemaphoreInfo);

		vk::ImageCreateInfo CreateImageCreateInfo(vk::Format format, vk::ImageUsageFlags flags, vk::Extent3D extents);
		vk::ImageViewCreateInfo CreateImageViewCreateInfo(vk::Format, vk::Image image, vk::ImageAspectFlags flags);



		FrameData& GetCurrentFrame() { return m_frames[m_frameNumber % s_maxFramesInFlight]; }

	private:
		std::shared_ptr<RenderWindow> m_window;
		vk::Instance m_instance;
		vk::Device m_device;
		vk::DebugUtilsMessengerEXT m_debugMessenger;
		vk::PhysicalDevice m_physicalDevice;
		vk::SurfaceKHR m_surface;
		vk::Format m_swapchainImageFormat;
		vk::SwapchainKHR m_swapchain;
		vk::Extent2D m_swapchainExtent;
		std::vector<vk::Image> m_swapchainImages;
		std::vector<vk::ImageView> m_swapchainImageViews;
		uint32_t m_graphicsQueueFamilyIndex;
		vk::Queue m_graphicsQueue;
		static constexpr inline int s_maxFramesInFlight = 2;
		static constexpr inline bool s_useValidationLayers = true;

		VmaAllocator m_allocator;

		//EventListener<WindowResizeEvent> m_resizeListener;

		FrameData m_frames[s_maxFramesInFlight];
		size_t m_frameNumber = 0;

		AllocatedImage m_drawImage;

		DeletionQueue m_deletionQueue;
	};

}
#endif
