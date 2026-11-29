#include "event.h"
#include "system.h"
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

            case SDL_EVENT_KEY_DOWN:
            {
                printf("Key down\n");
            } break;

            default:
                break;
        }
    }
}