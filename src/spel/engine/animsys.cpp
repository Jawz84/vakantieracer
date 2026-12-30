// The objects that the program loaded. Original file: RED\Engine\prog\Animsys.cpp. The names are
// ours.
#include "animsys.h"

// GLOBAL: SPEL 0x00563448
AnimSystem g_animSystem;

// The comparison needs this stub: functions that call it also call others that are not written yet.
// STUB: SPEL 0x00484a10
int AnimSystem::Find(const char* name)
{
    return 0;
}
