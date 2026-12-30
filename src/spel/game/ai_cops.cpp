// The police cars. Original file: RED\Game\prog\ai_cops.cpp. The functions before 0x004034a0 come
// after its start-up functions, so they belong to it too.
// The names are ours. docs/reference/cops.md describes the tactics and their steps.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include <iostream>

// GLOBAL: SPEL 0x00513e79
// _Ios_init

// GLOBAL: SPEL 0x00513e78
// _Wios_init

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>

#include "../dxdraw/inifile.h"
#include "../dxdraw/initlib.h"
#include "../engine/animsys.h"
#include "../engine/ifc_main.h"
#include "../engine/mesh_list.h"
#include "../engine/object.h"
#include "../engine/timing.h"
#include "../engine/waypoint.h"
#include "ai.h"
#include "ai_path.h"
#include "ai_radio.h"
#include "events.h"
#include "gm_config.h"
#include "plr_car.h"
#include "settings.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\ai_cops.cpp"

const int COP_TYPE_COUNT = 3;
const int COP_NAME_COUNT = 20;
const int TACTIC_COUNT = 30;
const int STEP_COUNT = 20; // of a tactic
const int TACTIC_CHOICE_COUNT = 10;

// The steps of a tactic, by their names in COPS.INI.
enum TacticStepCode
{
    STEP_BESIDE,
    STEP_SIGN,
    STEP_INTO,
    STEP_MEGAPHONE,
    STEP_HANDBRAKE,
    STEP_FRONT,
    STEP_ROAD_BLOCK,
    STEP_PUSHING,
    STEP_STATUS
};

// GLOBAL: SPEL 0x004f0bb8
int g_copNameCount = -1;

// The tactics that each type of police car chooses from on this track.
// GLOBAL: SPEL 0x005129c8
int g_ownTactics[COP_TYPE_COUNT][TACTIC_CHOICE_COUNT] = {0};

// GLOBAL: SPEL 0x00512a40
TacticStep g_tacticSteps[TACTIC_COUNT][STEP_COUNT];

// The mesh of each type of police car.
// GLOBAL: SPEL 0x00513d00
int g_copMeshes[COP_TYPE_COUNT] = {0};

// For a type without tactics of its own.
// GLOBAL: SPEL 0x00513d0c
int g_defaultTactics[TACTIC_CHOICE_COUNT] = {0};

// GLOBAL: SPEL 0x00513d38
std::string g_copNames[COP_NAME_COUNT];

// GLOBAL: SPEL 0x00513e84
int g_ownTacticCounts[COP_TYPE_COUNT] = {0};

// GLOBAL: SPEL 0x00513e94
int g_defaultTacticCount = 0;

void DriveTo(int record, int path, Vector3 position);  // 0x00401c10
void HandleAiObject(int record);                       // 0x0040a450
void FindSpeeder(int object);                          // 0x0040abe0
Vector3 GetPushOffset(int record, int waypoint);       // 0x004104e0
int GetLane(int chunk, int waypoint);                  // 0x004140e0
int GetLaneTowardTarget(int record);                   // 0x00414a20
bool IsChunkOccupied(int chunk);                       // 0x00414aa0
void StopCar(int object);                              // 0x00417aa0
void SteerWhileSliding(int record);                    // 0x00418150
int CollideCop(int object);                            // 0x0041c9b0
void TurnWheels(int object, int on);                   // 0x00424660
bool IsCopName(const char* name);                      // 0x00403ca0

inline MeshList& GetMeshList(int index)
{
    return g_meshLists[index];
}

inline int GetItemMesh(int item)
{
    return g_meshItems[item].m_mesh;
}

void PlaceSpareCops(int chunk); // 0x00404a90
void ApplyRules(int record);    // 0x004060a0

void StepMegaphone(int record); // 0x004048e0

// The police car that chases an object, or -1.
// FUNCTION: SPEL 0x00403320
int FindChasingCop(int target)
{
    for (int i = OPPONENT_COUNT; i < AI_RECORD_COUNT; i++)
        if (g_aiRecords[i].m_object != -1 && g_aiRecords[i].m_target == target)
            return g_aiRecords[i].m_object;
    return -1;
}

