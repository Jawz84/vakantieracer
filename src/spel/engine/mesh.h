// The shape of an object. Defined in Mesh.cpp of Davilex's dx3d library; the names are ours. The
// messages below name the original file mesh.inl, and call the two kinds of corners VERTEX and LVERTEX.
#ifndef MESH_H
#define MESH_H

#include <windows.h>

#include "../dxdraw/initlib.h"
#include "../t_array.h"
#include "d3dutils.h"
#include "str.h"

#define MESH_SOURCE DX3D_DIRECTORY "mesh.inl"

#ifdef ARRAY_CHECKS
#define CHECK_ALLOCATED(line) CheckAllocated(MESH_SOURCE, line)
#else
#define CHECK_ALLOCATED(line)
#endif

// Which corners a mesh has: with a normal for the light, or with a color of their own.
const int MESH_VERTEX = 1;
const int MESH_LVERTEX = 2;

// The box around a mesh.
class Bounds
{
public:
    Bounds(); // 0x0048c090
    ~Bounds();
    void Set(const D3DVERTEX* vertices, int count); // 0x0048c0a0

    int m_isSet;
    Vector3 m_corners[8]; // 0 is the lowest of each, 6 the highest
    float m_unk0x64;
    float m_radius;
};

// A corner in the files of version 0.
struct MeshVertex
{
    float x, y, z;
    float nx, ny, nz;
    float tu, tv;
};

// A corner in the newer files.
#pragma pack(push, 1)
struct ColorMeshVertex
{
    float x, y, z;
    float nx, ny, nz;
    float tu, tv;
    float r, g, b, a;
    char m_unk0x30;
};
#pragma pack(pop)

class Mesh
{
public:
    Mesh();                                             // 0x0048a000
    ~Mesh();                                            // 0x0048a0a0
    void Allocate(int vertexCount, int indexCount);     // 0x0048a110
    void Free();                                        // 0x0048a150
    int AllocateVertices(int count);                    // 0x0048a170
    int AllocateIndices(int count);                     // 0x0048a250
    void FreeVertices();                                // 0x0048a290
    void FreeIndices();                                 // 0x0048a310
    void Copy(int source);                              // 0x0048a360
    void Transform();                                   // 0x0048aa60
    void MoveToMainTexture(int texture);                // 0x0048b030
    void MoveFromMainTexture(int texture);              // 0x0048b350
    void Draw();                                        // 0x0048b6a0
    void DrawTransformed();                             // 0x0048b8f0
    int Load(const char* name);                         // 0x0048bac0
    void SetBounds();                                   // 0x0048c030

    void SetType(int vertexType)
    {
        if (!m_allocated)
            m_vertexType = vertexType;
        else
            FatalError(" %s(%d) : illegal change of mesh type\n", MESH_SOURCE, 17);
    }

    // FUNCTION: SPEL 0x00489510
    void CheckAllocated(const char* file, int line)
    {
        if (!m_allocated)
            FatalError(" %s(%d) : mesh has not been initialised\n", file, line);
    }

    // This message and the next one have the wrong count, also in the original.
    WORD GetIndex(int index)
    {
        CheckAllocated(MESH_SOURCE, 46);
        if (index < 0 || index >= m_indexCount)
            FatalError(" %s(%d) : getting index [ %d ] is out of INDEX bounds [0..%d]\n", MESH_SOURCE, 50, index,
                       m_normalVertexCount);
        return m_indices[index];
    }

    // FUNCTION: SPEL 0x00489910
    void SetIndex(int index, WORD vertex)
    {
        CheckAllocated(MESH_SOURCE, 60);
        if (index < 0 || index >= m_indexCount)
            FatalError(" %s(%d) : getting index [ %d ] is out of INDEX bounds [0..%d]\n", MESH_SOURCE, 64, index,
                       m_normalVertexCount);
        m_indices[index] = vertex;
    }

    // FUNCTION: SPEL 0x0048a7f0
    D3DVERTEX GetNormalVertex(int index)
    {
        if (m_vertexType != MESH_VERTEX)
            FatalError(" %s(%d) : mesh is not of requested VERTEX type\n", MESH_SOURCE, 75);
        if (m_allocated != MESH_VERTEX)
            FatalError(" %s(%d) : vertices were not (yet) allocated\n", MESH_SOURCE, 78);
        if (index < 0 || index >= m_normalVertexCount)
            FatalError(" %s(%d) : index %d is out of VERTEX bounds [0..%d]\n", MESH_SOURCE, 81, index,
                       m_normalVertexCount);
        return m_normalVertices[index];
    }

    // The message has the wrong count, also in the original.
    // FUNCTION: SPEL 0x0048a980
    D3DLVERTEX GetVertex(int index)
    {
        if (m_vertexType != MESH_LVERTEX)
            FatalError(" %s(%d) : mesh is not of requested LVERTEX type\n", MESH_SOURCE, 224);
        if (m_allocated != MESH_LVERTEX)
            FatalError(" %s(%d) : vertices were not (yet) allocated\n", MESH_SOURCE, 227);
        if (index < 0 || index >= m_vertexCount)
            FatalError(" %s(%d) : index %d is out of LVERTEX bounds [0..%d]\n", MESH_SOURCE, 230, index,
                       m_normalVertexCount);
        return m_vertices[index];
    }

