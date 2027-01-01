// Objects of type 26, which let the wheels of the player throw up water. The file has no known name, so
// this one is ours, like the other names.
#include "../engine/object.h"
#include "particles.h"
#include "plr_car.h"
#include "tob_main.h"

// FUNCTION: SPEL 0x00440170
int HandleType26(int object)
{
    int other = g_playerObject;
    if (!g_objects[object].m_state && TouchesPlayer(object, &other))
        StartWheelWater(g_playerObject, g_playerObject);
    return 1;
}

// FUNCTION: SPEL 0x004401c0
int CollideType26(int)
{
    return 1;
}

// SYNTHETIC: SPEL 0x004401d0
// $CRT_CPP_Initializer
