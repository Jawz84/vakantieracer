// The rectangles that the pieces of road are made of. Defined in rd_plane.cpp; the names are ours.
#ifndef PLANE_H
#define PLANE_H

#include "../t_array.h"
#include "vector.h"

#include <stdio.h>

struct Plane
{
    Plane();
    ~Plane() {}

    void Read(FILE* file);

    D3DLVERTEX m_vertices[4];
    unsigned short m_triangles[2][3];
};

extern T_ARRAY<Plane> g_planes; // 0x0058ab60

void AllocatePlanes(int count);
int LoadPlane(FILE* file);

#endif
