// Objects of type 20, which let mail fly up when the player touches them. The file has no known name, so
// this one is ours, like the other names.
#include "../engine/object.h"
#include "particles.h"
#include "plr_car.h"
#include "tob_main.h"

// FUNCTION: SPEL 0x0043edf0
int HandleType20(int object)
{
    g_objects[object].GetVelocity() *= 0.9f;
    g_objects[object].m_turnSpeed *= 0.9f;
    int other = g_playerObject;
    switch (g_objects[object].m_state)
    {
    case 0:
        if (TouchesPlayer(object, &other))
        {
            StartMail(object, object);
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

// FUNCTION: SPEL 0x0043eec0
int CollideType20(int)
{
    return 1;
}

// SYNTHETIC: SPEL 0x0043eed0
// $CRT_CPP_Initializer
