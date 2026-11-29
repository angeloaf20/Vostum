#include "system.h"
#include "event.h"

int main() 
{
    Sys_Init();
    
    while (true) 
    {
        Events_Poll();
        Events_Process();
    }

    return 0;
}
