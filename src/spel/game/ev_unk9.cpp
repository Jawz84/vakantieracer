// Action 9, which only waits until trigger 7 comes again. The functions lie between cm_main.cpp and
// ev_cops.cpp. The original file is not known, so its name is a guess. The names are ours.
#include <string> // the original has its start-up function here (0x004282e0)

#include "events.h"

// GLOBAL: SPEL 0x00519cd8
int g_isAction9Active;

// GLOBAL: SPEL 0x00519cdc
int g_isAction9Done;

// FUNCTION: SPEL 0x004282a0
void InitAction9()
{
    g_isAction9Active = 1;
    g_isAction9Done = 0;
}

// FUNCTION: SPEL 0x004282c0
int UpdateAction9()
{
    return g_isAction9Done;
}

// FUNCTION: SPEL 0x004282d0
void EndAction9()
{
    g_isAction9Active = 0;
}

// SYNTHETIC: SPEL 0x004282e0
// $CRT_CPP_Initializer
