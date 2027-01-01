// Objects of type 18, which fly away. The file has no known name, so this one is ours, like the other
// names.
#include "../engine/object.h"
#include "snd_main.h"
#include "tob_main.h"

// FUNCTION: SPEL 0x0043ec60
int HandleType18(int object)
{
    switch (g_objects[object].m_state)
    {
    case 0:
        if (HitObject(object, 8.0f, 1.0f))
            PlayObjectSound(object, 0);
        break;
    case 1:
        FlyObject(object, 1024, 4.0f);
        break;
    case 3:
        RollObject(object, 1024);
        break;
    }
    return 1;
}

// FUNCTION: SPEL 0x0043ece0
int CollideType18(int)
{
    return 1;
}

// SYNTHETIC: SPEL 0x0043ecf0
// $CRT_CPP_Initializer