// FUNCTION: SPEL 0x00403360
TacticStep::TacticStep()
{
    m_code = -1;
    m_value = 0;
}

// Moves a police car: runs its state, or lets it roll to a stop while the racers are frozen.
// FUNCTION: SPEL 0x00403370
int UpdateCop(int object)
{
    int record = FindAiRecord(object);
    g_objects[object].m_unk0x18 |= 2;
    g_objects[object].m_handler = CollideCop;
    if (FindAiRecord(object) == -1)
    {
        if (!g_isFrozenByKey)
        {
            FindSpeeder(object);
            StopCar(object);
            TurnWheels(object, 0);
        }
    }
    else if (!g_isFrozenByKey)
    {
        ApplyRules(record);
        HandleAiObject(record);
        if (g_aiRecords[record].m_state != 25)
            TurnWheels(object, 1);
        else
            TurnWheels(object, 0);
    }
    if (g_isFrozenByKey == 1)
    {
        g_objects[object].SlowDown(5.0f);
        g_objects[object].SlowSideways(5.0f);
        g_objects[object].SlowTurn(5.0f);
    }
    return 0;
}

// FUNCTION: SPEL 0x004034a0
int GetStepCode(const char* name)
{
    if (strcmp("BESIDE", name) == 0)
        return STEP_BESIDE;
    if (strcmp("SIGN", name) == 0)
        return STEP_SIGN;
    if (strcmp("INTO", name) == 0)
        return STEP_INTO;
    if (strcmp("ROAD_BLOCK", name) == 0)
        return STEP_ROAD_BLOCK;
    if (strcmp("FRONT", name) == 0)
        return STEP_FRONT;
    if (strcmp("MEGAPHONE", name) == 0)
        return STEP_MEGAPHONE;
    if (strcmp("HANDBRAKE", name) == 0)
        return STEP_HANDBRAKE;
    if (strcmp("PUSHING", name) == 0)
        return STEP_PUSHING;
    if (strcmp("STATUS", name) == 0)
        return STEP_STATUS;
    FatalError("%s:%d Unrecognized state %s\n", SOURCE, 289, name);
    return -1;
}

// Finds the types of police cars among the traffic of the car configuration. The first string is
// not used.
// FUNCTION: SPEL 0x00403710
void InitCops()
{
    std::string unused;
    int type = 0;
    char key[4];
    char mesh[32];
    char name[32];
    char line[256];

    for (int i = 0; i < COP_TYPE_COUNT; i++)
        g_copMeshes[i] = -1;
    set_ini_filename(g_configFiles.Find("Car Configurations")->c_str());
    int count = read_ini_value_setting("TRAFFIC", "COUNT");
    for (int car = 0; car < count; car++)
    {
        set_ini_filename(g_configFiles.Find("Car Configurations")->c_str());
        sprintf(key, "%d", car);
        read_ini_string_setting("TRAFFIC", key, line, 255);
        if (get_ini_arguments_online(line, 0) != 7)
            FatalError("%s:%d Not enough parameters in %s", SOURCE, 344,
                       g_configFiles.Find("Car Configurations")->c_str());
        get_ini_argument_string(0, name, 31);
        if (IsCopName(name))
        {
            get_ini_argument_string(1, mesh, 31);
            g_copMeshes[type++] = GetItemMesh(GetMeshList(g_animSystem.Find(mesh)).m_items[0]);
            if (type > COP_TYPE_COUNT)
                FatalError("Too many cop types defined\n");
        }
    }
}

// The type of a police car, or -1.
// FUNCTION: SPEL 0x00403910
int GetCopType(int object)
{
    int mesh = g_objects[object].GetMesh();
    for (int i = 0; i < COP_TYPE_COUNT; i++)
        if (mesh == g_copMeshes[i])
            return i;
    return -1;
}

inline TacticStep* PickDefaultTactic()
{
    int choice = rand() % g_defaultTacticCount;
    return g_tacticSteps[g_defaultTactics[choice]];
}

