#include "render.h"
#include "system.h"

#include <SDL3/SDL_vulkan.h>
#include <vulkan/vulkan.h>
#define VMA_IMPLEMENTATION
#include <vma/vk_mem_alloc.h>

#include <stdio.h>
#include <vector>

struct vulkan_globals_t 
{
    VkDevice device;
    VkPhysicalDevice physicalDevice;
    char physicalDeviceName[256];
    uint32_t graphicsQueueFamilyIndex;
    VkQueue queue;
    VmaAllocator allocator;
};

vulkan_globals_t VulkanGlobals;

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
    for (size_t i = 0; i < queueFamilies.size(); i++) {
        if (queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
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
}

static void Vk_SetupSwapchain()
{
    // SDL_Vulkan_CreateSurface()
}

void R_Init()
{
	Vk_CreateInstance();
    Vk_SelectPhysicalDevice();
    Vk_SetupQueues();
    Vk_CreateDevice();
    Vk_SetupAllocator();
    Vk_SetupSwapchain();
}

void R_End()
{
    vkDestroyInstance(vkInstance, nullptr);
}
