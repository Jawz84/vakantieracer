// The rails beside the road. Defined in rd_rail.cpp; the names are ours.
#ifndef RAIL_H
#define RAIL_H

#include "../t_array.h"
#include "vector.h"

struct Rail
{
    Rail();
    ~Rail() {}

    Vector3 m_position;
    Vector3 m_vector; // from the start of the rail to its end
    float m_angle;    // in steps of the table of sines
    D3DMATRIX m_matrix;
    float m_length;
};

extern T_ARRAY<Rail> g_railArray; // 0x0058aba8

// An operator of the array instead of this does not give the code of the original.
#define g_rails g_railArray.m_items

void LoadRails(const char* path);

#endif
