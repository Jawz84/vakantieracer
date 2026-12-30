// The actions of the game, such as the start and the finish. Original file:
// RED\Game\prog\ev_main.cpp. The ones after 0x00429e30 lie between it and ev_tank.cpp, so for
// these the file is a guess. The names are ours. docs/reference/race.md describes the actions.
#include "events.h"

// GLOBAL: SPEL 0x004f8538
int g_message = -1;

// 1 while the starting lights run, 0 before and after that, -1 when the stage has none.
// GLOBAL: SPEL 0x004fe388
int g_startLights = -1;
