// The shape of an object. Defined in Mesh.cpp of Davilex's dx3d library; the names are ours. The
// messages below name the original file mesh.inl, and call the two kinds of corners VERTEX and LVERTEX.
#ifndef MESH_H
#define MESH_H

#include <windows.h>

#include "../dxdraw/initlib.h"
#include "../t_array.h"
#include "d3dutils.h"
#include "str.h"

#ifdef ARRAY_CHECKS
#define CHECK_ALLOCATED(line) CheckAllocated(MESH_SOURCE, line)
#else
#define CHECK_ALLOCATED(line)
#endif

const int MESH_LVERTEX = 2;

// The box around a mesh.
class Bounds
{
public:
    Bounds(); // 0x0048c090
    ~Bounds();

    int m_isSet;
    Vector3 m_corners[8]; // 0 is the lowest of each, 6 the highest
    float m_unk0x64;
    float m_radius;
};

class Mesh
{
public:
    Mesh();                                             // 0x0048a000
    ~Mesh();                                            // 0x0048a0a0
    void Allocate(int vertexCount, int indexCount);     // 0x0048a110
    void Free();                                        // 0x0048a150
    void Draw();                                        // 0x0048b6a0

    void SetColor(unsigned int color)
    {
        switch (m_vertexType)
        {
        case MESH_LVERTEX:
            for (int i = 0; i < m_vertexCount; i++)
                m_vertices[i].color = color;
            break;
        }
    }

    int m_vertexType; // MESH_VERTEX or MESH_LVERTEX
    int m_allocated;  // the same, for the memory that it has
    int m_fillMode;   // 1 for lines, 2 for points
    Bounds m_bounds;
    D3DVERTEX* m_normalVertices;
    int m_normalVertexCount;
    D3DLVERTEX* m_vertices;
    int m_vertexCount;

    // The corners on the screen, for DrawTransformed.
    D3DTLVERTEX* m_screenVertices;
    int m_screenVertexCount;
    BYTE* m_isOnScreen; // for each corner
    BYTE* m_unk0x94;    // for each corner

    short* m_indices;
    int m_indexCount;
    short* m_screenIndices;
    int m_screenIndexCount;
    String m_name;
    int m_texture; // the one that the corners were changed for, or -1
};

extern T_ARRAY<Mesh> g_meshArray; // 0x0058af28

// An operator of the array instead of this does not give the code of the original.
#define g_meshes g_meshArray.m_items

int LoadMesh(int vertexType, const char* name); // 0x00489150
int CopyMesh(int source);                       // 0x004892a0

#endif
