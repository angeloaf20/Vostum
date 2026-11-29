#ifndef SYSTEM_H
#define SYSTEM_H

void Sys_Init();
void Sys_Error(const char *str);
void Sys_Exit(int code);
void Sys_Check(bool condition, const char *str);

#endif
