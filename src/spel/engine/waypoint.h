// The waypoints that the computer's cars follow, and the pieces of road they lie on. Names are ours.
#ifndef WAYPOINT_H
#define WAYPOINT_H

#include "vector.h"

struct Waypoint
{
    int GetObject(int index);

    unsigned char m_flags;
    char m_unk0x01[0x04 - 0x01];
    int m_type;
    Vector3 m_position;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_behind; // the waypoint behind this one, or -1
    int m_objectCount;
    int m_objects[10];
};

struct Chunk
{
    float GetHeight(float x, float z); // 0x00478830

    char m_unk0x00[0x24];
    Vector3 m_position;
    char m_unk0x30[0xe4 - 0x30];
    int m_laneCount;
    int m_oppositeLaneCount;
    int m_triggers[2]; // for cars along the chunks, and for those against them
    char m_unk0xf4[0x124 - 0xf4];
    int m_lanes[12]; // the first waypoint of each lane
    int m_oppositeLanes[12];
    char m_unk0x184[0x984 - 0x184];
};

extern Waypoint* g_waypoints; // 0x00565aa0
extern Chunk* g_chunks;       // 0x00565ae8
extern int g_chunkCount;      // 0x00565aec

#endif
