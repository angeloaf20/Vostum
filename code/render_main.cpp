#include "render.h"
#include "system.h"
#include "config.h"

#include <SDL3/SDL_vulkan.h>
#include <vulkan/vulkan.h>
#define VMA_IMPLEMENTATION
#include <vma/vk_mem_alloc.h>
#include <glm/glm.hpp>
#include <tiny_obj_loader.h>

#include <stdio.h>
#include <vector>
#include <array>

constexpr uint32_t maxFramesInFlight = 2;
 
struct vulkan_globals_t 
{
    VkDevice device;
    VkPhysicalDevice physicalDevice;
    char physicalDeviceName[256];
    uint32_t graphicsQueueFamilyIndex;
    VkQueue queue;
    VmaAllocator allocator;
    VkSurfaceKHR surface;
    VkSwapchainKHR swapchain;
    std::vector<VkImage> swapchainImages;
    std::vector<VkImageView> swapchainImageViews;
    VkImage depthImage;
    VmaAllocation depthImageAllocation;
    VkImageView depthImageView;
    std::array<VkCommandBuffer, maxFramesInFlight> commandBuffers;
    VkCommandPool commandBufferPool;
    VkPipeline pipeline;
    VkPipelineLayout pipelineLayout;
    VkBuffer vertexBuffer;
    VmaAllocation vertexBufferAllocation;
    std::array<VkFence, maxFramesInFlight> fences;
    std::array<VkSemaphore, maxFramesInFlight> imageAquireSemaphores;
    std::vector<VkSemaphore> renderCompleteSemaphores;
};

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 uv;
};

constexpr uint32_t MaxFramesInFlight = 2;

vulkan_globals_t VulkanGlobals;

SDL_Window *window;

static VkInstance vkInstance;

inline constexpr bool bUseValidationLayers = true;

static void Vk_CreateInstance() 
{
    VkApplicationInfo appInfo{
        .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pApplicationName = "How to Vulkan",
        .apiVersion = VK_API_VERSION_1_3
    };

    uint32_t instanceExtensionCount = 0;
    const char *const *instanceExtensions = SDL_Vulkan_GetInstanceExtensions(&instanceExtensionCount);

    VkInstanceCreateInfo instanceCI{
        .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pApplicationInfo = &appInfo,
        .enabledExtensionCount = instanceExtensionCount,
        .ppEnabledExtensionNames = instanceExtensions
    };

    VkResult res = vkCreateInstance(&instanceCI, nullptr, &vkInstance);
    
    char msg[256];
    snprintf(msg, 256, "vkCreateInstance Failed: %u\n", res);
    Sys_Check(res == VK_SUCCESS, msg);
}

static void Vk_CreateDebugMessenger()
{

}

static bool Vk_IsDeviceSuitable(VkPhysicalDevice dv)
{
    VkPhysicalDeviceProperties2 props2{ .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2 };
    VkPhysicalDeviceFeatures2 feats2{ .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2 };

    vkGetPhysicalDeviceProperties2(dv, &props2);
    vkGetPhysicalDeviceFeatures2(dv, &feats2);

    strcpy(VulkanGlobals.physicalDeviceName, props2.properties.deviceName);

    return props2.properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU && feats2.features.geometryShader == 1;
}

static void Vk_SelectPhysicalDevice()
{
    uint32_t deviceCount =0;

    VkResult res = vkEnumeratePhysicalDevices(vkInstance, &deviceCount, nullptr);

    char msg[256];
    snprintf(msg, 256, "vkEnumeratePhysicalDevices failed: %u\n", res);
    Sys_Check(res == VK_SUCCESS, msg);

    printf("Device count: %d\n", deviceCount);

    std::vector<VkPhysicalDevice> devices{ deviceCount };
    vkEnumeratePhysicalDevices(vkInstance, &deviceCount, devices.data());
    for (const auto &device : devices)
    {
        if (Vk_IsDeviceSuitable(device))
        {
            VulkanGlobals.physicalDevice = device;
            break;
        }
    }

    Sys_Check(VulkanGlobals.physicalDevice != VK_NULL_HANDLE, "Failed to get Physical GPU Device");

    printf("Chosen device: %s\n", VulkanGlobals.physicalDeviceName);
}

