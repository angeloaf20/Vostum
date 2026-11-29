#ifndef INPUT_H
#define INPUT_H

inline constexpr int NUM_KEYS = 512;

enum KeyState
{
    KS_UP = 0,
    KS_PRESSED, 
    KS_HELD
};

void IN_Init();
void IN_SetKeyState(int key, bool down);

bool IN_KeyPressed(int key);
bool IN_KeyUp(int key);
bool IN_KeyHeld(int key);

#endif