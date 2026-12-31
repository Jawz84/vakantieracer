// The player's car. Original file: RED\Game\prog\plr_car.cpp. The names are ours.
#include <windows.h>

#include "../dxdraw/initlib.h"
#include "../engine/object.h"
#include "ai_main.h"
#include "car_data.h"
#include "events.h"
#include "gm_body.h"
#include "plr_car.h"
#include "plr_main.h"
#include "snd_main.h"

const int HIT_COUNT = 3;

void FUN_0043b070();
void FUN_0043b080();
void InitPlayerSounds();
void InitHitSounds();

// The record of the player's car in g_aiStates, or -1.
// GLOBAL: SPEL 0x004fd618
int g_playerAi = -1;

// GLOBAL: SPEL 0x004fd61c
int g_turboSample = -1;

// GLOBAL: SPEL 0x0054ce18
float g_steer = 0.0f;

// GLOBAL: SPEL 0x0054ce1c
float g_throttle = 0.0f;

// GLOBAL: SPEL 0x0054ce24
int g_unk0x0054ce24 = 0;

// GLOBAL: SPEL 0x0054ce28
int g_unk0x0054ce28 = 0;

// Of a soft, a normal and a hard hit.
// GLOBAL: SPEL 0x0054ce2c
int g_hitSamples[HIT_COUNT][2] = {0};

// SCHUUR, Dutch for scrape. A soft hit plays it when the last hit was less than 0.3 seconds ago.
// GLOBAL: SPEL 0x0054cfac
int g_scrapeSample = 0;

// GLOBAL: SPEL 0x0054cfb0
int g_unk0x0054cfb0 = 0;

// GLOBAL: SPEL 0x0054cfb4
int g_slipSample = 0;

// The action CarHandbrake of the controls. AddForces also sets it when the race is not going on.
// GLOBAL: SPEL 0x0054cfb8
int g_handbrake = 0;

// GLOBAL: SPEL 0x0054cfbc
int g_turbo = 0;

// GLOBAL: SPEL 0x0054cfc8
int g_brake = 0;

// GLOBAL: SPEL 0x0054cfcc
int g_brakeLight = 0;

// GLOBAL: SPEL 0x0054cfd4
int g_unk0x0054cfd4 = 0;

// GLOBAL: SPEL 0x0054cfdc
int g_isTurboHeard = 0;

// GLOBAL: SPEL 0x0054cfe0
int g_turboTickTime = 0;

// The number of the player's object.
// GLOBAL: SPEL 0x0054cff0
int g_playerObject = 0;

// The car's record in g_carData.
// GLOBAL: SPEL 0x0054cff4
int g_playerCar = 0;

// GLOBAL: SPEL 0x0054cffc
int g_unk0x0054cffc = 0;

// GLOBAL: SPEL 0x0054d014
int g_playerChunk = 0;

// GLOBAL: SPEL 0x0054d018
PlayerMotion g_playerMotion;

// GLOBAL: SPEL 0x0054d040
int g_isDrivenByAi = 0;

// Set to 1 when a chase of the player starts and when it ends.
// GLOBAL: SPEL 0x0054d050
float g_unk0x0054d050 = 0;

// The upgrades of the car, 0 to 2.
// GLOBAL: SPEL 0x0054d0a0
int g_engineLevel = 0;

// GLOBAL: SPEL 0x0054d0a4
int g_tyreLevel = 0;

// GLOBAL: SPEL 0x0054d0a8
int g_turboLevel = 0;

// GLOBAL: SPEL 0x0054d0ac
int g_absLevel = 0;

// GLOBAL: SPEL 0x0054d0b0
int g_gearboxLevel = 0;

// GLOBAL: SPEL 0x0054d0b4
int g_injectionLevel = 0;

