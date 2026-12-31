// The time checks, and the functions of the other triggers in the road. Original file:
// RED\Game\prog\tr_tchk.cpp. Only CheckLapTime names it, in a message: the rest lies between
// Tr_finis.cpp and Main.cpp, in files whose names are not known. The names are ours, except
// init_all_triggers. docs/reference/race.md lists the triggers.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include "../dxdraw/initlib.h"
#include "../engine/ifc_main.h"
#include "../engine/object.h"
#include "../engine/rd_main.h"
#include "../engine/viewport.h"
#include "../engine/waypoint.h"
#include "ai.h"
#include "ai_radio.h"
#include "car_race.h"
#include "events.h"
#include "gm_clock.h"
#include "plr_car.h"
#include "plr_main.h"
#include "settings.h"
#include "triggers.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\tr_tchk.cpp"

const int TRIGGER_COUNT = 58;

// Set by trigger 9. Nothing reads it.
// GLOBAL: SPEL 0x0054d048
int g_isAtZeroChunk = 0;

// Nothing sets it to 1, so the color of the fog never changes.
// GLOBAL: SPEL 0x0054e2e8
int g_isFogChanging = 0;

// The color changes once in so many frames.
// GLOBAL: SPEL 0x0054e2f0
int g_fogInterval = 0;

// GLOBAL: SPEL 0x0054e2f4
int g_fogFrame = 0;

// GLOBAL: SPEL 0x0054e2f8
int g_fogRed = 0;

// GLOBAL: SPEL 0x0054e2fc
int g_fogGreen = 0;

// GLOBAL: SPEL 0x0054e300
int g_fogBlue = 0;

// GLOBAL: SPEL 0x0054e304
float g_unk0x0054e304 = 0;

// GLOBAL: SPEL 0x0054e308
float g_unk0x0054e308 = 0;

// The times of the time checks in this lap, and in the fastest one.
// GLOBAL: SPEL 0x0054e314
int g_timeChecks[MAX_TIME_CHECKS] = {0};

// GLOBAL: SPEL 0x0054e33c
int g_recordTimeChecks[MAX_TIME_CHECKS] = {0};

// The chunks of the checkpoints that the player passed.
// GLOBAL: SPEL 0x0054e364
int g_checkpointChunks[32] = {0};

// GLOBAL: SPEL 0x0054e3e4
int g_lapTimeDifference = 0;

// GLOBAL: SPEL 0x0054e3e8
int g_timeCheckCount = 0;

// GLOBAL: SPEL 0x0054e3ec
int g_unk0x0054e3ec = 0;

// GLOBAL: SPEL 0x0054e3f0
int g_timeLeft = 0;

// GLOBAL: SPEL 0x0054e3f4
int g_checkpointCount = 0;

// In km/h.
// GLOBAL: SPEL 0x004feaa8
int g_speedLimit = -1;

// GLOBAL: SPEL 0x004feed4
int g_isStartAhead = 1;

// GLOBAL: SPEL 0x004feab0
void (*g_triggers[256])(int object) = {
    0, TriggerSpeedCamera, TriggerRepair, TriggerNothing, TriggerLimit50, TriggerLimit70, TriggerLimit100,
    TriggerUnk7, TriggerLimit120, TriggerZeroChunk, 0, 0, 0, TriggerStart, TriggerFinish,
    TriggerFinishValid, TriggerFog, TriggerFogEnd, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, TriggerCheckpoint, 0, 0, TriggerPlace48, TriggerPlace49, TriggerPlace50,
    TriggerPlace51, TriggerPlace52, TriggerPlace53, TriggerPlace54, TriggerPlace55, TriggerPlace56,
    TriggerPlace57,
};

// FUNCTION: SPEL 0x00440770
void FUN_00440770()
{
    StartAction(5, InitFogChange, UpdateFogChange, EndFogChange);
}

// Trigger 16.
// FUNCTION: SPEL 0x00440790
void TriggerFog(int object)
{
    if (g_playerObject == object)
    {
        g_fogRed = 0;
        g_fogGreen = 0;
        g_fogBlue = 255;
        g_unk0x0054e304 = 3.5f;
        g_unk0x0054e308 = 2000.0f;
        g_fogInterval = 1;
        g_fogFrame = 0;
    }
}

inline void SetFog(int isOn, int color, float start, float end)
{
    g_d3dDevice.EnableFog(isOn);
    g_d3dDevice.SetFogColor(color);
    g_d3dDevice.SetFogStart(start);
    g_d3dDevice.SetFogEnd(end);
}

// Trigger 17.
// FUNCTION: SPEL 0x004407e0
void TriggerFogEnd(int object)
{
    if (g_playerObject == object)
    {
        SetFog(0, 0xc8c8ff, 3.5f, 1000.0f);
        g_isFogChanging = 0;
    }
}

// FUNCTION: SPEL 0x00440a90
void StartFog()
{
    if (g_unk0x0054cbc2)
        SetFog(1, 0xb4b4c8, 3.5f, 1000.0f);
}

// Nothing calls it.
// FUNCTION: SPEL 0x00440dc0
void StopFog()
{
    if (g_unk0x0054cbc2)
        SetFog(0, 0xb4b4c8, 3.5f, 1000.0f);
}

// FUNCTION: SPEL 0x004411f0
void init_all_triggers()
{
    for (int i = 0; i < TRIGGER_COUNT; i++)
        SetTrigger(i, g_triggers[i]);
    FUN_00440770();
    TriggerLimit70(g_playerObject);
}

