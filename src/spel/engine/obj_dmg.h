// What the meshes look like when they are damaged. Defined in obj_dmg.cpp; the names are ours, except those
// in the messages of the program.
#ifndef OBJ_DMG_H
#define OBJ_DMG_H

#include "../dxdraw/initlib.h"
#include "../t_array.h"
#include "vector.h"

// How damage moves the corners of a region of a mesh.
struct DamageChange
{
    int m_vertex;
    Vector3 m_offset;
};

struct DamageChanges
{
    char m_unk0x00[4];
    int m_count;
    DamageChange* m_items;
};

// What a mesh looks like when it is damaged. The messages of the program call it c_damage.
struct Damage
{
    virtual ~Damage();

    int m_levelCount;
    DamageChanges** m_levels;
};

// One for each mesh, 0 when it cannot be damaged.
extern T_ARRAY<Damage*> g_damages; // 0x005697c0

void CreateDamages(int count); // 0x004800e0
void DeleteDamages();          // 0x004802c0

#endif
