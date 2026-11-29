#ifndef CONFIG_H
#define CONFIG_H

struct config_t
{
    int width;
    int height;
    bool hasExitKey;

    SDL_Scancode exitKey;
};

extern config_t GlobalConfig;

static const char *ConfigPath = "";

void Config_Init();

#endif