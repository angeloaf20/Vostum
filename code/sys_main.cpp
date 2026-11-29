#include "system.h"
#include "render.h"
#include "config.h"
#include <SDL3/SDL.h>
#include <stdio.h>

static bool initialized_sdl = false;
static SDL_Window *window;

//  ===================
//  Start up SDL, create window, start up Vulkan
//  ===================
void Sys_Init()
{
    Config_Init();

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

    R_Init();
}


void Sys_Exit(int code)
{
    R_End();

    if (initialized_sdl) {
        SDL_Quit();
    }

    exit(0);
}

void Sys_CheckResult(bool condition, const char *str)
{
    if (!condition) {
        Sys_Error(str);
    }
}

// Display an error message and then exit the program. 
// Used for fatal errors, i.e. SDL didn't initialize, couldn't create VkInstance, etc.
void Sys_Error(const char *str)
{
    if (initialized_sdl)
    {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "TeST", "MESSAGE", window);
    }
    else
    {
        printf("%s\n", str);
    }

    Sys_Exit(1);
}
