// What the computer's cars remember. The names are ours; docs/reference/ai.md and traffic.md
// describe the fields.
#ifndef AI_H
#define AI_H

#include "../engine/vector.h"

const int AI_RECORD_COUNT = 30; // 6 opponents, then 24 police cars
const int TRAFFIC_COUNT = 50;

struct AiRecord
{
    int m_object;
    char m_unk0x04[0x40 - 0x04];
    int m_target;
    char m_unk0x44[0xbc - 0x44];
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

int GetBearing(int object, Vector3 position); // 0x00401e20
int FindTraffic(int object);                  // 0x0040b990

#endif