// Lets the computer drive the player's car. Nothing calls this one or the next.
// FUNCTION: SPEL 0x0043a630
void StartPlayerAi()
{
    int waypoint = g_objects[g_playerObject].m_waypoint;
    if (g_playerAi == -1)
    {
        AddAi(g_playerObject, 0, waypoint, 0);
        g_playerAi = g_objects[g_playerObject].m_ai;
    }
    g_aiStates[g_objects[g_playerObject].m_ai].m_waypoint = waypoint;
    g_objects[g_playerObject].m_unk0x5c = 0;
    g_isDrivenByAi = 1;
}

// FUNCTION: SPEL 0x0043a6c0
void StopPlayerAi()
{
    g_objects[g_playerObject].m_unk0x5c = 0;
    g_isDrivenByAi = 0;
}

// FUNCTION: SPEL 0x0043a6e0
void FUN_0043a6e0()
{
    if (g_unk0x00518aa0 == 1 || g_unk0x0054cfb0 == 1)
    {
        if (!g_unk0x0054cfd4)
            g_unk0x0054cfd4 = 1;
    }
    else if (g_unk0x0054cfd4)
        g_unk0x0054cfd4 = 0;
}

// FUNCTION: SPEL 0x0043a720
void UpdateSlipSound()
{
    if (!GetUnk0x81())
        return;

    CSndSource* source = g_sndEngine.m_sources.Get(g_slipSample);
    if (g_skid < 1)
    {
        if (source->IsPlaying())
            g_sndEngine.m_sources.Get(g_slipSample)->Stop();
    }
    else
    {
        int pitch = (g_skid - 1) * 4;
        int volume = g_skid * 5 + 60;
        if (volume > 100)
            volume = 100;
        source->SetVolume(volume);
        if (!source->IsPlaying())
            g_sndEngine.m_sources.Get(g_slipSample)->Play(1);
        source->SetPitch(pitch);
    }
}

// FUNCTION: SPEL 0x0043a9d0
void UseTurbo(int object, int on)
{
    if (on)
    {
        int now = GetTickCount();
        if (now - g_turboTickTime >= 100)
        {
            g_turboTickTime = now;
            if (g_unk0x0054d00c > 0)
            {
                if (!g_sndEngine.m_sources.Get(g_turboSample)->IsPlaying() && !g_isTurboHeard)
                {
                    g_sndEngine.m_sources.Get(g_turboSample)->Play(0);
                    g_isTurboHeard = 1;
                }
                g_turbo = 1;
                g_unk0x0054d00c--;
            }
            else
                g_turbo = 0;
        }
    }
    else
    {
        g_sndEngine.m_sources.Get(g_turboSample)->Stop();
        g_isTurboHeard = 0;
        g_turbo = 0;
    }
}

// FUNCTION: SPEL 0x0043b030
void InitPlayerSounds()
{
    g_unk0x0054ce24 = -1;
    g_unk0x0054ce28 = -1;
    g_turboSample = FindSample("TURBO");
    g_slipSample = FindSample("SLIP");
    InitHitSounds();
}

// FUNCTION: SPEL 0x0043b070
void FUN_0043b070()
{
}

// FUNCTION: SPEL 0x0043b080
void FUN_0043b080()
{
}

// FUNCTION: SPEL 0x0043b090
void FUN_0043b090()
{
}

// FUNCTION: SPEL 0x0043bce0
void InitHitSounds()
{
    const char* names[HIT_COUNT][2] = {
        {"SOFT_CAR_HIT1", "SOFT_CAR_HIT2"},
        {"MID_CAR_HIT1", "MID_CAR_HIT2"},
        {"HARD_CAR_HIT1", "HARD_CAR_HIT2"},
    };

    g_scrapeSample = FindSample("SCHUUR");
    for (int i = 0; i < HIT_COUNT; i++)
        for (int j = 0; j < 2; j++)
            g_hitSamples[i][j] = FindSample(names[i][j]);
}

// Nothing calls it.
// FUNCTION: SPEL 0x0043c040
void CheckRange(const char* file, int line, int value, int minimum, int maximum)
{
    if (value < minimum || value > maximum)
        FatalError("%s (%d) incorrect value set\nvalue=%d, (min_value:%d, max_value:%d)!", file, line, value,
                   minimum, maximum);
}
