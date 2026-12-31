// Counts the frames. The functions lie between Gm_main.cpp and plr_car.cpp. The original file is not
// known, so its name is a guess that keeps this place: the constant of StopFrameCount comes after
// those of gm_init.cpp. The names are ours.
#include <time.h>

#include "../dxdraw/font.h"
#include "../dxdraw/initlib.h"
#include "gm_rate.h"

// GLOBAL: SPEL 0x0054cc70
clock_t g_frameCountStart;

// Nothing reads it.
// GLOBAL: SPEL 0x0054cc74
clock_t g_unk0x0054cc74;

// GLOBAL: SPEL 0x0054cc78
int g_frameCount;

// FUNCTION: SPEL 0x00439df0
void StartFrameCount()
{
    g_unk0x0054cc74 = g_frameCountStart = clock();
    g_frameCount = 0;
}

// FUNCTION: SPEL 0x00439e10
void CountFrame()
{
    g_frameCount++;
}

// FUNCTION: SPEL 0x00439e20
int StopFrameCount()
{
    double seconds = (clock() - g_frameCountStart) / (double)CLOCKS_PER_SEC;
    Log("(%d) frames (%f) sec\n", g_frameCount, seconds);
    seconds = g_frameCount / seconds;
    Log("fps = %f\n", seconds);
    return (int)seconds;
}

// FUNCTION: SPEL 0x00439e90
void ShowFrameRate()
{
    clock_t time = clock() - g_frameCountStart;
    PrintText(0, 20, 400, "[fps:%f]", g_frameCount / (time / (double)CLOCKS_PER_SEC));
}
