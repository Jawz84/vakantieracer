// How the cars of the opponents and the police drive. Original file: RED\Game\prog\ai_carc.cpp. The
// functions before 0x004018c0 come after its start-up functions, so they belong to it too.
// CalculateStearing and IsRacerBraking are named by the messages, the other names are ours.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include <iostream>

// GLOBAL: SPEL 0x005129c1
// _Ios_init

// GLOBAL: SPEL 0x005129c0
// _Wios_init

#include <float.h>
#include <stdlib.h>

#include "../dxdraw/initlib.h"
#include "../engine/ifc_main.h"
#include "../engine/object.h"
#include "../engine/timing.h"
#include "ai.h"
#include "car_data.h"
#include "plr_car.h"
#include "settings.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\ai_carc.cpp"

// How far each racer stays behind the one in front, in chunks.
extern int g_racerDistances[OPPONENT_COUNT]; // 0x00516728

int FindOpponent(int object);                   // 0x0040b040
void RollCar(int object);                       // 0x00416a00
void PitchCar(int object);                      // 0x00416b10
void PutOnGround(int object);                   // 0x00416d50
int GetAngleTo(int object, Vector3 position);   // 0x00417d70
void Accelerate(int record);                    // 0x00417e70
void SteerWhileSliding(int record);             // 0x00418150

void ControlSpeed(int record, int path); // 0x00401910

// Which way the target is.
// FUNCTION: SPEL 0x004010c0
float GetTargetSide(int record)
{
    int object = g_aiRecords[record].m_object;
    int target = g_aiRecords[record].m_target;
    int bearing = GetBearing(object, g_objectTypes[g_objects[target].m_type].m_position);
    if (bearing < 2048.0f)
        return 20.0f;
    return -20.0f;
}

// Steers to a point. The original forgets the file and the line in the message.
// FUNCTION: SPEL 0x00401150
void CalculateStearing(int record, Vector3 position)
{
    int object;
    if (record < AI_RECORD_COUNT)
        object = g_aiRecords[record].m_object;
    else
        FatalError("Out of FSM array index. Function: CalculateStearing");
    int angle = GetAngleTo(object, position);
    float steer;
    if (angle > 200)
        steer = 100.0f;
    else if (angle < -200)
        steer = -100.0f;
    else
        steer = angle * 0.5f;
    g_aiRecords[record].m_steer = steer;
}

// How far an opponent is ahead of the player.
inline int GetChunksAhead(int record)
{
    int object = g_aiRecords[record].m_object;
    return GetChunkDifference(g_objects[object].m_chunk, g_objects[g_playerObject].m_chunk);
}

// The highest speed that an opponent may have now: it waits for a player who is far behind, and for
// the opponent behind it.
// FUNCTION: SPEL 0x00401230
float GetCatchUpSpeed(int record)
{
    float slowerFar[2] = {g_catchUpFar[0], g_catchUpFar[1]};
    float slowerClose[2] = {g_catchUpClose[0], g_catchUpClose[1]};
    int closeChunk;
    if (g_league == 0)
        closeChunk = (int)g_catchUpCloseChunk[0];
    else
        closeChunk = (int)g_catchUpCloseChunk[1];

    if (g_league != 2 && g_objects[g_playerObject].m_speed > g_catchUpSpeed &&
        GetChunksAhead(record) > g_catchUpFarChunk)
    {
        float speed = g_objects[g_playerObject].m_speed - slowerFar[g_league];
        if (speed < 10.0f)
            return 10.0f;
        return speed;
    }
    if (g_league != 2 && g_objects[g_playerObject].m_speed > g_catchUpSpeed &&
        GetChunksAhead(record) > closeChunk)
    {
        float speed = g_objects[g_playerObject].m_speed - slowerClose[g_league];
        if (speed < 10.0f)
            return 10.0f;
        return speed;
    }

    if (g_aiRecords[record].m_unk0x14 == 2)
        return g_aiCarData[g_racers[record].m_unk0x00].m_maxSpeed[5] - g_slowDownFactor;
    if (g_aiRecords[record].m_unk0x14 != 1 && g_racers[record].m_position < g_playerPosition)
    {
        for (int i = 0; i < g_opponentCount; i++)
        {
            if (g_racers[i].m_position == g_racers[record].m_position + 1)
            {
                if (g_objects[g_aiRecords[i].m_object].m_speed < 20.0f)
                    break;
                if (ChunkDistance(g_objects[g_aiRecords[record].m_object].m_chunk,
                                  g_objects[g_aiRecords[i].m_object].m_chunk) >
                    g_racerDistances[g_racers[i].m_position])
                    return g_objects[g_aiRecords[i].m_object].m_speed - 5.0f;
            }
        }
    }
    return FLT_MAX;
}

