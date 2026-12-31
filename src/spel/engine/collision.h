// The boxes that objects collide with, and the last collision. Defined in bbox.cpp and obj_phys.cpp;
// the names are ours.
#ifndef COLLISION_H
#define COLLISION_H

#include "vector.h"

// A corner of one box that comes into another one.
struct BoxHit
{
    int m_isHit;
    Vector3 m_place;
    char m_unk0x10[0x20 - 0x10];
    int m_edge;
};

#endif
