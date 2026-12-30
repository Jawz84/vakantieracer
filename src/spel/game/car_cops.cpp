// The police cars that have their siren on. Original file: RED\Game\prog\Car_cops.cpp. The name of
// the function is ours.
#include "ai.h"

// Their objects, or -1.
// GLOBAL: SPEL 0x00516d9c
int g_activeCops[ACTIVE_COP_COUNT] = {0};

// The comparison needs this stub: GivesUp calls two functions that are not written yet, and
// without it both calls look the same.
// STUB: SPEL 0x00414db0
void SetSiren(int object, int on)
{
}