// Three times out of four a tactic of its own type, if it has any.
// FUNCTION: SPEL 0x00403950
TacticStep* PickTactic(int object)
{
    int type = GetCopType(object);
    if (type == -1)
    {
        if (g_defaultTacticCount == 0)
            FatalError("%s:%d There are no default cop tactics", SOURCE, 440);
        return PickDefaultTactic();
    }
    if (g_ownTacticCounts[type] == 0)
    {
        if (g_defaultTacticCount == 0)
            FatalError("%s:%d Cop type %d has no tactics and there are no default tactics", SOURCE, 458, type);
        return PickDefaultTactic();
    }
    if (rand() % 100 >= 75 && g_defaultTacticCount != 0)
        return PickDefaultTactic();
    int tactic = g_ownTactics[type][rand() % g_ownTacticCounts[type]];
    Log("Assigning %d %d\n", type, tactic);
    // Wrong in the original: this is a step of the tactic with the number of the type.
    return &g_tacticSteps[type][tactic];
}

// Whether a car of the car configuration is a police car.
// FUNCTION: SPEL 0x00403ca0
bool IsCopName(const char* name)
{
    if (g_copNameCount == -1)
        FatalError("%s (%d) Cop names not initted yet!", SOURCE, 557);
    for (int i = 0; i < g_copNameCount; i++)
        if (g_copNames[i] == name)
            return true;
    return false;
}

// The messages show the name of a file that the original never fills in.
// FUNCTION: SPEL 0x00403d40
void ReadCopNames()
{
    char key[32];
    char file[32];
    char line[256];

    g_configFiles.Register("COPS.INI", "AI Cop Settings");
    set_ini_filename(g_configFiles.Find("AI Cop Settings")->c_str());
    g_copNameCount = read_ini_value_setting("COP NAMES", "COUNT");
    if (g_copNameCount < 0 || g_copNameCount >= COP_NAME_COUNT)
        FatalError("%s (%d) Too many entries (%d of %d) for cop names in file %s", SOURCE, 586, g_copNameCount,
                   COP_NAME_COUNT, file);
    for (int i = 0; i < g_copNameCount; i++)
    {
        sprintf(key, "%d", i);
        read_ini_string_setting("COP NAMES", key, line, 255);
        if (strlen(line) == 0)
            FatalError("%s (%d) Cannot find copName entry for cop %d in file %s", SOURCE, 596, i, file);
        g_copNames[i] = line;
    }
}

// The distance from chunk b to chunk a, also when the start line lies between them.
// FUNCTION: SPEL 0x00404280
int GetChunkDifference(int a, int b)
{
    int difference = a - b;
    int count = g_chunkCount;
    int half = count / 2;
    if (fabs(difference) > half)
    {
        if (a < half && b > half)
            difference = count - b + a;
        else if (a > half && b < half)
            difference = a - count - b;
    }
    return difference;
}

// Drives after the target and does not go faster than it.
// FUNCTION: SPEL 0x004042f0
void FollowTarget(int record)
{
    int path = ChoosePath(record);
    int waypoint = g_pathOptions[path].m_waypoint;
    Vector3 position = g_waypoints[waypoint].m_position;
    if (g_aiRecords[record].m_tactic[g_aiRecords[record].m_step].m_code == STEP_PUSHING)
        position += GetPushOffset(record, waypoint);
    DriveTo(record, path, position);
    if (g_objects[g_aiRecords[record].m_target].m_speed < g_objects[g_aiRecords[record].m_object].m_speed)
    {
        g_aiRecords[record].m_unk0x8c = 0.0f;
        g_aiRecords[record].m_unk0x90 += g_timing.GetUnk0x0c() * 400.0f;
        if (g_aiRecords[record].m_unk0x90 > 100.0f)
            g_aiRecords[record].m_unk0x90 = 100.0f;
    }
    DriveAiCar(record);
    g_aiRecords[record].m_stateTime += g_timing.GetUnk0x0c();
}

