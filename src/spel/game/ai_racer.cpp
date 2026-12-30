// The opponents' places in the race. Original file: RED\Game\prog\ai_racer.cpp. The names are ours.
#include "ai.h"

// It lies among the data of car_phys.cpp and what follows it, so the file is a guess.
// GLOBAL: SPEL 0x004f3e10
Racer g_racers[OPPONENT_COUNT] = {
    {3, 0, 1, -1}, {3, 0, 2, -1}, {3, 0, 3, -1}, {3, 0, 4, -1}, {3, 0, 5, -1}, {3, 0, 6, -1}};

// F11 freezes the opponents, and so does one of the bonuses.
// GLOBAL: SPEL 0x00516adc
bool g_isFrozenByKey = false;