    // These turn the corner into the kind that the mesh has.
    // FUNCTION: SPEL 0x00489980
    void SetVertex(int index, D3DVERTEX vertex)
    {
        CHECK_ALLOCATED(89);
        switch (m_vertexType)
        {
        case MESH_LVERTEX:
            if (index < 0 || index >= m_vertexCount)
                FatalError(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_SOURCE, 95, index,
                           m_vertexCount);
            m_vertices[index].x = vertex.x;
            m_vertices[index].y = vertex.y;
            m_vertices[index].z = vertex.z;
            m_vertices[index].tu = vertex.tu;
            m_vertices[index].tv = vertex.tv;
            m_vertices[index].color = 0xffffff;
            m_vertices[index].specular = 0;
            break;
        case MESH_VERTEX:
            if (index < 0 || index >= m_normalVertexCount)
                FatalError(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_SOURCE, 107, index,
                           m_vertexCount);
            m_normalVertices[index] = vertex;
            break;
        }
    }

    // The position is the normal as well, also in the original.
    // FUNCTION: SPEL 0x0048a870
    void SetVertex(int index, D3DLVERTEX vertex)
    {
        CHECK_ALLOCATED(118);
        switch (m_vertexType)
        {
        case MESH_LVERTEX:
            if (index < 0 || index >= m_vertexCount)
                FatalError(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_SOURCE, 124, index,
                           m_vertexCount);
            m_vertices[index] = vertex;
            break;
        case MESH_VERTEX:
            if (index < 0 || index >= m_normalVertexCount)
                FatalError(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_SOURCE, 130, index,
                           m_vertexCount);
            m_normalVertices[index].x = vertex.x;
            m_normalVertices[index].y = vertex.y;
            m_normalVertices[index].z = vertex.z;
            m_normalVertices[index].nx = vertex.x;
            m_normalVertices[index].ny = vertex.y;
            m_normalVertices[index].nz = vertex.z;
            m_normalVertices[index].tu = vertex.tu;
            m_normalVertices[index].tv = vertex.tv;
            break;
        }
    }

    void SetVertex(int index, MeshVertex vertex)
    {
        CHECK_ALLOCATED(148);
        switch (m_vertexType)
        {
        case MESH_LVERTEX:
            if (index < 0 || index >= m_vertexCount)
                FatalError(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_SOURCE, 154, index,
                           m_vertexCount);
            m_vertices[index].x = vertex.x;
            m_vertices[index].y = vertex.y;
            m_vertices[index].z = vertex.z;
            m_vertices[index].tu = vertex.tu;
            m_vertices[index].tv = vertex.tv;
            m_vertices[index].color = 0xffffff;
            m_vertices[index].specular = 0;
            break;
        case MESH_VERTEX:
            if (index < 0 || index >= m_normalVertexCount)
                FatalError(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_SOURCE, 166, index,
                           m_vertexCount);
            m_normalVertices[index].x = vertex.x;
            m_normalVertices[index].y = vertex.y;
            m_normalVertices[index].z = vertex.z;
            m_normalVertices[index].nx = vertex.nx;
            m_normalVertices[index].ny = vertex.ny;
            m_normalVertices[index].nz = vertex.nz;
            m_normalVertices[index].tu = vertex.tu;
            m_normalVertices[index].tv = vertex.tv;
            break;
        }
    }

    void SetVertex(int index, ColorMeshVertex vertex)
    {
        CHECK_ALLOCATED(184);
        switch (m_vertexType)
        {
        case MESH_LVERTEX:
            if (index < 0 || index >= m_vertexCount)
                FatalError(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_SOURCE, 190, index,
                           m_vertexCount);
            m_vertices[index].x = vertex.x;
            m_vertices[index].y = vertex.y;
            m_vertices[index].z = vertex.z;
            m_vertices[index].tu = vertex.tu;
            m_vertices[index].tv = vertex.tv;
            m_vertices[index].color = MakeColor(vertex.a * 255.0f, vertex.r * 255.0f, vertex.g * 255.0f,
                                                  vertex.b * 255.0f);
            m_vertices[index].specular = 0;
            break;
        case MESH_VERTEX:
            if (index < 0 || index >= m_normalVertexCount)
                FatalError(" %s(%d) : error %d out of mesh LVERTEX array bounds [0..%d]\n", MESH_SOURCE, 205, index,
                           m_vertexCount);
            m_normalVertices[index].x = vertex.x;
            m_normalVertices[index].y = vertex.y;
            m_normalVertices[index].z = vertex.z;
            m_normalVertices[index].nx = vertex.nx;
            m_normalVertices[index].ny = vertex.ny;
            m_normalVertices[index].nz = vertex.nz;
            m_normalVertices[index].tu = vertex.tu;
            m_normalVertices[index].tv = vertex.tv;
            break;
        }
    }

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
extern int g_isTransformedHere;   // 0x0058af70

// An operator of the array instead of this does not give the code of the original.
#define g_meshes g_meshArray.m_items

int LoadMesh(int vertexType, const char* name); // 0x00489150
int CopyMesh(int source);                       // 0x004892a0
int CreateMesh(D3DLVERTEX* vertices, int vertexCount, WORD* indices, int indexCount); // 0x00489540

#endif