static void Vk_SetupQueues()
{
    uint32_t queueFamCnt = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(VulkanGlobals.physicalDevice, &queueFamCnt, nullptr);
    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamCnt);
    vkGetPhysicalDeviceQueueFamilyProperties(VulkanGlobals.physicalDevice, &queueFamCnt, queueFamilies.data());
    uint32_t queueFam = 0;
    for (size_t i = 0; i < queueFamilies.size(); i++) 
    {
        if (queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) 
        {
            queueFam = i;
            break;
        }
    }

    VulkanGlobals.graphicsQueueFamilyIndex = queueFam;

    bool res = SDL_Vulkan_GetPresentationSupport(vkInstance, VulkanGlobals.physicalDevice, VulkanGlobals.graphicsQueueFamilyIndex);
    Sys_Check(res, "SDL_Vulkan_GetPresentationSupport Failed!");
}

static void Vk_CreateDevice()
{
    const float priorities = 1.0f;
    VkDeviceQueueCreateInfo queueCI{
        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
        .queueFamilyIndex = VulkanGlobals.graphicsQueueFamilyIndex,
        .queueCount = 1,
        .pQueuePriorities = &priorities
    };

    const std::vector<const char*> deviceExtensions{ VK_KHR_SWAPCHAIN_EXTENSION_NAME };

    VkPhysicalDeviceVulkan12Features enabledVk12Features{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,
        .descriptorIndexing = true,
        .shaderSampledImageArrayNonUniformIndexing = true,
        .descriptorBindingVariableDescriptorCount = true,
        .runtimeDescriptorArray = true,
        .bufferDeviceAddress = true
    };

    VkPhysicalDeviceVulkan13Features enabledVk13Features{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
        .pNext = &enabledVk12Features,
        .synchronization2 = true,
        .dynamicRendering = true,
    };

    VkPhysicalDeviceFeatures enabledVk10Features{
        .samplerAnisotropy = VK_TRUE
    };

    VkDeviceCreateInfo deviceCI{
        .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .pNext = &enabledVk13Features,
        .queueCreateInfoCount = 1,
        .pQueueCreateInfos = &queueCI,
        .enabledExtensionCount = static_cast<uint32_t>(deviceExtensions.size()),
        .ppEnabledExtensionNames = deviceExtensions.data(),
        .pEnabledFeatures = &enabledVk10Features
    };

    VkResult res = vkCreateDevice(VulkanGlobals.physicalDevice, &deviceCI, nullptr, &VulkanGlobals.device);

    char msg[256];
    snprintf(msg, 256, "vkCreateDevice Failed: %u", res);
    Sys_Check(VK_SUCCESS == res, msg);

    vkGetDeviceQueue(VulkanGlobals.device, VulkanGlobals.graphicsQueueFamilyIndex, 0, &VulkanGlobals.queue);
}

static void Vk_SetupAllocator()
{
    VmaVulkanFunctions vkFuncs{
        .vkGetInstanceProcAddr = vkGetInstanceProcAddr,
        .vkGetDeviceProcAddr = vkGetDeviceProcAddr,
        .vkCreateImage = vkCreateImage
    };

    VmaAllocatorCreateInfo allocatorCI{
        .flags = VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT,
        .physicalDevice = VulkanGlobals.physicalDevice,
        .device = VulkanGlobals.device,
        .pVulkanFunctions = &vkFuncs,
        .instance = vkInstance
    };

    VkResult res = vmaCreateAllocator(&allocatorCI, &VulkanGlobals.allocator);

    char msg[256];
    snprintf(msg, 256, "vmaCreateAllocator Failed: %u", res);
    Sys_Check(VK_SUCCESS == res, msg);

    printf("Vk Allocator set up\n");
}

