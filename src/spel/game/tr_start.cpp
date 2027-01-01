// The start line, trigger 13. The start-up functions of the streams stand right before it, so the
// original has a file of its own for it. The name of the file is a guess, the other names are ours.
#include <iostream>

// GLOBAL: SPEL 0x0054e30d
// _Ios_init

// GLOBAL: SPEL 0x0054e30c
// _Wios_init

#include "../engine/ifc_main.h"
#include "../engine/rd_main.h"
#include "../engine/waypoint.h"
#include "car_race.h"
#include "gm_clock.h"
#include "plr_main.h"
#include "triggers.h"

// GLOBAL: SPEL 0x004feed4
int g_isStartAhead = 1;

// It starts the clocks, once.
// FUNCTION: SPEL 0x00441470
void TriggerStart(int)
{
    if (g_isStartAhead)
    {
        ResetTimer(0);
        ResetTimer(11);
        StartRaceTimer();
        StartOpponentTimers();
        g_isStartAhead = 0;
    }
}

// The place in the track before the start line, or 0.
// FUNCTION: SPEL 0x004414a0
int FindStart()
{
    int count = g_chunkOrderCount;
    for (int i = 0; i < count; i++)
    {
        Chunk* chunk = &g_chunks[g_chunkOrder[i]];
        if (chunk->m_triggers[0] == 13 || chunk->m_triggers[1] == 13)
            return WrapChunk(i - 1);
    }
    return 0;
}

// SYNTHETIC: SPEL 0x00441510
// $CRT_CPP_Initializer
