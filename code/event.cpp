#include "event.h"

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
                
            } break;

            default:
                break;
        }
    }
}