// Drives faster than the target, the more so the further the police car is behind.
// FUNCTION: SPEL 0x00404440
void CatchUpWithTarget(int record)
{
    int object = g_aiRecords[record].m_object;
    int target = g_aiRecords[record].m_target;
    int path = ChoosePath(record);
    DriveTo(record, path, g_waypoints[g_pathOptions[path].m_waypoint].m_position);
    g_aiRecords[record].m_unk0x94 = 0;
    if (g_aiRecords[record].m_tactic[g_aiRecords[record].m_step].m_code != STEP_ROAD_BLOCK &&
        g_aiRecords[record].m_tactic[g_aiRecords[record].m_step].m_code != STEP_HANDBRAKE)
    {
        int difference = GetChunkDifference(g_objects[object].m_chunk, g_objects[target].m_chunk);
        float extraSpeed = difference * -3.0f;
        extraSpeed += 5.0f;
        if (extraSpeed < 0.0f)
            extraSpeed = 0.0f;
        if (extraSpeed + g_objects[target].m_speed < g_objects[object].m_speed)
        {
            g_aiRecords[record].m_unk0x8c = 0.0f;
            g_aiRecords[record].m_unk0x90 += g_timing.GetUnk0x0c() * 400.0f;
            if (g_aiRecords[record].m_unk0x90 > 100.0f)
                g_aiRecords[record].m_unk0x90 = 100.0f;
        }
    }
    DriveAiCar(record);
    g_aiRecords[record].m_stateTime += g_timing.GetUnk0x0c();
}

// Drives slower than the target.
// FUNCTION: SPEL 0x004045b0
void HoldBack(int record)
{
    int path = ChoosePath(record);
    DriveTo(record, path, g_waypoints[g_pathOptions[path].m_waypoint].m_position);
    if (g_objects[g_aiRecords[record].m_target].m_speed - 5.0f <
        g_objects[g_aiRecords[record].m_object].m_speed)
    {
        g_aiRecords[record].m_unk0x8c = 0.0f;
        g_aiRecords[record].m_unk0x90 += g_timing.GetUnk0x0c() * 400.0f;
        if (g_aiRecords[record].m_unk0x90 > 100.0f)
            g_aiRecords[record].m_unk0x90 = 100.0f;
    }
    DriveAiCar(record);
    g_aiRecords[record].m_stateTime += g_timing.GetUnk0x0c();
}

// The step FRONT: drives one chunk ahead of the target.
// FUNCTION: SPEL 0x004046a0
void StepFront(int record)
{
    int chunk = g_objects[g_aiRecords[record].m_object].m_chunk;
    int targetChunk = g_objects[g_aiRecords[record].m_target].m_chunk;
    if (GetChunkDifference(chunk, targetChunk) <= 0)
    {
        g_aiRecords[record].m_lanePreference = 0;
        CatchUpWithTarget(record);
    }
    else if (GetChunkDifference(chunk, targetChunk) >= 2)
    {
        g_aiRecords[record].m_lanePreference = GetLaneTowardTarget(record);
        HoldBack(record);
    }
    else
    {
        g_aiRecords[record].m_lanePreference = GetLaneTowardTarget(record);
        FollowTarget(record);
        g_aiRecords[record].m_unk0x0c += g_timing.GetUnk0x0c();
    }
}

// The step BESIDE: drives next to the target.
// FUNCTION: SPEL 0x00404760
void StepBeside(int record)
{
    int object = g_aiRecords[record].m_object;
    int target = g_aiRecords[record].m_target;
    int difference = GetChunkDifference(g_objects[object].m_chunk, g_objects[target].m_chunk);
    if (fabs(difference) < 1)
    {
        int bearing = GetBearing(object, g_objectTypes[g_objects[target].m_type].m_position);
        if ((bearing > 768 && bearing < 1280) || (bearing > 2816 && bearing < 3328))
        {
            FollowTarget(record);
            g_aiRecords[record].m_lanePreference = GetLaneTowardTarget(record);
            if (g_aiRecords[record].m_lanePreference == 1)
                g_aiRecords[record].m_lanePreference = 2;
            else if (g_aiRecords[record].m_lanePreference == 2)
                g_aiRecords[record].m_lanePreference = 1;
            g_aiRecords[record].m_unk0x0c += g_timing.GetUnk0x0c();
            return;
        }
    }
    if (difference > 0)
    {
        g_aiRecords[record].m_lanePreference = 0;
        HoldBack(record);
    }
    else
    {
        g_aiRecords[record].m_lanePreference = 0;
        CatchUpWithTarget(record);
    }
}

