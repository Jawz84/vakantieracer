// The meshes. Original file: C:\libraries\dx3d\Mesh.cpp. The names are ours, except T_ARRAY.
#include "mesh.h"

// GLOBAL: SPEL 0x0058af28
// g_meshArray
T_ARRAY<Mesh> g_meshArray("c_mesh", "_d3d_mesh_ptr");

// The original has one function for all empty destructors, 0x004b80b0, and that one has another name here.
Bounds::~Bounds()
{
}