static void Vk_SetupSurface()
{
    bool res = SDL_Vulkan_CreateSurface(window, vkInstance, nullptr, &VulkanGlobals.surface);
    char msg[256];
    snprintf(msg, 256, "SDL_Vulkan_CreateSurface Failed: %s", SDL_GetError());
    Sys_Check(res, msg);

    printf("Vk Surface set up\n");
}

static void Vk_SetupSwapchain()
{
    VkSurfaceCapabilitiesKHR surfaceCaps{};
    VkResult res = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(VulkanGlobals.physicalDevice, VulkanGlobals.surface, &surfaceCaps);
    char msg[256];
    snprintf(msg, 256, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR Failed: %u", res);
    Sys_Check(VK_SUCCESS == res, msg);

    VkExtent2D swapchainExtent =  surfaceCaps.currentExtent ;

    if (surfaceCaps.currentExtent.width == 0xFFFFFFFF) {
        swapchainExtent = { .width = static_cast<uint32_t>(GlobalConfig.width), .height = static_cast<uint32_t>(GlobalConfig.height) };
    }

    const VkFormat imageFormat = VK_FORMAT_B8G8R8A8_SRGB;
    VkSwapchainCreateInfoKHR swapchainCI{
        .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
        .surface = VulkanGlobals.surface,
        .minImageCount = surfaceCaps.minImageCount,
        .imageFormat = imageFormat,
        .imageColorSpace = VK_COLORSPACE_SRGB_NONLINEAR_KHR,
        .imageExtent = {
            .width = swapchainExtent.width,
            .height = swapchainExtent.height
        },
        .imageArrayLayers = 1,
        .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
        .preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR,
        .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
        .presentMode = VK_PRESENT_MODE_FIFO_KHR
    };

    res = vkCreateSwapchainKHR(VulkanGlobals.device, &swapchainCI, nullptr, &VulkanGlobals.swapchain);
    snprintf(msg, 256, "vkCreateSwapchainKHR Failed: %u", res);
    Sys_Check(VK_SUCCESS == res, msg);

    uint32_t imageCount = 0;
    vkGetSwapchainImagesKHR(VulkanGlobals.device, VulkanGlobals.swapchain, &imageCount, nullptr);
    VulkanGlobals.swapchainImages.resize(imageCount);
    vkGetSwapchainImagesKHR(VulkanGlobals.device, VulkanGlobals.swapchain, &imageCount, VulkanGlobals.swapchainImages.data());
    VulkanGlobals.swapchainImageViews.resize(imageCount);

    printf("Vk Swapchain set up\n");
}

static void Vk_SetupDepthAttachment()
{
    std::vector<VkFormat> depthFormatList{ VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D24_UNORM_S8_UINT };
    VkFormat depthFormat = VK_FORMAT_UNDEFINED;
    for (VkFormat &format : depthFormatList)
    {
        VkFormatProperties2 props{ .sType = VK_STRUCTURE_TYPE_FORMAT_PROPERTIES_2 };
        vkGetPhysicalDeviceFormatProperties2(VulkanGlobals.physicalDevice, format, &props);
        if (props.formatProperties.optimalTilingFeatures & VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT)
        {
            depthFormat = format;
            break;
        }
    }

    VkImageCreateInfo depthImageCI{
        .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .imageType = VK_IMAGE_TYPE_2D,
        .format = depthFormat,
        .extent = {
            .width = static_cast<uint32_t>(GlobalConfig.width), 
            .height = static_cast<uint32_t>(GlobalConfig.height),
            .depth = 1 
        },
        .mipLevels = 1,
        .arrayLayers = 1,
        .samples = VK_SAMPLE_COUNT_1_BIT,
        .tiling = VK_IMAGE_TILING_OPTIMAL,
        .usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
    };

    VmaAllocationCreateInfo allocCI{
        .flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT,
        .usage = VMA_MEMORY_USAGE_AUTO 
    };

    VkResult res = vmaCreateImage(VulkanGlobals.allocator, &depthImageCI, &allocCI, &VulkanGlobals.depthImage, &VulkanGlobals.depthImageAllocation, nullptr);
    char msg[256];
    snprintf(msg, 256, "vmaCreateImage Failed: %u", res);
    Sys_Check(VK_SUCCESS == res, msg);

    VkImageViewCreateInfo depthViewCI{ 
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .image = VulkanGlobals.depthImage,
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = depthFormat,
        .subresourceRange{ .aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT, .levelCount = 1, .layerCount = 1 }
    };

    res = vkCreateImageView(VulkanGlobals.device, &depthViewCI, nullptr, &VulkanGlobals.depthImageView);
    snprintf(msg, 256, "vkCreateImageView Failed: %u", res);
    Sys_Check(VK_SUCCESS == res, msg);

    printf("Created Vk depth image\n");
}

static void Vk_SetupSemaphores()
{
    char msg[256];
    VkResult res;

    VkSemaphoreCreateInfo semaphoreCI{
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO
    };

    VkFenceCreateInfo fenceCI{
        .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
        .flags = VK_FENCE_CREATE_SIGNALED_BIT
    };

    for (auto i = 0 ; i < maxFramesInFlight; i++)
    {
        res = vkCreateFence(VulkanGlobals.device, &fenceCI, nullptr, &VulkanGlobals.fences[i]);
        snprintf(msg, 256, "vkCreateFence Failed: %u", res);
        Sys_Check(VK_SUCCESS == res, msg);

        res = vkCreateSemaphore(VulkanGlobals.device, &semaphoreCI, nullptr, &VulkanGlobals.imageAquireSemaphores[i]);
        snprintf(msg, 256, "vkCreateFence Failed: %u", res);
        Sys_Check(VK_SUCCESS == res, msg);
    }

    VulkanGlobals.renderCompleteSemaphores.resize(VulkanGlobals.swapchainImages.size());
    for (auto &semaphore : VulkanGlobals.renderCompleteSemaphores)
    {
        res = vkCreateSemaphore(VulkanGlobals.device, &semaphoreCI, nullptr, &semaphore); 
        snprintf(msg, 256, "vkCreateFence Failed: %u", res);
        Sys_Check(VK_SUCCESS == res, msg);
    }

    printf("Vk setup Semaphores and fences\n");
}

static void Vk_SetupCommandBuffers()
{
    VkResult res;
    char msg[256];

    VkCommandPoolCreateInfo commandPoolCI{
        .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
        .queueFamilyIndex = VulkanGlobals.graphicsQueueFamilyIndex
    };

    res = vkCreateCommandPool(VulkanGlobals.device, &commandPoolCI, nullptr, &VulkanGlobals.commandBufferPool);
    snprintf(msg, 256, "vkCreateCommandPool Failed: %u", res);
    Sys_Check(VK_SUCCESS == res, msg);
    printf("Vk created CommandPool\n");

    VkCommandBufferAllocateInfo commandBufferAllocInfo{
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = VulkanGlobals.commandBufferPool,
        .commandBufferCount = maxFramesInFlight
    };

    res = vkAllocateCommandBuffers(VulkanGlobals.device, &commandBufferAllocInfo, VulkanGlobals.commandBuffers.data());
    snprintf(msg, 256, "vkAllocateCommandBuffers Failed: %u", res);
    Sys_Check(VK_SUCCESS == res, msg);

    printf("Vk setup Command Buffers\n");
}

static void LoadMesh(const char *path)
{
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    {
        std::string warn, err;

        bool res = (tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, path));

        char msg[256];
        snprintf(msg, 256, "tinyobj::LoadObj Failed: %s, %s", warn.c_str(), err.c_str());
        Sys_Check(res, msg);
    }

    const VkDeviceSize indexCount{shapes[0].mesh.indices.size()};   
    std::vector<Vertex> vertices{};
    std::vector<uint16_t> indices{};
    // Load vertex and index data
    for (auto& index : shapes[0].mesh.indices) {
        Vertex v{
            .position = { attrib.vertices[index.vertex_index * 3], -attrib.vertices[index.vertex_index * 3 + 1], attrib.vertices[index.vertex_index * 3 + 2] },
            .normal = { attrib.normals[index.normal_index * 3], -attrib.normals[index.normal_index * 3 + 1], attrib.normals[index.normal_index * 3 + 2] },
            .uv = { attrib.texcoords[index.texcoord_index * 2], 1.0 - attrib.texcoords[index.texcoord_index * 2 + 1] }
        };
        vertices.push_back(v);
        indices.push_back(indices.size());
    }

    VkDeviceSize vertexBufferSize = sizeof(Vertex) * vertices.size();
    VkDeviceSize indexBufferSize = sizeof(uint16_t) * indices.size();

    printf("Vertex count: %zu, index count: %zu\n", vertices.size(), indices.size());

    VkBufferCreateInfo bufferCI{
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .size = vertexBufferSize + indexBufferSize,
        .usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT
    };

    VmaAllocationCreateInfo bufferAllocCI{
        .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_ALLOW_TRANSFER_INSTEAD_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT,
        .usage = VMA_MEMORY_USAGE_AUTO
    };
    
    VmaAllocationInfo bufferAllocInfo{};
    VkResult res = vmaCreateBuffer(VulkanGlobals.allocator, &bufferCI, &bufferAllocCI, &VulkanGlobals.vertexBuffer, &VulkanGlobals.vertexBufferAllocation, &bufferAllocInfo);

    char msg[256];
    snprintf(msg, 256, "vmaCreateBuffer Failed: %u\n", res);
    Sys_Check(VK_SUCCESS == res, msg);

    memcpy(bufferAllocInfo.pMappedData, vertices.data(), vertexBufferSize);
    memcpy(((char*)bufferAllocInfo.pMappedData) + vertexBufferSize, indices.data(), indexBufferSize);
}

