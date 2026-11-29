#include "system.h"

#include "config.h"
#include <SDL3/SDL.h>

static bool initialized_sdl = false;
static SDL_Window *window;

void Sys_Init()
{
    initialized_sdl = SDL_InitSubSystem(SDL_INIT_VIDEO);

	if (!initialized_sdl) 
    {
		Sys_Error("SDL_Init Failed!");
	}

    window = SDL_CreateWindow("Vostum", GlobalConfig.width, GlobalConfig.height, SDL_WINDOW_VULKAN);

    if (window == nullptr) {
        initialized_sdl = false;
        Sys_Error("SDL_CreateWindow Failed!");
    }
}

// Display an error message and then exit the program. 
// Used for fatal errors, i.e. SDL didn't initialize, couldn't create VkInstance, etc.
void Sys_Error(const std::string &msg)
{
    if (initialized_sdl)
    {
 
    }
    else
    {
        printf("%s\n", msg.c_str());
    }

    exit(1);
}
