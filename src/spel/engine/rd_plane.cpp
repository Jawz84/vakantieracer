// The rectangles that the pieces of road are made of. The code lies between obj_mstx.cpp and rd_rail.cpp, and the
// program has no file name for it. That it is a file of its own is a guess. The names are ours, except those in
// the messages.
#include "plane.h"

#include <string> // the original has its start-up function here (0x004812d0)

#include "rd_main.h"

// GLOBAL: SPEL 0x0058ab60
// g_planes
T_ARRAY<Plane> g_planes("g_planes", "c_plane");

// FUNCTION: SPEL 0x00480f80
void AllocatePlanes(int count)
{
    g_planes.Allocate(count);
}

// FUNCTION: SPEL 0x00480f90
int LoadPlane(FILE* file)
{
    int plane = g_planes.New();
    g_planes[plane].Read(file);
    return plane;
}

// FUNCTION: SPEL 0x00481050
Plane::Plane()
{
    for (int i = 0; i < 4; i++)
    {
        m_vertices[i].specular = 0;
        m_vertices[i].color = RGB_MAKE(255, 255, 255);
    }
}

// The file has the red of a color in the lowest byte.
// FUNCTION: SPEL 0x00481070
void Plane::Read(FILE* file)
{
    for (int i = 0; i < 4; i++)
    {
        fread(&m_vertices[i].x, 4, 1, file);
        fread(&m_vertices[i].y, 4, 1, file);
        fread(&m_vertices[i].z, 4, 1, file);
        fread(&m_vertices[i].tu, 4, 1, file);
        fread(&m_vertices[i].tv, 4, 1, file);
        if (g_roadFormat == -1)
        {
            DWORD color;
            fread(&color, 4, 1, file);
            m_vertices[i].color = RGB_MAKE(GetRValue(color), GetGValue(color), GetBValue(color));
        }
    }
    int index;
    for (i = 0; i < 2; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            fread(&index, 4, 1, file);
            m_triangles[i][j] = (unsigned short)index;
        }
    }
}

// TEMPLATE: SPEL 0x00481160
// T_ARRAY<Plane>::Allocate

// SYNTHETIC: SPEL 0x004812d0
// $CRT_CPP_Initializer
