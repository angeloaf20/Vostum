#ifndef R_MAIN_H
#define R_MAIN_H

#include <vulkan/vulkan.h>

struct vulkan_globals_t 
{
    VkDevice device;
};

extern vulkan_globals_t VulkanGlobals;

void R_Init();
void R_End();

#endif
