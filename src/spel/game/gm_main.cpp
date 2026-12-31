// The race itself: its states, the pause and the drawing of a frame. The functions lie between
// gm_init.cpp and RED\Game\prog\Gm_main.cpp, so the file is a guess. The names are ours.
#include <iostream>

// GLOBAL: SPEL 0x0054cc67
// _Ios_init

// GLOBAL: SPEL 0x0054cc66
// _Wios_init

#include <windows.h>

#include "../dxdraw/inifile.h"
#include "../engine/object.h"
#include "../engine/timing.h"
#include "ai.h"
#include "events.h"
#include "gm_clock.h"
#include "plr_car.h"
#include "plr_main.h"
#include "settings.h"

// The last second for which TIME_TICK was played.
// GLOBAL: SPEL 0x0054cc6c
int g_lastTick = 0;

// GLOBAL: SPEL 0x0054d034
int g_unk0x0054d034 = 0;

// Ends the race when the time to the next checkpoint is over.
// FUNCTION: SPEL 0x00438df0
void CheckTimeLeft()
{
    if (!g_stages[g_stage].m_isCity && !g_gameState)
    {
        if (IsTimerExpired(11))
        {
            g_gameOverCause = 1;
            SetGameState(6);
        }
        else
        {
            int seconds = GetTimer(11) / 1000;
            if (seconds < 6 && seconds != g_lastTick)
            {
                g_lastTick = seconds;
                PlaySample("TIME_TICK", 0);
            }
        }
    }
}

// FUNCTION: SPEL 0x00438e80
void CheckPlayerDamage()
{
    if (GetUnk0x0054cff8() >= 99 && !g_gameState)
    {
        g_gameOverCause = 0;
        SetGameState(6);
    }
}

// FUNCTION: SPEL 0x00438eb0
void WaitForKey()
{
    int isPressed = 0;
    while (IsKeyDown('P'))
        ;
    do
    {
        for (int key = 0; key < 256; key++)
        {
            if (IsKeyDown(key))
            {
                isPressed = 1;
                while (IsKeyDown(key))
                    ;
            }
        }
    } while (!isPressed);
}

// J or Y stops the race.
// FUNCTION: SPEL 0x00438f10
void AskToQuit()
{
    int quit = 0;
    while (IsKeyDown(VK_ESCAPE))
        ;
    while (!quit)
    {
        if (IsKeyDown('J') || IsKeyDown('Y'))
        {
            quit = 1;
            SetGameState(4);
        }
        if (IsKeyDown(VK_ESCAPE) || IsKeyDown('N'))
        {
            while (IsKeyDown(VK_ESCAPE))
                ;
            return;
        }
    }
}

// Draws less far when there are fewer than 10 frames in a second.
// FUNCTION: SPEL 0x00439050
void AdaptVisibleChunks()
{
    if (g_gameState == 0)
    {
        int minimum = g_unk0x0054cbc2 ? 25 : 15;
        if (1.0f / g_timing.GetUnk0x0c() < 10.0f && g_visibleChunks > minimum)
            g_visibleChunks--;
    }
}

// Shows the damage that the cars had after the last race.
// FUNCTION: SPEL 0x00439390
void ShowDamage()
{
    int object = g_playerObject;
    for (int i = 0; i < DAMAGE_REGION_COUNT; i++)
        if (g_playerDamageMeshes[i] != -1)
            g_objects[object].SetDamageMesh(i, g_playerDamageMeshes[i]);

    if (g_hasOpponents)
    {
        for (int i = 0; i < g_opponentCount; i++)
        {
            int object = g_racers[i].m_object;
            for (int j = 0; j < DAMAGE_REGION_COUNT; j++)
                if (g_racers[i].m_damageMeshes[j] != -1)
                    g_objects[object].SetDamageMesh(j, g_racers[i].m_damageMeshes[j]);
        }
    }
}

// FUNCTION: SPEL 0x00439440
void StartRace()
{
    SetGameState(1);
    ResetPlayer();
    g_unk0x0054cb8e = 1;
    g_isFinished = 0;
    g_unk0x0054cbb2 = 0;
    g_unk0x0054d034 = 0;
    ShowDamage();
}
