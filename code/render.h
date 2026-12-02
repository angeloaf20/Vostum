#ifndef RENDER_H
#define RENDER_H

struct vulkan_globals_t;
extern vulkan_globals_t VulkanGlobals;

struct SDL_Window;
extern SDL_Window *window;

void R_Init();
void R_End();

#endif
