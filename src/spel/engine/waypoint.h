// The waypoints that the computer's cars follow, and the pieces of road they lie on. Names are ours.
#ifndef WAYPOINT_H
#define WAYPOINT_H

#include "vector.h"

struct Waypoint
{
    int GetObject(int index);

    unsigned char m_flags;
    char m_unk0x01[0x08 - 0x01];
    Vector3 m_position;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_side; // the waypoint next to this one, or -1
    int m_objectCount;
    int m_objects[10];
};

struct Chunk
{
    char m_unk0x00[0xe4];
    int m_laneCount;
    int m_oppositeLaneCount;
    char m_unk0xec[0x124 - 0xec];
    int m_lanes[12]; // the first waypoint of each lane
    int m_oppositeLanes[12];
    char m_unk0x184[0x984 - 0x184];
};

extern Waypoint* g_waypoints; // 0x00565aa0
extern Chunk* g_chunks;       // 0x00565ae8

#endif
