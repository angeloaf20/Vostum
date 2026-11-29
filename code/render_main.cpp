#include "render.h"
#include "system.h"

#include <SDL3/SDL_vulkan.h>
#include <vulkan/vulkan.h>

struct vulkan_globals_t 
{
    VkDevice device;
    VkPhysicalDevice physicalDevice;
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

    VkInstanceCreateInfo instanceCI{
        .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pApplicationInfo = &appInfo
    };

    VkResult res = vkCreateInstance(&instanceCI, nullptr, &vkInstance);
    
    Sys_CheckResult(res == VK_SUCCESS, "vkCreateInstance Failed");
}

static void Vk_CreateDebugMessenger()
{

}

static void Vk_CreateDevice()
{

}

void R_Init()
{
	Vk_CreateInstance();
}

void R_End()
{
    vkDestroyInstance(vkInstance, nullptr);
}