void R_Init()
{
    {
        window = SDL_CreateWindow("Vostum", GlobalConfig.width, GlobalConfig.height, SDL_WINDOW_VULKAN);
        char msg[256];
        snprintf(msg, 256, "SDL_CreateWindow Failed: %s", SDL_GetError());
        Sys_Check(window != nullptr, msg);
    }

	Vk_CreateInstance();
    Vk_SelectPhysicalDevice();
    Vk_SetupQueues();
    Vk_CreateDevice();
    Vk_SetupAllocator();
    Vk_SetupSurface();
    Vk_SetupSwapchain();
    Vk_SetupDepthAttachment();
    Vk_SetupSemaphores();
    Vk_SetupCommandBuffers();
    // LoadMesh("assets/suzanne.obj");
}

void R_End()
{
    //for (auto i = VulkanGlobals.swapchainImageViews.size() - 1; i >= 0; i--)
    //{
    //    vkDestroyImageView(VulkanGlobals.device, VulkanGlobals.swapchainImageViews[i], nullptr);
    //}

    //for (auto i = VulkanGlobals.swapchainImages.size() - 1; i >= 0; i--)
    //{
    //    vkDestroyImage(VulkanGlobals.device, VulkanGlobals.swapchainImages[i], nullptr);
    //}

    vkDestroyImageView(VulkanGlobals.device, VulkanGlobals.depthImageView, nullptr);
    vkDestroySwapchainKHR(VulkanGlobals.device, VulkanGlobals.swapchain, nullptr);
	vkDestroySurfaceKHR(vkInstance, VulkanGlobals.surface, nullptr);
    vkDestroyDevice(VulkanGlobals.device, nullptr);
    vkDestroyInstance(vkInstance, nullptr);
    SDL_DestroyWindow(window);
}
