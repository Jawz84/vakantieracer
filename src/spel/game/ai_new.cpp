// The opponents and the police cars. Original file: RED\Game\prog\ai_new.cpp. The names are ours.
// The start-up functions of this file (0x00409e80) and of ai_nwtrf.cpp (0x0040b080) mark where its
// functions begin and end. docs/reference/ai.md describes the triggers.
#include <iostream>

// GLOBAL: SPEL 0x005158b5
// _Ios_init

// GLOBAL: SPEL 0x005158b4
// _Wios_init

#include "../engine/object.h"
#include "../engine/waypoint.h"
#include "ai.h"
#include "ai_main.h"
#include "plr_car.h"
#include "plr_main.h"
#include "settings.h"

int GetWaypointPosition(int waypoint, Vector3* position); // 0x00414000

// The conditions of the rules. All but HasCaughtTarget lie in ai_cfun.cpp.
int Always(int record);
int GetWantedBehavior(int record);
int HasCaughtTarget(int record); // 0x004055c0
int IsFarFromPlayer(int record);
int IsFarFromTarget(int record);
int IsHoldOver(int record);
int IsLoose(int record);
int IsPastTarget(int record);
int IsStuck(int record);
int IsStuckWhileTargetDrives(int record);
int IsTacticDone(int record);
int KeepsBehavior(int record);

int SetOpponentRule(int index, int from, int to, int value, int (*condition)(int record)); // 0x00406190
int SetCopRule(int index, int from, int to, int value, int (*condition)(int record));      // 0x004061d0

void StartChase(int cop, int object);                                   // 0x004062a0
void FindLastTriggers(int object, int* speedTrigger, int* laneTrigger); // 0x00409780
void StopOpponentTimer(int object);                                     // 0x0041d5e0

// GLOBAL: SPEL 0x005166c8
int g_opponentCount;

// Whether a point lies behind a car, seen along the road.
// FUNCTION: SPEL 0x00409f80
int IsBehind(int object, Vector3 position)
{
    int waypoint = g_objects[object].m_waypoint;
    int next;
    if ((next = g_waypoints[waypoint].m_unk0x14) < 0 && (next = g_waypoints[waypoint].m_unk0x1c) < 0 &&
        (next = g_waypoints[waypoint].m_unk0x18) < 0 && (next = g_waypoints[waypoint].m_behind) < 0)
    {
        int bearing = GetBearing(object, position);
        return bearing >= 1024 && bearing < 3072;
    }
    Vector3 direction, point;
    GetWaypointPosition(next, &point);
    direction.x = point.x;
    direction.z = point.z;
    GetWaypointPosition(waypoint, &point);
    direction.x -= point.x;
    direction.z -= point.z;
    float x = position.x - g_objectTypes[g_objects[object].m_type].m_position.x;
    float z = position.z - g_objectTypes[g_objects[object].m_type].m_position.z;
    float length = sqrtf(x * x + z * z);
    float dot = x * direction.x + z * direction.z;
    return dot / (length + sqrtf(direction.x * direction.x + direction.z * direction.z)) < 0.0f;
}

// The bits 0x80 and 0x100 of m_character make an opponent better in the second and the last lap.
// FUNCTION: SPEL 0x0040a0e0
void HandleRacerTrigger(int record, int trigger)
{
    int object = g_aiRecords[record].m_object;
    switch (trigger)
    {
    case 14:
        if (g_stages[g_stage].m_isCity == 0)
        {
            g_racers[record].m_isFinished = 1;
            StopOpponentTimer(object);
            g_aiRecords[record].m_state = 9;
            return;
        }
        if (g_aiRecords[record].m_lapTrigger == 15 && g_aiRecords[record].m_previousChunk < g_objects[object].m_chunk)
        {
            g_aiRecords[record].m_lapCount++;
            g_aiRecords[record].m_lapTrigger = 14;
            if (g_aiRecords[record].m_lapCount >= g_lapCount)
            {
                g_racers[record].m_isFinished = 1;
                StopOpponentTimer(g_aiRecords[record].m_object);
                g_aiRecords[record].m_state = 9;
            }
            if (g_aiRecords[record].m_lapCount == 1 && g_aiRecords[record].m_character & 0x80)
                g_aiRecords[record].m_skill += 3.0f;
            if (g_aiRecords[record].m_lapCount == g_lapCount - 1 && g_aiRecords[record].m_character & 0x100)
                g_aiRecords[record].m_skill += 3.0f;
            return;
        }
        g_aiRecords[record].m_lapTrigger = 14;
        break;
    case 15:
        g_aiRecords[record].m_lapTrigger = 15;
        break;
    case 4:
        g_aiRecords[record].m_maxSpeed = g_maxSpeeds[0];
        break;
    case 5:
        g_aiRecords[record].m_maxSpeed = g_maxSpeeds[1];
        break;
    case 6:
        g_aiRecords[record].m_maxSpeed = g_maxSpeeds[2];
        break;
    case 8:
        g_aiRecords[record].m_maxSpeed = g_maxSpeeds[3];
        break;
    }
}

