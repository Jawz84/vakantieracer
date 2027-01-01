// Objects of type 23, which let birds fly up when the player touches them. The file has no known name, so
// this one is ours, like the other names.
#include "../engine/object.h"
#include "particles.h"
#include "plr_car.h"
#include "tob_main.h"

// FUNCTION: SPEL 0x0043cf70
int HandleType23(int object)
{
    int other = g_playerObject;
    switch (g_objects[object].m_state)
    {
    case 0:
        if (TouchesPlayer(object, &other))
        {
            StartBirds(object, g_playerObject);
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

// FUNCTION: SPEL 0x0043d000
int CollideType23(int)
{
    return 1;
}

// SYNTHETIC: SPEL 0x0043d010
// $CRT_CPP_Initializer