// Nothing calls it.
// FUNCTION: SPEL 0x00441230
void TriggerUndefined(int)
{
    FatalError("Undefined trigger called!");
}

// Trigger 3.
// FUNCTION: SPEL 0x00441240
void TriggerNothing(int)
{
}

// Trigger 1.
// FUNCTION: SPEL 0x00441250
void TriggerSpeedCamera(int object)
{
    if (g_unk0x0054cffc > g_speedLimit && g_objects[object].m_unk0x34 < g_objects[object].m_chunk)
    {
        PlaySample("FLITS", 0);
        StartAction(0, InitFlash, UpdateFlash, EndFlash);
    }
}

// The speed limits: triggers 4, 5, 6 and 8.
// FUNCTION: SPEL 0x004412b0
void TriggerLimit50(int)
{
    g_speedLimit = 50;
}

// FUNCTION: SPEL 0x004412c0
void TriggerLimit70(int)
{
    g_speedLimit = 70;
}

// FUNCTION: SPEL 0x004412d0
void TriggerLimit100(int)
{
    g_speedLimit = 100;
}

// FUNCTION: SPEL 0x004412e0
void TriggerLimit120(int)
{
    g_speedLimit = 120;
}

// Trigger 7.
// FUNCTION: SPEL 0x004412f0
void TriggerUnk7(int)
{
    if (g_isAction9Active)
        g_isAction9Done = 1;
    else
        StartAction(9, InitAction9, UpdateAction9, EndAction9);
}

// The places that the police radio names: triggers 48 to 57.
// FUNCTION: SPEL 0x00441320
void TriggerPlace48(int)
{
    g_copRadio.SetPlace(48);
}

// FUNCTION: SPEL 0x00441330
void TriggerPlace49(int)
{
    g_copRadio.SetPlace(49);
}

// FUNCTION: SPEL 0x00441340
void TriggerPlace50(int)
{
    g_copRadio.SetPlace(50);
}

// FUNCTION: SPEL 0x00441350
void TriggerPlace51(int)
{
    g_copRadio.SetPlace(51);
}

// FUNCTION: SPEL 0x00441360
void TriggerPlace52(int)
{
    g_copRadio.SetPlace(52);
}

// FUNCTION: SPEL 0x00441370
void TriggerPlace53(int)
{
    g_copRadio.SetPlace(53);
}

// FUNCTION: SPEL 0x00441380
void TriggerPlace54(int)
{
    g_copRadio.SetPlace(54);
}

// FUNCTION: SPEL 0x00441390
void TriggerPlace55(int)
{
    g_copRadio.SetPlace(55);
}

// FUNCTION: SPEL 0x004413a0
void TriggerPlace56(int)
{
    g_copRadio.SetPlace(56);
}

// FUNCTION: SPEL 0x004413b0
void TriggerPlace57(int)
{
    g_copRadio.SetPlace(57);
}

// Trigger 13. It starts the clocks, once.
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

// Trigger 2.
// FUNCTION: SPEL 0x00441540
void TriggerRepair(int object)
{
    if (g_waypoints[g_objects[object].m_waypoint].m_type == 2)
    {
        if (g_turboLevel)
            SetUnk0x0054d00c(100);
        SetUnk0x0054cff8(0);
        PlaySample("REPAIR", 0);
        g_message = 48;
    }
}

// The difference with the same time check in the fastest lap.
// FUNCTION: SPEL 0x004415d0
void CheckLapTime(int)
{
    int time = GetTimer(0);
    if (g_lapRecord == 0x0fffffff)
    {
        g_lapTimeDifference = 0;
        g_timeChecks[g_timeCheckCount] = time;
        g_timeCheckCount++;
        return;
    }
    if (g_timeCheckCount < 0 || g_timeCheckCount >= MAX_TIME_CHECKS)
        FatalError("%s (%d) Index current time check incorrect!\nIndex: %d", SOURCE, 68, g_timeCheckCount);
    g_lapTimeDifference = time - g_recordTimeChecks[g_timeCheckCount];
    g_timeChecks[g_timeCheckCount] = time;
    g_timeCheckCount++;
}

// FUNCTION: SPEL 0x00441650
void AddExtraTime(int)
{
    int time = GetTimer(11);
    SetTimerLimit(11, g_timeLeft + time);
    PlaySample("CHECKPOINT", 0);
}

// Remembers the player's chunk as a checkpoint, unless one next to it is there already.
// FUNCTION: SPEL 0x00441680
int AddCheckpoint()
{
    for (int i = 0; i < g_checkpointCount; i++)
        if (g_playerChunk >= g_checkpointChunks[i] - 1 && g_playerChunk <= g_checkpointChunks[i] + 1)
            return 0;
    g_checkpointChunks[g_checkpointCount] = g_playerChunk;
    g_checkpointCount++;
    return 1;
}

// Trigger 45.
// FUNCTION: SPEL 0x004416d0
void TriggerCheckpoint(int object)
{
    if (g_hasCheckpoints && AddCheckpoint())
    {
        if (!g_stages[g_stage].m_isCity)
            AddExtraTime(object);
        else
            CheckLapTime(object);
        g_message = 44;
        g_unk0x0054e3ec = 1;
    }
}

// Trigger 9.
// FUNCTION: SPEL 0x004417e0
void TriggerZeroChunk(int object)
{
    if (object == g_playerObject)
        g_isAtZeroChunk = 1;
}
