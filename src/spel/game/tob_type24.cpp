// Objects of type 24, which let leaves fly up when the player touches them. The file has no known name, so
// this one is ours, like the other names.
#include "../engine/object.h"
#include "particles.h"
#include "plr_car.h"
#include "tob_main.h"

// FUNCTION: SPEL 0x0043ed20
int HandleType24(int object)
{
    int other = g_playerObject;
    switch (g_objects[object].m_state)
    {
    case 0:
        if (TouchesPlayer(object, &other))
        {
            StartLeafs(g_playerObject, g_playerObject);
            g_objects[object].m_state = 1;
        }
        break;
    case 1:
        if (!TouchesPlayer(object, &other))
            g_objects[object].m_state = 0;
        break;
    }
    return 1;
}

// FUNCTION: SPEL 0x0043edb0
int CollideType24(int)
{
    return 1;
}

// SYNTHETIC: SPEL 0x0043edc0
// $CRT_CPP_Initializer
