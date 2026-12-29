// An object on the road: a car, a police car or a piece of scenery. The names are ours.
#ifndef OBJECT_H
#define OBJECT_H

#include "vector.h"

struct Object
{
    char m_unk0x00[0x20];
    int m_type;
    char m_unk0x24[0x30 - 0x24];
    int m_chunk;
    int m_unk0x34;
    int m_waypoint;
    char m_unk0x3c[0x58 - 0x3c];
    int m_unk0x58; // 1 while it moves
    char m_unk0x5c[0xb0 - 0x5c];
    float m_sideSpeed;
    float m_unk0xb4;
    float m_speed;
    float m_unk0xbc;
    float m_turnSpeed;
    char m_unk0xc4[0xe4 - 0xc4];
};

// What an object looks like and how it stands in the world. Its size is odd, so it is packed.
#pragma pack(push, 1)
struct ObjectType
{
    char m_unk0x00[0x50];
    Vector3 m_position;
    char m_unk0x5c[0x78 - 0x5c];
    float m_angle; // 4096 is a full turn
    char m_unk0x7c[0xa9 - 0x7c];
};
#pragma pack(pop)

extern Object* g_objects;         // 0x00563d80
extern ObjectType* g_objectTypes; // 0x0058abf0

#endif
