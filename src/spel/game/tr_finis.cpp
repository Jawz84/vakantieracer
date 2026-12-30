// The laps and the finish. Original file: RED\Game\prog\Tr_finis.cpp. The names are ours, except
// trigger_find_start_position. docs/reference/race.md describes what happens at the finish.
#include "triggers.h"

// GLOBAL: SPEL 0x0054d348
int g_lapTimes[MAX_LAP_TIMES] = {0};

// The number of time checks in the last lap.
// GLOBAL: SPEL 0x004feee0
int g_lastTimeCheckCount = -1;