// The step SIGN.
// FUNCTION: SPEL 0x004048a0
void StepSign(int record)
{
    g_aiRecords[record].m_lanePreference = GetLaneTowardTarget(record);
    FollowTarget(record);
    g_aiRecords[record].m_unk0x0c += g_timing.GetUnk0x0c();
}

// The step STATUS.
// FUNCTION: SPEL 0x00404940
void StepStatus(int record)
{
    g_aiRecords[record].m_lanePreference = 0;
    FollowTarget(record);
    g_aiRecords[record].m_unk0x0c += g_timing.GetUnk0x0c();
}

// The step INTO: drives into the side of the target.
// FUNCTION: SPEL 0x00404980
void StepInto(int record)
{
    int object = g_aiRecords[record].m_object;
    int target = g_aiRecords[record].m_target;
    if (g_objects[object].m_chunk == g_objects[target].m_chunk)
    {
        int bearing = GetBearing(object, g_objectTypes[g_objects[target].m_type].m_position);
        if ((bearing > 512 && bearing < 1536) || (bearing > 2560 && bearing < 3584))
        {
            g_aiRecords[record].m_lanePreference = GetLaneTowardTarget(record);
            FollowTarget(record);
            g_aiRecords[record].m_unk0x0c += g_timing.GetUnk0x0c();
            return;
        }
    }
    if (g_objects[object].m_chunk < g_objects[target].m_chunk)
    {
        g_aiRecords[record].m_lanePreference = 0;
        CatchUpWithTarget(record);
    }
    else
    {
        g_aiRecords[record].m_lanePreference = 0;
        HoldBack(record);
    }
}

// Finds an empty piece of road at least 50 chunks ahead, with two lanes or more after it.
// FUNCTION: SPEL 0x00404f20
void PlaceRoadBlock(int chunk)
{
    int next;
    chunk = WrapChunk(chunk + 50);
    while (IsChunkOccupied(chunk) || IsChunkOccupied(WrapChunk(chunk - 1)) ||
           IsChunkOccupied(next = WrapChunk(chunk + 1)) ||
           (g_isBritish == 1 ? g_chunks[next].m_laneCount : g_chunks[next].m_oppositeLaneCount) <= 1)
        chunk = WrapChunk(chunk + 1);
    PlaceSpareCops(chunk);
}

// The step ROAD_BLOCK: only for the player, and it takes no time.
// FUNCTION: SPEL 0x00404fc0
void StepRoadBlock(int record)
{
    if (g_aiRecords[record].m_target == g_playerObject)
        PlaceRoadBlock(g_objects[g_aiRecords[record].m_target].m_chunk);
    g_aiRecords[record].m_step++;
    if (g_aiRecords[record].m_tactic[g_aiRecords[record].m_step].m_code == -1)
        g_aiRecords[record].m_state = 25;
}

// The step HANDBRAKE: turns the car across the road, two chunks ahead of the target.
// FUNCTION: SPEL 0x00405030
void StepHandbrake(int record)
{
    int object = g_aiRecords[record].m_object;
    int target = g_aiRecords[record].m_target;
    int difference = GetChunkDifference(g_objects[object].m_chunk, g_objects[target].m_chunk);
    if (difference < 2 && g_aiRecords[record].m_unk0x94 == 0)
    {
        g_aiRecords[record].m_lanePreference = 0;
        CatchUpWithTarget(record);
        return;
    }
    int lane = GetLane(g_objects[object].m_chunk, g_objects[object].m_waypoint);
    int targetLane = GetLane(g_objects[target].m_chunk, g_objects[target].m_waypoint);
    if (lane != targetLane && g_aiRecords[record].m_unk0x94 != 1)
    {
        if (difference == 2)
        {
            g_aiRecords[record].m_lanePreference = GetLaneTowardTarget(record);
            FollowTarget(record);
        }
        else
        {
            g_aiRecords[record].m_lanePreference = GetLaneTowardTarget(record);
            HoldBack(record);
        }
    }
    else if (difference != 2 && g_aiRecords[record].m_unk0x94 != 1)
    {
        g_aiRecords[record].m_lanePreference = GetLaneTowardTarget(record);
        HoldBack(record);
    }
    else
    {
        g_aiRecords[record].m_unk0x94 = 1;
        g_aiRecords[record].m_steer = 100.0f;
        SteerWhileSliding(record);
        g_aiRecords[record].m_unk0x0c += g_timing.GetUnk0x0c();
    }
}

