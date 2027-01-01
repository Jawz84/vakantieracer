// Trigger 9. The start-up functions of the streams stand right before it, so the original has a file
// of its own for it. The name of the file is a guess, the other names are ours.
#include <iostream>

// GLOBAL: SPEL 0x0054e3f9
// _Ios_init

// GLOBAL: SPEL 0x0054e3f8
// _Wios_init

#include "plr_car.h"
#include "triggers.h"

// FUNCTION: SPEL 0x004417e0
void TriggerZeroChunk(int object)
{
    if (object == g_playerObject)
        g_isAtZeroChunk = 1;
}

// SYNTHETIC: SPEL 0x00441800
// $CRT_CPP_Initializer