// A police car stops at the finish of a motorway.
// FUNCTION: SPEL 0x0040a2b0
void HandleCopTrigger(int record, int trigger)
{
    if (trigger >= 14 && trigger <= 15 && !g_stages[g_stage].m_isCity)
        g_aiRecords[record].m_state = 9;
}

// FUNCTION: SPEL 0x0040a2f0
void CheckRacerTriggers(int record)
{
    int chunk = g_objects[g_aiRecords[record].m_object].m_chunk;
    for (int i = 0; i < 2; i++)
        HandleRacerTrigger(record, g_chunks[chunk].m_triggers[i]);
    HandleRacerTrigger(record, g_waypoints[g_objects[g_aiRecords[record].m_object].m_waypoint].m_type);
}

// FUNCTION: SPEL 0x0040a390
void CheckCopTriggers(int record)
{
    if (g_gameState == 3 || g_gameState == 6)
        SetSiren(g_aiRecords[record].m_object, 0);
    int chunk = g_objects[g_aiRecords[record].m_object].m_chunk;
    for (int i = 0; i < 2; i++)
        HandleCopTrigger(record, g_chunks[chunk].m_triggers[i]);
    HandleCopTrigger(record, g_waypoints[g_objects[g_aiRecords[record].m_object].m_waypoint].m_type);
}

// How many cars have this place in the race, less one.
// FUNCTION: SPEL 0x0040a610
int CountSharedPosition(int position)
{
    int count = 0;
    for (int i = 0; i < g_opponentCount; i++)
        if (position == g_racers[i].m_position)
            count++;
    if (position == g_playerPosition)
        count++;
    if (count <= 1)
        return 0;
    return count - 1;
}

// The opponent one place behind the player, or -1.
// FUNCTION: SPEL 0x0040a980
int GetObjectBehindPlayer()
{
    int i;
    for (i = 0; g_racers[i].m_position != g_playerPosition + 1 && i < g_opponentCount; i++)
        ;
    if (i != g_opponentCount)
        return g_aiRecords[i].m_object;
    return -1;
}

// The places of the opponents.
// FUNCTION: SPEL 0x0040a9d0
void RankRacers()
{
    for (int i = 0; i < g_opponentCount; i++)
    {
        if (!g_racers[i].m_isFinished)
        {
            Vector3 place;
            int position = 0;
            int own = g_aiStates[g_objects[g_racers[i].m_object].m_ai].m_chunksDriven;
            if (g_playerChunksDriven > own)
                position = 1;
            else if (g_playerChunksDriven == own)
            {
                place.x = g_objectTypes[g_objects[g_playerObject].m_type].m_position.x;
                place.z = g_objectTypes[g_objects[g_playerObject].m_type].m_position.z;
                if (!IsBehind(g_aiRecords[i].m_object, place))
                    position = 1;
            }
            for (int j = 0; j < g_opponentCount; j++)
                if (j != i)
                {
                    int other = g_aiStates[g_objects[g_racers[j].m_object].m_ai].m_chunksDriven;
                    int own = g_aiStates[g_objects[g_racers[i].m_object].m_ai].m_chunksDriven;
                    if (other > own)
                        position++;
                    else if (other == own)
                    {
                        place.x = g_objectTypes[g_objects[g_aiRecords[j].m_object].m_type].m_position.x;
                        place.z = g_objectTypes[g_objects[g_aiRecords[j].m_object].m_type].m_position.z;
                        if (!IsBehind(g_aiRecords[i].m_object, place))
                            position++;
                    }
                }
            g_racers[i].m_position = position;
        }
    }
}