// The step PUSHING: drives next to the target and against it.
// FUNCTION: SPEL 0x00405170
void StepPushing(int record)
{
    int object = g_aiRecords[record].m_object;
    int target = g_aiRecords[record].m_target;
    int difference = GetChunkDifference(g_objects[object].m_chunk, g_objects[target].m_chunk);
    if (fabs(difference) < 2)
    {
        int bearing = GetBearing(object, g_objectTypes[g_objects[target].m_type].m_position);
        if ((bearing > 768 && bearing < 1280) || (bearing > 2816 && bearing < 3328))
        {
            FollowTarget(record);
            g_aiRecords[record].m_lanePreference = GetLaneTowardTarget(record);
            if (g_aiRecords[record].m_lanePreference == 1)
                g_aiRecords[record].m_lanePreference = 2;
            else if (g_aiRecords[record].m_lanePreference == 2)
                g_aiRecords[record].m_lanePreference = 1;
            g_aiRecords[record].m_unk0x0c += g_timing.GetUnk0x0c();
            g_aiRecords[record].m_unk0x58 += g_timing.GetUnk0x0c();
            return;
        }
    }
    if (difference > 0)
    {
        g_aiRecords[record].m_lanePreference = 0;
        HoldBack(record);
        g_aiRecords[record].m_unk0x58 = 0.0f;
    }
    else
    {
        g_aiRecords[record].m_lanePreference = 0;
        CatchUpWithTarget(record);
        g_aiRecords[record].m_unk0x58 = 0.0f;
    }
}

// The state of a police car that chases: runs the step of its tactic, and goes to the next one when
// the time is over. The last message gets the whole step, of which it prints the code.
// FUNCTION: SPEL 0x004052d0
void RunTactic(int record)
{
    if (record < 0 || record >= AI_RECORD_COUNT)
        FatalError("%s:%d Invalid entry in the FSM table %d", SOURCE, 1580, record);
    switch (g_aiRecords[record].m_tactic[g_aiRecords[record].m_step].m_code)
    {
    case STEP_FRONT:
        StepFront(record);
        break;
    case STEP_BESIDE:
        StepBeside(record);
        break;
    case STEP_SIGN:
        StepSign(record);
        break;
    case STEP_MEGAPHONE:
        StepMegaphone(record);
        break;
    case STEP_INTO:
        StepInto(record);
        break;
    case STEP_ROAD_BLOCK:
        StepRoadBlock(record);
        break;
    case STEP_HANDBRAKE:
        StepHandbrake(record);
        break;
    case STEP_PUSHING:
        StepPushing(record);
        break;
    case STEP_STATUS:
        StepStatus(record);
        break;
    default:
        FatalError("%s:%d Unknown tactic stage %d", SOURCE, 1614,
                   g_aiRecords[record].m_tactic[g_aiRecords[record].m_step]);
    }
    if (g_aiRecords[record].m_tactic[g_aiRecords[record].m_step].m_value < g_aiRecords[record].m_unk0x0c)
    {
        g_aiRecords[record].m_unk0x0c = 0.0f;
        g_aiRecords[record].m_step++;
        g_aiRecords[record].m_unk0x94 = 0;
    }
}

// The state of a police car that gave up: it says so on the radio and drives on.
// FUNCTION: SPEL 0x00405410
void GiveUp(int record)
{
    g_copRadio.Say(2, 0);
    DriveAiCar(record);
}

// The state after an arrest or a chase: the police car leaves, not faster than 16 m/s.
// FUNCTION: SPEL 0x00405430
void DriveOff(int record)
{
    int object = g_aiRecords[record].m_object;
    g_objects[object].m_unk0x5c = 0;
    int path = ChoosePath(record);
    DriveTo(record, path, g_waypoints[g_pathOptions[path].m_waypoint].m_position);
    g_aiRecords[record].m_unk0x94 = 0;
    if (g_objects[object].m_speed > 16.0f)
    {
        g_aiRecords[record].m_unk0x8c = 0.0f;
        g_aiRecords[record].m_unk0x90 += g_timing.GetUnk0x0c() * 200.0f;
        if (g_aiRecords[record].m_unk0x90 > 100.0f)
            g_aiRecords[record].m_unk0x90 = 100.0f;
    }
    DriveAiCar(record);
    g_aiRecords[record].m_stateTime += g_timing.GetUnk0x0c();
}

