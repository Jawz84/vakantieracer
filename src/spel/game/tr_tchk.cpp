// The time checks, and the functions of the other triggers in the road. Original file:
// RED\Game\prog\tr_tchk.cpp. Only CheckLapTime names it, in a message: the rest lies between
// Tr_finis.cpp and Main.cpp, in files whose names are not known. The names are ours, except
// init_all_triggers. docs/reference/race.md lists the triggers.
#include "triggers.h"

// GLOBAL: SPEL 0x0054e33c
int g_recordTimeChecks[MAX_TIME_CHECKS] = {0};

// GLOBAL: SPEL 0x0054e3f0
int g_timeLeft = 0;
