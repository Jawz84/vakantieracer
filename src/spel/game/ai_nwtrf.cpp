// The traffic. Original file: RED\Game\prog\ai_nwtrf.cpp.
// The names are ours. docs/reference/traffic.md describes the states.
#include <iostream>

// GLOBAL: SPEL 0x005158b9
// _Ios_init

// GLOBAL: SPEL 0x005158b8
// _Wios_init

#include "ai.h"

// GLOBAL: SPEL 0x005158c0
TrafficRecord g_trafficCars[TRAFFIC_COUNT];

// Only the loops over g_trafficCars refer to this address.
// GLOBAL: SPEL 0x005162e8
int g_unk0x005162e8;

// The constructor and the destructor lie between ai_new.cpp and ai_nwtrf.cpp.
// FUNCTION: SPEL 0x0040b1c0
TrafficRecord::TrafficRecord()
{
    m_object = -1;
    m_state = -1;
    m_unk0x0c = -1;
    m_unk0x10 = 0;
    m_timer = 0.0f;
    m_unk0x24 = 0;
}

// The record of an object, or -1.
// FUNCTION: SPEL 0x0040b990
int FindTraffic(int object)
{
    int i;
    for (i = 0; g_trafficCars[i].m_object != object && i < TRAFFIC_COUNT; i++)
        ;
    if (i == TRAFFIC_COUNT)
        return -1;
    return i;
}
