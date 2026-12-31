// The road. Original file: RED\Engine\prog\Rd_main.cpp.
// The class and its member names are ours. The members lie on even addresses that are not
// multiples of 4, so the original packed this class on 2 bytes (or 1).
#include "rd_main.h"

#include "waypoint.h"

// GLOBAL: SPEL 0x00565b5c
Road* g_loadedRoad;

// GLOBAL: SPEL 0x00565b60
int g_roadFormat;

// The corner of an extra triangle, as GetLandVertex gives one of a land triangle.
// FUNCTION: SPEL 0x0047b9f0
D3DLVERTEX* Road::GetRecord(int first, int index)
{
    return &m_extraMesh.m_vertices[m_extraMesh.m_indices[first + index]];
}
