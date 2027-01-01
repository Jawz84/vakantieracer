// Objects of type 21, which slow down by themselves. The file has no known name, so this one is ours, like
// the other names.
#include "../engine/object.h"

// FUNCTION: SPEL 0x0043fca0
int HandleType21(int object)
{
    g_objects[object].GetVelocity() *= 0.95f;
    g_objects[object].m_turnSpeed *= 0.95f;
    return 1;
}

// FUNCTION: SPEL 0x0043fd10
int CollideType21(int)
{
    return 1;
}

// SYNTHETIC: SPEL 0x0043fd20
// $CRT_CPP_Initializer
