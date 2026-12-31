// The opponents in the race. Original file: RED\Game\prog\ai_racer.cpp. The functions before
// 0x0040f9e0 come after its start-up functions, so they belong to it too.
// The names are ours. docs/reference/ai.md describes the states of an opponent.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include <iostream>

// GLOBAL: SPEL 0x005168a9
// _Ios_init

// GLOBAL: SPEL 0x005168a8
// _Wios_init

#include <stdlib.h>

#include "../dxdraw/inifile.h"
#include "../dxdraw/initlib.h"
#include "../engine/object.h"
#include "../engine/timing.h"
#include "../engine/waypoint.h"
#include "ai.h"
#include "ai_path.h"
#include "plr_car.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\ai_racer.cpp"

void DriveTo(int record, int path, Vector3 position); // 0x00401c10
int GetWaypointLink(int waypoint, int link);          // 0x004146e0
int GetLaneTowardTarget(int record);                  // 0x00414a20
void RollCar(int object);                             // 0x00416a00
void PitchCar(int object);                            // 0x00416b10
void PutOnGround(int object);                         // 0x00416d50

// It lies among the data of car_phys.cpp and what follows it, so the file is a guess.
// GLOBAL: SPEL 0x004f3e10
Racer g_racers[OPPONENT_COUNT] = {
    {3, 0, 1, -1}, {3, 0, 2, -1}, {3, 0, 3, -1}, {3, 0, 4, -1}, {3, 0, 5, -1}, {3, 0, 6, -1}};

// GLOBAL: SPEL 0x005168ac
int g_pastPlaces[OPPONENT_COUNT + 1][20];

// F11 freezes the opponents, and so does one of the bonuses.
// GLOBAL: SPEL 0x00516adc
bool g_isFrozenByKey = false;

// GLOBAL: SPEL 0x00516add
bool g_isFreezeWanted = false;

// GLOBAL: SPEL 0x00516ade
bool g_isFrozen = false;

// FUNCTION: SPEL 0x0040f9c0
void SetFreezeWanted(bool isFreezeWanted)
{
    g_isFreezeWanted = isFreezeWanted;
}

// FUNCTION: SPEL 0x0040f9d0
bool AreRacersFrozen()
{
    return g_isFrozen;
}

// Reads the wanted place for each tenth of the race. The file counts from 1.
// FUNCTION: SPEL 0x0040fe50
void ReadTargetPositions(int record, int argument)
{
    for (int i = 0; i < 10; i++)
        g_aiRecords[record].m_targetPositions[i] = get_ini_argument_value(argument + i) - 1;
}

// FUNCTION: SPEL 0x00410250
void DriveRacer(int record)
{
    g_aiRecords[record].m_lanePreference = 0;
    int path = ChoosePath(record);
    DriveTo(record, path, g_waypoints[g_pathOptions[path].m_waypoint].m_position);
    DriveAiCar(record);
    g_aiRecords[record].m_stateTime += g_timing.GetUnk0x0c();
}

// Gets a car that is stuck free: it brakes, and steers in a random direction after 2 seconds.
// FUNCTION: SPEL 0x004102d0
void GetUnstuck(int record)
{
    int object = g_aiRecords[record].m_object;
    if (g_aiRecords[record].m_stateTime >= 2.0f)
    {
        g_aiRecords[record].m_unk0x8c = 0.0f;
        g_aiRecords[record].m_steer = (float)(50 - rand() % 100);
        g_aiRecords[record].m_unk0x60 = 0.0f;
        g_aiRecords[record].m_stateTime = -3.0f;
    }
    else
    {
        g_aiRecords[record].m_unk0x90 += g_timing.GetUnk0x0c() * 100.0f;
        if (g_aiRecords[record].m_unk0x90 > 100.0f)
            g_aiRecords[record].m_unk0x90 = 100.0f;
        if (g_objects[object].m_speed < 2.0f)
            g_aiRecords[record].m_unk0x60 += g_timing.GetUnk0x0c();
    }
    DriveAiCar(record);
}

// Drives to the lane of the player. The next one is the same for another state.
// FUNCTION: SPEL 0x004103c0
void IrritatePlayer(int record)
{
    g_aiRecords[record].m_target = g_playerObject;
    g_aiRecords[record].m_lanePreference = GetLaneTowardTarget(record);
    int path = ChoosePath(record);
    DriveTo(record, path, g_waypoints[g_pathOptions[path].m_waypoint].m_position);
    DriveAiCar(record);
    g_aiRecords[record].m_stateTime += g_timing.GetUnk0x0c();
}

// FUNCTION: SPEL 0x00410450
void AttackPlayer(int record)
{
    g_aiRecords[record].m_target = g_playerObject;
    g_aiRecords[record].m_lanePreference = GetLaneTowardTarget(record);
    int path = ChoosePath(record);
    DriveTo(record, path, g_waypoints[g_pathOptions[path].m_waypoint].m_position);
    DriveAiCar(record);
    g_aiRecords[record].m_stateTime += g_timing.GetUnk0x0c();
}

// How far beside its path a car drives that pushes: further to the lane next to it as time goes on.
// FUNCTION: SPEL 0x004104e0
Vector3 GetPushOffset(int record, int waypoint)
{
    Vector3 offset(0.0f, 0.0f, 0.0f);
    int next;
    if (g_aiRecords[record].m_state == 22)
        next = GetWaypointLink(waypoint, 6);
    else
        next = GetWaypointLink(waypoint, 7);
    if (next == -1)
        return offset;
    Vector3 position = g_waypoints[waypoint].m_position;
    Vector3 other = g_waypoints[next].m_position;
    Vector3 way = other - position;
    float part = g_aiRecords[record].m_unk0x58 * 0.4f;
    offset.x = way.x * part;
    offset.z = way.z * part;
    return offset;
}

// FUNCTION: SPEL 0x004105f0
void PushPlayer(int record)
{
    int path = ChoosePath(record);
    Vector3 position = g_waypoints[g_pathOptions[path].m_waypoint].m_position;
    position += GetPushOffset(record, g_pathOptions[path].m_waypoint);
    DriveTo(record, path, position);
    DriveAiCar(record);
    g_aiRecords[record].m_stateTime += g_timing.GetUnk0x0c();
    g_aiRecords[record].m_unk0x58 += g_timing.GetUnk0x0c();
}

// The object at a place in the race.
// FUNCTION: SPEL 0x004106c0
int GetObjectAtPosition(int position)
{
    if (position < 0 || position > g_opponentCount)
        FatalError("(%s):%d Illegal position given (%d)", SOURCE, 859, position);
    if (g_playerPosition == position)
        return g_playerObject;
    int i;
    for (i = 0; g_racers[i].m_position != position && i < g_opponentCount; i++)
        ;
    if (i == g_opponentCount)
        return g_playerObject;
    return g_aiRecords[i].m_object;
}

// Stands still before the start.
// FUNCTION: SPEL 0x00410930
void WaitForStart(int record)
{
    g_aiRecords[record].m_unk0x8c = 0.0f;
    g_aiRecords[record].m_unk0x90 = 0.0f;
    g_objects[g_aiRecords[record].m_object].m_speed = 0.0f;
    g_objects[g_aiRecords[record].m_object].m_sideSpeed = 0.0f;
    g_objects[g_aiRecords[record].m_object].m_turnSpeed = 0.0f;
    PutOnGround(g_aiRecords[record].m_object);
    PitchCar(g_aiRecords[record].m_object);
    RollCar(g_aiRecords[record].m_object);
}
