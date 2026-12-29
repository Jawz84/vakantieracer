// What the computer's cars remember. The names are ours; docs/reference/ai.md and traffic.md
// describe the fields.
#ifndef AI_H
#define AI_H

#include "../engine/vector.h"

const int OPPONENT_COUNT = 6;
const int AI_RECORD_COUNT = 30; // the opponents, then 24 police cars
const int TRAFFIC_COUNT = 50;

struct TacticStep
{
    int m_code; // -1 after the last step
    int m_value;
};

struct AiRecord
{
    int m_object;
    int m_state;
    int m_step;
    float m_unk0x0c;
    TacticStep* m_tactic;
    char m_unk0x14[0x40 - 0x14];
    int m_target;
    char m_unk0x44[0x58 - 0x44];
    float m_unk0x58;
    float m_stateTime;
    float m_unk0x60;
    char m_unk0x64[0x6c - 0x64];
    int m_character; // bits: 8 irritating, 0x10 aggressive, 0x20 pushing
    char m_unk0x70[0x8c - 0x70];
    float m_unk0x8c;
    float m_unk0x90;
    char m_unk0x94[0xbc - 0x94];
};

// How an opponent is doing in the race.
struct Racer
{
    int m_unk0x00;
    int m_unk0x04;
    int m_position; // 0 is the first
    int m_object;
    char m_unk0x10[0x58 - 0x10];
};

struct TrafficRecord
{
    TrafficRecord();
    ~TrafficRecord();

    int m_object;
    int m_state;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    char m_unk0x14[0x20 - 0x14];
    float m_timer;
    int m_unk0x24;
    char m_unk0x28[0x34 - 0x28];
};

extern AiRecord g_aiRecords[AI_RECORD_COUNT];      // 0x005141c0
extern TrafficRecord g_trafficCars[TRAFFIC_COUNT]; // 0x005158c0
extern Racer g_racers[OPPONENT_COUNT];             // 0x004f3e10
extern int g_opponentCount;                        // 0x005166c8
extern int g_playerPosition;                       // 0x0054d03c

int GetBearing(int object, Vector3 position);       // 0x00401e20
int GetChunkDifference(int a, int b);               // 0x00404280
int IsMovedForward(int from, int to);               // 0x00408e30
int FindTraffic(int object);                        // 0x0040b990
int GetWaypointDirection(int object, int waypoint); // 0x0040f500
void SetSiren(int object, int on);                  // 0x00414db0
int IsOnOwnSide(int object);                        // 0x00419750

#endif
