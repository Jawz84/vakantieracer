// Objects of type 19, which let trash fly up when the player touches them. The file has no known name, so
// this one is ours, like the other names.
#include "../engine/object.h"
#include "particles.h"
#include "plr_car.h"
#include "tob_main.h"

// FUNCTION: SPEL 0x00440060
int HandleType19(int object)
{
    g_objects[object].GetVelocity() *= 0.9f;
    g_objects[object].m_turnSpeed *= 0.9f;
    int other = g_playerObject;
    switch (g_objects[object].m_state)
    {
    case 0:
        if (TouchesPlayer(object, &other))
        {
            StartTrash(object, object);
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

// FUNCTION: SPEL 0x00440130
int CollideType19(int)
{
    return 1;
}

// SYNTHETIC: SPEL 0x00440140
// $CRT_CPP_Initializer
