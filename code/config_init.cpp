#include "config.h"
#include <SDL3/SDL.h>

config_t GlobalConfig;

void Config_Init()
{
    // TODO: find config file, parse it, fill in GlobalConfig

    GlobalConfig.width = 1280;
    GlobalConfig.height = 720;
    GlobalConfig.hasExitKey = true;

    if (GlobalConfig.hasExitKey)
    {
        GlobalConfig.exitKey = SDL_SCANCODE_ESCAPE; // todo - replace with custom key/scancode stuff
    }
}