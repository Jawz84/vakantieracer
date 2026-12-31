// The cars of the traffic. Defined in ai_traf.cpp and ai_nwtrf.cpp; the names are ours.
#ifndef AI_TRAF_H
#define AI_TRAF_H

const int TRAFFIC_TYPE_COUNT = 20; // there is no room for more before g_trafficRules

// A type of car in the traffic. Its size is odd, so it is packed.
#pragma pack(push, 1)
struct TrafficType
{
    int m_flags;
    char m_name[32];
    char m_share; // how many of them, in percent or in cars
};
#pragma pack(pop)

extern TrafficType g_trafficTypes[TRAFFIC_TYPE_COUNT]; // 0x005162e8
extern int g_trafficTypeCount;                         // 0x005166c0
extern int g_maxTrafficRight;                          // 0x004f36f0
extern int g_maxTrafficLeft;                           // 0x004f36f4

void ReadTrafficTypes();                                              // 0x0040b320
int ChooseTrafficType();                                              // 0x0040b600
bool AddTraffic(int object, int type, int state, int side, int path); // 0x0040b810
void RecycleTraffic(int player);                                      // 0x00412d50
int HandleTrafficCar(int object);                                     // 0x004134a0

#endif
