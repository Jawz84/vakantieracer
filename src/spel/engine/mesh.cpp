// The meshes. Original file: C:\libraries\dx3d\Mesh.cpp. The names are ours, except T_ARRAY.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#define ARRAY_CHECKS

#include "mesh.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../dxdraw/initlib.h"
#include "d3dev.h"

#define SOURCE "C:\\libraries\\dx3d\\Mesh.cpp"

// GLOBAL: SPEL 0x0058af28
// g_meshArray
T_ARRAY<Mesh> g_meshArray("c_mesh", "_d3d_mesh_ptr");

// With 1 the program calculates the corners on the screen, and not Direct3D.
// GLOBAL: SPEL 0x0058af70
int g_isTransformedHere = 0;

// GLOBAL: SPEL 0x0058af74
int g_unk0x0058af74 = 0;

// FUNCTION: SPEL 0x004890a0
void AllocateMeshes(int count)
{
    g_meshArray.Allocate(count);
}

// FUNCTION: SPEL 0x004890b0
int NewMesh()
{
    return g_meshArray.New();
}

// FUNCTION: SPEL 0x00489150
int LoadMesh(int vertexType, const char* name)
{
    int mesh = NewMesh();
    g_meshArray.GetData(mesh, SOURCE, 64).SetType(vertexType);
    g_meshArray.GetData(mesh, SOURCE, 65).Load(name);
    return mesh;
}

// FUNCTION: SPEL 0x004892a0
int CopyMesh(int source)
{
    int mesh = NewMesh();
    int vertexType = g_meshArray.GetData(source, SOURCE, 74).m_vertexType;
    g_meshArray.GetData(mesh, SOURCE, 74).SetType(vertexType);
    g_meshArray.GetData(mesh, SOURCE, 75).Copy(source);
    g_meshArray.GetData(mesh, SOURCE, 76).m_name = "copy mesh";
    return mesh;
}

// FUNCTION: SPEL 0x00489540
int CreateMesh(D3DLVERTEX* vertices, int vertexCount, WORD* indices, int indexCount)
{
    int mesh = NewMesh();
    g_meshArray.GetData(mesh, SOURCE, 125).SetType(MESH_LVERTEX);
    g_meshArray.GetData(mesh, SOURCE, 126).Allocate(vertexCount, indexCount);
    int i;
    for (i = 0; i < vertexCount; i++)
        g_meshArray.GetData(mesh, SOURCE, 130).SetVertex(i, vertices[i]);
    for (i = 0; i < indexCount; i++)
        g_meshArray.GetData(mesh, SOURCE, 133).SetIndex(i, indices[i]);
    g_meshArray.GetData(mesh, SOURCE, 135).SetBounds();
    g_meshArray.GetData(mesh, SOURCE, 136).m_name = "static mesh";
    return mesh;
}

// FUNCTION: SPEL 0x00489ac0
void DrawMesh(int mesh, int texture)
{
    if (!g_textures.GetData(texture, SOURCE, 207).m_isInMainTexture)
    {
        g_materials.GetData(g_defaultMaterial, SOURCE, 208)->SetTexture(texture);
        g_d3dDevice.SetTexture(texture);
    }
    else if (g_meshArray.GetData(mesh, SOURCE, 211).m_texture != texture)
    {
        g_meshArray.GetData(mesh, SOURCE, 212).MoveToMainTexture(texture);
        g_meshArray.GetData(mesh, SOURCE, 213).m_texture = texture;
    }

    if (g_isTransformedHere)
        g_meshArray.GetData(mesh, SOURCE, 219).DrawTransformed();
    else
        g_meshArray.GetData(mesh, SOURCE, 221).Draw();

    if (g_unk0x0058af74)
    {
        if (g_textures.GetData(texture, SOURCE, 225).m_isInMainTexture)
        {
            g_meshArray.GetData(mesh, SOURCE, 226).MoveFromMainTexture(texture);
            g_meshArray.GetData(mesh, SOURCE, 227).m_texture = -1;
        }
    }
}

// FUNCTION: SPEL 0x00489eb0
void DrawMesh(int mesh)
{
    if (g_isTransformedHere)
        g_meshArray.GetData(mesh, SOURCE, 238).DrawTransformed();
    else
        g_meshArray.GetData(mesh, SOURCE, 240).Draw();
}

// FUNCTION: SPEL 0x0048a000
Mesh::Mesh()
{
    m_vertexType = 0;
    m_allocated = 0;
    m_fillMode = 0;
    m_normalVertices = 0;
    m_normalVertexCount = 0;
    m_vertices = 0;
    m_vertexCount = 0;
    m_screenVertices = 0;
    m_screenVertexCount = 0;
    m_indices = 0;
    m_indexCount = 0;
    m_screenIndices = 0;
    m_screenIndexCount = 0;
    m_texture = -1;
}

// FUNCTION: SPEL 0x0048a0a0
Mesh::~Mesh()
{
    FreeVertices();
    FreeIndices();
}

// FUNCTION: SPEL 0x0048a110
void Mesh::Allocate(int vertexCount, int indexCount)
{
    if (!m_vertexType)
        FatalError(" %s(%d) : error unknown mesh type init\n", SOURCE, 288);
    AllocateVertices(vertexCount);
    AllocateIndices(indexCount);
}

// FUNCTION: SPEL 0x0048a150
void Mesh::Free()
{
    FreeVertices();
    FreeIndices();
}

// The message has the old count, also in the original.
// FUNCTION: SPEL 0x0048a170
int Mesh::AllocateVertices(int count)
{
    if (count <= 0)
        FatalError(" %s(%d) : trying to allocate negative or zero vertices %d\n", SOURCE, 308, m_normalVertexCount);
    FreeVertices();
    switch (m_vertexType)
    {
    case MESH_LVERTEX:
        m_vertices = new D3DLVERTEX[count];
        m_vertexCount = count;
        m_allocated = MESH_LVERTEX;
        break;
    case MESH_VERTEX:
        m_normalVertices = new D3DVERTEX[count];
        m_normalVertexCount = count;
        m_allocated = MESH_VERTEX;
        break;
    }
    m_screenVertices = new D3DTLVERTEX[count];
    m_isOnScreen = new BYTE[count];
    m_unk0x94 = new BYTE[count];
    m_screenVertexCount = count;
    return 0;
}

// FUNCTION: SPEL 0x0048a250
int Mesh::AllocateIndices(int count)
{
    FreeIndices();
    m_indices = new short[count];
    m_indexCount = count;
    m_screenIndices = new short[count];
    m_screenIndexCount = count;
    return 0;
}

// The original has one function for all empty destructors, 0x004b80b0, and that one has another name here.
Bounds::~Bounds()
{
}