// Keeps the car at 40 m/s. The angle to the point is not used.
// FUNCTION: SPEL 0x00401520
void HoldSpeed(int record, Vector3 position)
{
    GetAngleTo(g_aiRecords[record].m_object, position);
    if (g_objects[g_aiRecords[record].m_object].m_speed < 40.0f)
    {
        g_aiRecords[record].m_unk0x8c += g_timing.GetUnk0x0c() * 75.0f;
        if (g_aiRecords[record].m_unk0x8c > 100.0f)
            g_aiRecords[record].m_unk0x8c = 100.0f;
        g_aiRecords[record].m_unk0x90 = 0.0f;
    }
    else if (record < OPPONENT_COUNT)
    {
        g_aiRecords[record].m_unk0x90 += g_timing.GetUnk0x0c() * 200.0f;
        if (g_aiRecords[record].m_unk0x90 > 100.0f)
            g_aiRecords[record].m_unk0x90 = 100.0f;
    }
    else
        g_objects[g_aiRecords[record].m_object].m_speed = 40.0f;
}

// Steers to a point and moves the car. Only a police car is put on the ground here.
// FUNCTION: SPEL 0x00401610
void MoveTo(int record, Vector3 position)
{
    int object = g_aiRecords[record].m_object;
    if (g_objectTypes[g_objects[object].m_type].m_angle < 0.0f)
        g_objectTypes[g_objects[object].m_type].m_angle += 4096.0f;
    if (g_objectTypes[g_objects[object].m_type].m_angle >= 4096.0f)
        g_objectTypes[g_objects[object].m_type].m_angle -= 4096.0f;
    Accelerate(record);
    CalculateStearing(record, position);
    SteerWhileSliding(record);
    RollCar(object);
    PitchCar(object);
    if (FindOpponent(object) == -1)
        PutOnGround(object);
}

// By its name; in fact, whether the throttle is not fully open.
// FUNCTION: SPEL 0x004018c0
int IsRacerBraking(int record)
{
    if (record < 0 || record >= g_opponentCount)
        FatalError("(%s):%d Illegal index (%d) in FSM passed to IsRacerBraking function", SOURCE, 719, record);
    if (g_aiRecords[record].m_unk0x8c != 100.0f)
        return 1;
    return 0;
}

// FUNCTION: SPEL 0x00401ad0
void SteerTo(int record, Vector3 position)
{
    int object;
    if (record < AI_RECORD_COUNT)
        object = g_aiRecords[record].m_object;
    else
        FatalError("%s:%d Illegal entry %d in FSM table", SOURCE, 871, record);
    if (g_objectTypes[g_objects[object].m_type].m_angle >= 4096.0f)
        g_objectTypes[g_objects[object].m_type].m_angle -= 4096.0f;
    if (g_objectTypes[g_objects[object].m_type].m_angle < 0.0f)
        g_objectTypes[g_objects[object].m_type].m_angle += 4096.0f;
    int angle = GetAngleTo(object, position);
    float steer;
    if (angle > 200)
        steer = 100.0f;
    else if (angle < -200)
        steer = -100.0f;
    else
        steer = angle * 0.5f;
    g_aiRecords[record].m_steer = steer;
}

// FUNCTION: SPEL 0x00401c10
void DriveTo(int record, int path, Vector3 position)
{
    ControlSpeed(record, path);
    SteerTo(record, position);
}
