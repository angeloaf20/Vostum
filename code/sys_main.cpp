#include "system.h"
#include "render.h"
#include "config.h"
#include <SDL3/SDL.h>
#include <stdio.h>

static bool initialized_sdl = false;

//  ===================
//  Start up subsystems
//  ===================
void Sys_Init()
{
    Config_Init();

    initialized_sdl = SDL_InitSubSystem(SDL_INIT_VIDEO);

	if (!initialized_sdl) 
    {
		Sys_Error("SDL_Init Failed!");
	}

    R_Init();
}

//  ===================
//  Shut down subsystems and exit program
//  ===================
void Sys_Exit(int code)
{
    R_End();

    if (initialized_sdl) {
        SDL_Quit();
    }

    exit(0);
}

//  ===================
//  Fatal error check. If some condition isn't met and a subsystem relies on it, shut the whole thing down
//  ===================
void Sys_Check(bool condition, const char *str)
{
    if (!condition) {
        Sys_Error(str);
    }
}

//  ===================
//  Display an error popup window and log in the console. If SDL isn't initialized, just
//  log to the terminal.
//  ===================
void Sys_Error(const char *str)
{
    printf("%s\n", str);

    if (initialized_sdl)
    {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", str, nullptr);
    }
    
    Sys_Exit(1);
}
