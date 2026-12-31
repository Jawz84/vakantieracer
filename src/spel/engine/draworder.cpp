// Two tables of Davilex's dx3d library that nothing reads: they are only made and removed. They lie between
// Viewport.cpp and Str.cpp, and the program has no file name for them. The names are ours, except T_ARRAY.
#define ARRAY_CHECKS

#include "draworder.h"

#include "../t_array.h"

struct DrawInfo
{
    int m_unk0x00[3];
};

// Nothing allocates these, so their size is not known.
struct Vertex
{
    int m_unk0x00;
};

// GLOBAL: SPEL 0x0058b2b0
// g_drawOrder
T_ARRAY<DrawInfo> g_drawOrder("draw_order", "draw_info_t");

// FUNCTION: SPEL 0x0048e9e0
void AllocateDrawOrder(int count)
{
    g_drawOrder.Allocate(count);
}

// FUNCTION: SPEL 0x0048eae0
void DeleteDrawOrder()
{
    g_drawOrder.Delete();
}

// GLOBAL: SPEL 0x0058b2f8
// g_vertices
T_ARRAY<Vertex> g_vertices("vertex_ptr", "vertex_t");
