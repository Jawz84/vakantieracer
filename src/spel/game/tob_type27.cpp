// Objects of type 27, which let the wheels of the player throw up dirt. The file has no known name, so this
// one is ours, like the other names.
#include "../engine/object.h"
#include "particles.h"
#include "plr_car.h"
#include "tob_main.h"

// FUNCTION: SPEL 0x0043dbe0
int HandleType27(int object)
{
    int other = g_playerObject;
    if (!g_objects[object].m_state && TouchesPlayer(object, &other))
        StartWheelDirt(g_playerObject, g_playerObject);
    return 1;
}

// FUNCTION: SPEL 0x0043dc30
int CollideType27(int)
{
    return 1;
}

// SYNTHETIC: SPEL 0x0043dc40
// $CRT_CPP_Initializer
