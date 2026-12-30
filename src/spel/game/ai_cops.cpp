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
#include "../engine/mesh_list.h"
#include "../engine/object.h"
#include "../engine/waypoint.h"
#include "ai.h"
#include "gm_config.h"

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

void HandleAiObject(int record);                       // 0x0040a450
void FindSpeeder(int object);                          // 0x0040abe0
void StopCar(int object);                              // 0x00417aa0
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

void ApplyRules(int record);    // 0x004060a0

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
