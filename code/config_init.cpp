#include "config.h"

config_t GlobalConfig;

void Config_Init()
{
    // TODO: find config file, parse it, fill in GlobalConfig

    GlobalConfig.width = 1280;
    GlobalConfig.height = 720;
    GlobalConfig.hasExitKey = true;
}