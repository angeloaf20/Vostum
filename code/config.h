#ifndef CONFIG_H
#define CONFIG_H

struct config_t
{
    int width;
    int height;
};

config_t GlobalConfig;

static const char *ConfigPath = "";

void Config_Init();

#endif