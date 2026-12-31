// What the meshes look like when they are damaged. The code lies between cam_main.cpp and obj_mstx.cpp. That
// the file is called obj_dmg.cpp is a guess: the program names obj_dmg.inl. The names are ours, except those
// in the messages of the program.
#include "obj_dmg.h"

// GLOBAL: SPEL 0x005697c0
// g_damages
T_ARRAY<Damage*> g_damages("g_damages", "c_damage*");
