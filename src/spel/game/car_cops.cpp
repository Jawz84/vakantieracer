// The police cars that have their siren on. Original file: RED\Game\prog\Car_cops.cpp. The names
// are ours.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include <iostream>

// GLOBAL: SPEL 0x00516d99
// _Ios_init

// GLOBAL: SPEL 0x00516d98
// _Wios_init

#include <windows.h>

#include "../dxdraw/initlib.h"
#include "ai.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\Car_cops.cpp"
#define NOT_INITTED "\n%s (%d) Array of active cops not initted yet!"

// Their objects, or -1.
// GLOBAL: SPEL 0x00516d9c
int g_activeCops[ACTIVE_COP_COUNT] = {0};

// Whether any siren is on.
// GLOBAL: SPEL 0x00516dec
int g_sirenOn = 0;

// GLOBAL: SPEL 0x00516df0
int g_activeCopsInitted = 0;

// GLOBAL: SPEL 0x00516df4
int g_sirenCount = 0;

// GLOBAL: SPEL 0x00516df8
int g_unk0x00516df8 = 0;

// When it last changed.
// GLOBAL: SPEL 0x00516dfc
unsigned int g_unk0x00516dfc = 0;

// It lies between ai_wmap.cpp and Car_cops.cpp, so the file is a guess.
// FUNCTION: SPEL 0x00414cb0
void InitActiveCops()
{
    for (int i = 0; i < ACTIVE_COP_COUNT; i++)
        g_activeCops[i] = -1;
    g_activeCopsInitted = 1;
}

// FUNCTION: SPEL 0x00414cd0
int FindFreeActiveCop()
{
    if (!g_activeCopsInitted)
        FatalError(NOT_INITTED, SOURCE, 84);
    for (int i = 0; i < ACTIVE_COP_COUNT; i++)
        if (g_activeCops[i] == -1)
            return i;
    return -1;
}

// FUNCTION: SPEL 0x00414d10
int FindActiveCop(int object)
{
    if (!g_activeCopsInitted)
        FatalError(NOT_INITTED, SOURCE, 116);
    for (int i = 0; i < ACTIVE_COP_COUNT; i++)
        if (g_activeCops[i] == object)
            return i;
    return -1;
}

// A police car that switches its siren off stays in the list: the original only looks it up.
// FUNCTION: SPEL 0x00414d50
void SetActiveCop(int object, int on)
{
    if (!g_activeCopsInitted)
        FatalError(NOT_INITTED, SOURCE, 149);
    if (on)
    {
        if (FindActiveCop(object) == -1)
        {
            int index = FindFreeActiveCop();
            if (index != -1)
                g_activeCops[index] = object;
        }
    }
    else
    {
        FindActiveCop(object);
    }
}

// FUNCTION: SPEL 0x00414db0
void SetSiren(int object, int on)
{
    if (on)
    {
        g_sirenCount++;
    }
    else
    {
        g_sirenCount--;
        if (g_sirenCount < 0)
            g_sirenCount = 0;
    }
    SetActiveCop(object, on);
    g_sirenOn = g_sirenCount != 0;
}

// Switches a flag every 200 milliseconds while a siren is on.
// FUNCTION: SPEL 0x00414e00
void UpdateSiren()
{
    if (g_sirenOn)
    {
        unsigned int now = GetTickCount();
        if (GetTickCount() - g_unk0x00516dfc >= 200)
        {
            g_unk0x00516dfc = now;
            g_unk0x00516df8 = g_unk0x00516df8 == 0;
        }
    }
}

// FUNCTION: SPEL 0x00414e50
void InitAllCops()
{
    InitCops();
    InitActiveCops();
}