// The last state: the police car lets go of its record.
// FUNCTION: SPEL 0x00405520
void EndChase(int record)
{
    g_objects[g_aiRecords[record].m_object].m_unk0x58 = 0;
    if (g_aiRecords[record].m_target == g_playerObject)
    {
        g_unk0x0054d050 = 1.0f;
    }
    else
    {
        int racer = FindAiRecord(g_aiRecords[record].m_target);
        if (racer == -1)
            FatalError("%s:%d Target object is not a racer", SOURCE, 1746);
        g_aiRecords[racer].m_unk0x68 = 1.0f;
    }
    FreeAiRecord(record);
}

// Whether the target almost stands still, close to the police car.
// FUNCTION: SPEL 0x004055c0
int HasCaughtTarget(int record)
{
    int object = g_aiRecords[record].m_object;
    int target = g_aiRecords[record].m_target;
    float speed = g_objects[target].m_speed;
    float sideSpeed = g_objects[target].m_sideSpeed;
    if (sideSpeed * sideSpeed + speed * speed < 50.0f)
    {
        float x = g_objectTypes[g_objects[object].m_type].m_position.x -
                  g_objectTypes[g_objects[target].m_type].m_position.x;
        float z = g_objectTypes[g_objects[object].m_type].m_position.z -
                  g_objectTypes[g_objects[target].m_type].m_position.z;
        if (z * z + x * x < 25000.0f)
            return 1;
    }
    return 0;
}

// Stands still in a road block and leaves when the player is far enough past it.
// FUNCTION: SPEL 0x00405680
void HoldRoadBlock(int record)
{
    int object = g_aiRecords[record].m_object;
    g_objects[object].SlowDown(5.0f);
    g_objects[object].SlowSideways(5.0f);
    g_objects[object].SlowTurn(5.0f);
    if (GetChunkDifference(g_objects[object].m_chunk, g_objects[g_playerObject].m_chunk) < -g_visibleChunks)
    {
        FreeAiRecord(record);
        g_objects[object].m_unk0x58 = 0;
        g_objects[object].m_unk0x68 = 0;
    }
}

// Arrests the target. All police cars that chase it stop.
// FUNCTION: SPEL 0x00405780
void Arrest(int record)
{
    int racer = -1;
    int i;
    g_aiRecords[record].m_unk0x58 = 0.0f;
    if (g_aiRecords[record].m_target == g_playerObject)
    {
        if (g_gameState == 0)
        {
            SetGameState(8);
            g_copRadio.Say(3, g_playerObject);
        }
    }
    else
    {
        for (i = 0; i < g_opponentCount; i++)
            if (g_aiRecords[i].m_object == g_aiRecords[record].m_target)
                racer = i;
        if (racer == -1)
            FatalError("An illegal racer was arrested in %s %d", SOURCE, 1894);
        g_aiRecords[racer].m_state = 7;
    }
    for (i = OPPONENT_COUNT; i < AI_RECORD_COUNT; i++)
        if (g_aiRecords[i].m_target == g_aiRecords[record].m_target)
            g_aiRecords[i].m_state = 6;
}

// Stands still next to the target that it caught.
// FUNCTION: SPEL 0x00405850
void StandStill(int record)
{
    int object = g_aiRecords[record].m_object;
    float& sideSpeed = g_objects[object].m_sideSpeed;
    sideSpeed -= g_timing.GetUnk0x0c() * g_objects[object].m_sideSpeed * 5.0f;
    float& speed = g_objects[object].m_speed;
    speed -= g_timing.GetUnk0x0c() * g_objects[object].m_speed * 5.0f;
    float& turnSpeed = g_objects[object].m_turnSpeed;
    turnSpeed -= g_timing.GetUnk0x0c() * g_objects[object].m_turnSpeed * 5.0f;
}
