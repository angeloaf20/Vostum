#include "event.h"
#include "system.h"
#include "input.h"
#include "config.h"
#include <stdio.h>
#include <SDL3/SDL.h>

void Events_Poll()
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            {
                printf("Close requested");
                Sys_Exit(0);
            } break;

            case SDL_EVENT_KEY_UP:
            case SDL_EVENT_KEY_DOWN:
            {
                int key = event.key.scancode;
                
                IN_SetKeyState(key, event.key.down);
            } break;

            default:
                break;
        }
    }
}

void Events_Process()
{
    if (GlobalConfig.hasExitKey && IN_KeyPressed(GlobalConfig.exitKey))
    {
        Sys_Exit(0);
    }
}
