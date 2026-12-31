// The meshes that the program loaded, and the lists that name one or more of them. Defined in
// object3d.cpp; the names are ours. The messages of the program call the arrays frame3d_ptr of
// frame3d_t and anims3d_ptr of anim3d_t.
#ifndef MESH_LIST_H
#define MESH_LIST_H

#include "../t_array.h"

// Its size is odd, so it is packed.
#pragma pack(push, 1)
struct MeshList
{
    int m_count;
    int* m_items;
    char m_isFilled; // 1 when it has a frame
};
#pragma pack(pop)

struct MeshItem
{
    int m_mesh;
    int m_texture;
    int m_loadedMesh; // the places in the arrays of g_animSystem
    int m_loadedTexture;
};

extern T_ARRAY<MeshItem> g_meshItemArray; // 0x0058ac40
extern T_ARRAY<MeshList> g_meshListArray; // 0x0058ac88

// An operator of the array instead of these does not give the code of the original.
#define g_meshItems g_meshItemArray.m_items
#define g_meshLists g_meshListArray.m_items

void DrawMesh(int mesh);              // 0x00489eb0
void DrawMesh(int mesh, int texture); // 0x00489ac0

#endif
