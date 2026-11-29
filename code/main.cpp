#include "system.h"
#include "event.h"

int main() 
{
    Sys_Init();
    
    while (true) 
    {
        Events_Poll();
    }

    return 0;
}
