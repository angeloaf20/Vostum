#include "input.h"
#include "system.h"
#include <stdio.h>
#include <SDL3/SDL.h>

struct key_t
{
    const char *name;
    int value;
    bool down;
    int time;
};

key_t keys[NUM_KEYS] = {
    { "ESCAPE", 0, KS_UP, 0 },
    { "TAB", 1, KS_UP, 0 },
    { "LSHIFT", 2, KS_UP, 0 },
    { "LCTRL", 3, KS_UP, 0 },
};

void IN_Init()
{
     
}

void IN_SetKeyState(int key, bool down)
{
    keys[key].down = down;
}

bool IN_KeyPressed(int key)
{
    return keys[key].down;
}

bool IN_KeyUp(int key)
{
    return !keys[key].down;
}

bool IN_KeyHeld(int key)
{
    return keys[key].down;
}