// A police car starts to chase an opponent or the player who drives too fast, two chunks behind it.
// FUNCTION: SPEL 0x0040abe0
void FindSpeeder(int object)
{
    int speedTrigger, laneTrigger, i;
    int chunk = g_objects[object].m_chunk - 2;
    if (chunk < 0)
        chunk += g_chunkCount;
    for (i = OPPONENT_COUNT; i < AI_RECORD_COUNT; i++)
        if (g_aiRecords[i].m_object == object)
            return;
    for (i = 0; i < g_opponentCount; i++)
        if (chunk == g_objects[g_aiRecords[i].m_object].m_chunk &&
            g_aiRecords[i].m_maxSpeed <= g_objects[g_aiRecords[i].m_object].m_speed)
        {
            StartChase(object, g_aiRecords[i].m_object);
            return;
        }
    if (chunk == g_playerChunk)
    {
        FindLastTriggers(object, &speedTrigger, &laneTrigger);
        if (speedTrigger == 0)
            return;
        switch (speedTrigger)
        {
        case 4:
            if (g_objects[g_playerObject].m_speed > g_maxSpeeds[0])
                StartChase(object, g_playerObject);
            break;
        case 5:
            if (g_objects[g_playerObject].m_speed > g_maxSpeeds[1])
                StartChase(object, g_playerObject);
            break;
        case 6:
            if (g_objects[g_playerObject].m_speed > g_maxSpeeds[2])
                StartChase(object, g_playerObject);
            break;
        case 8:
            if (g_objects[g_playerObject].m_speed > g_maxSpeeds[3])
                StartChase(object, g_playerObject);
            break;
        }
    }
}

// When an opponent goes from one state to another.
// FUNCTION: SPEL 0x0040add0
void SetOpponentRules()
{
    SetOpponentRule(0, 0, 10, 1, IsStuck);
    SetOpponentRule(1, 10, 0, 1, IsLoose);
    SetOpponentRule(2, 0, 20, 1, GetWantedBehavior);
    SetOpponentRule(3, 20, 0, 0, KeepsBehavior);
    SetOpponentRule(4, 0, 21, 2, GetWantedBehavior);
    SetOpponentRule(5, 21, 0, 0, KeepsBehavior);
    SetOpponentRule(6, 0, 22, 3, GetWantedBehavior);
    SetOpponentRule(7, 22, 0, 0, KeepsBehavior);
    SetOpponentRule(8, 0, 23, 4, GetWantedBehavior);
    SetOpponentRule(9, 23, 0, 0, KeepsBehavior);
    SetOpponentRule(10, 7, 0, 1, IsHoldOver);
}

// The same for the police cars.
// FUNCTION: SPEL 0x0040aea0
void SetCopRules()
{
    SetCopRule(0, 24, 10, 1, IsStuckWhileTargetDrives);
    SetCopRule(1, 10, 24, 1, IsLoose);
    SetCopRule(2, 24, 18, 1, IsPastTarget);
    SetCopRule(3, 18, 24, 0, IsPastTarget);
    SetCopRule(4, 24, 15, 1, IsTacticDone);
    SetCopRule(5, 25, 8, 1, IsFarFromPlayer);
    SetCopRule(6, 24, 5, 1, HasCaughtTarget);
    SetCopRule(7, 5, 6, 1, Always);
    SetCopRule(8, 6, 25, 1, IsHoldOver);
    SetCopRule(9, 26, 5, 1, HasCaughtTarget);
    SetCopRule(10, 24, 15, 1, IsFarFromTarget);
    SetCopRule(11, 15, 25, 1, Always);
}

// The opponent's record in g_aiRecords, or -1.
// FUNCTION: SPEL 0x0040b040
int FindOpponent(int object)
{
    int i;
    for (i = 0; g_aiRecords[i].m_object != object && i < g_opponentCount; i++)
        ;
    if (i == g_opponentCount)
        return -1;
    return i;
}
