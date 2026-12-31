// The records of the opponents and the police cars. Original file: RED\Game\prog\ai_fsm.cpp.
// The functions before 0x004066b0 come after its start-up functions, so they belong to it too. The
// names are ours.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include <iostream>

// GLOBAL: SPEL 0x00514029
// _Ios_init

// GLOBAL: SPEL 0x00514028
// _Wios_init

#include "../dxdraw/initlib.h"
#include "../engine/object.h"
#include "ai.h"
#include "plr_car.h"
#include "settings.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\ai_fsm.cpp"

const int AI_RULE_COUNT = 25;

// When the condition gives the value, a record goes from one state to another.
struct AiRule
{
    AiRule();

    int m_from;
    int m_to;
    int m_value;
    int (*m_condition)(int record);
};

extern int g_activeCops[ACTIVE_COP_COUNT]; // 0x00516d9c

void ApplyRules(int record);  // 0x004060a0
void UpdateSiren();           // 0x00414e00
int CollideCop(int object);   // 0x0041c9b0

// GLOBAL: SPEL 0x00514030
AiRule g_opponentRules[AI_RULE_COUNT];

// GLOBAL: SPEL 0x00513e98
AiRule g_copRules[AI_RULE_COUNT];

// GLOBAL: SPEL 0x005141c0
AiRecord g_aiRecords[AI_RECORD_COUNT];

// FUNCTION: SPEL 0x00405fe0
AiRule::AiRule()
{
    m_from = -1;
    m_to = -1;
    m_value = 0;
}

// FUNCTION: SPEL 0x00406000
void AiRecord::Reset(int state)
{
    m_state = state;
    m_target = -1;
    m_unk0x58 = 0;
    m_stateTime = -10.0f;
    m_lapCount = 0;
    m_unk0x48 = 0;
    m_path = -1;
    m_lanePreference = 0;
    m_chunk = -1;
    m_unk0x14 = 0;
    m_unk0x68 = 1.0f;
    m_unk0x54 = 0;
    for (int i = 0; i < 10; i++)
        m_targetPositions[i] = -1;
}

// Applies the rules to every record, and updates the siren once when a police car is among them.
// FUNCTION: SPEL 0x00406050
void UpdateAiRecords()
{
    int isSirenUpdated = 0;
    for (int i = 0; i < AI_RECORD_COUNT; i++)
        if (g_aiRecords[i].m_object != -1)
        {
            ApplyRules(i);
            if (i >= OPPONENT_COUNT && !isSirenUpdated)
            {
                if (g_textureCopy)
                    UpdateSiren();
                isSirenUpdated = 1;
            }
        }
}

// Returns 0 when the table has no such rule.
// FUNCTION: SPEL 0x00406190
int SetOpponentRule(int index, int from, int to, int value, int (*condition)(int record))
{
    if (index >= AI_RULE_COUNT)
        return 0;
    g_opponentRules[index].m_from = from;
    g_opponentRules[index].m_to = to;
    g_opponentRules[index].m_value = value;
    g_opponentRules[index].m_condition = condition;
    return 1;
}

// FUNCTION: SPEL 0x004061d0
int SetCopRule(int index, int from, int to, int value, int (*condition)(int record))
{
    if (index >= AI_RULE_COUNT)
        return 0;
    g_copRules[index].m_from = from;
    g_copRules[index].m_to = to;
    g_copRules[index].m_value = value;
    g_copRules[index].m_condition = condition;
    return 1;
}

// Gives a police car at a road block a record.
// FUNCTION: SPEL 0x00406210
void AddRoadBlockCop(int object, int target)
{
    for (int i = 0; i < AI_RECORD_COUNT; i++)
        if (g_aiRecords[i].m_object == -1)
        {
            g_aiRecords[i].m_object = object;
            g_aiRecords[i].m_target = target;
            g_aiRecords[i].m_state = 26;
            g_objects[object].m_unk0x68 = UpdateCop;
            g_objects[object].m_unk0x5c = 0;
            return;
        }
    Log("Could not place roadblock cop %d with target object %d\n", object, target);
}

// Gives a police car that waits for the player a record. Returns 0 when there is none left, after a
// look past the end of the table.
// FUNCTION: SPEL 0x00406600
int AddWaitingCop(int object, int path)
{
    int i;
    for (i = OPPONENT_COUNT; i < AI_RECORD_COUNT; i++)
        if (g_aiRecords[i].m_object == -1)
            break;
    if (g_aiRecords[i].m_object == -1)
    {
        g_aiRecords[i].m_object = object;
        g_aiRecords[i].m_state = 19;
        g_aiRecords[i].m_target = g_playerObject;
        g_aiRecords[i].m_car = 6;
        g_aiRecords[i].m_path = path;
        g_aiRecords[i].m_waypoint = 0;
        g_objects[object].m_unk0x18 |= 3;
        g_objects[object].m_handler = CollideCop;
        return 1;
    }
    return 0;
}

// Takes a police car out of the game.
// FUNCTION: SPEL 0x004066b0
void FreeAiRecord(int record)
{
    if (record < OPPONENT_COUNT)
    {
        FatalError("Illegal cop, this is a racer: %s %d", SOURCE, 605);
        return;
    }
    for (int i = 0; i < ACTIVE_COP_COUNT; i++)
        if (g_activeCops[i] == g_aiRecords[record].m_object)
        {
            g_activeCops[i] = -1;
            i = ACTIVE_COP_COUNT;
        }
    g_aiRecords[record].m_object = -1;
    g_aiRecords[record].Reset(-1);
}

// The record of an object, or -1.
// FUNCTION: SPEL 0x00406720
int FindAiRecord(int object)
{
    int i;
    for (i = 0; i < AI_RECORD_COUNT; i++)
        if (g_aiRecords[i].m_object == object)
            break;
    if (i == AI_RECORD_COUNT)
        return -1;
    return i;
}

// Whether a car with a record follows the path. The start-up functions of the next file,
// ai_main.CPP, begin right after it.
// FUNCTION: SPEL 0x00406750
int IsPathInUse(int path)
{
    for (int i = 0; i < AI_RECORD_COUNT; i++)
        if (g_aiRecords[i].m_path == path && g_aiRecords[i].m_object != -1)
            return 1;
    return 0;
}
