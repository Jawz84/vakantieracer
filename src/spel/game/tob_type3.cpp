// Objects of type 3, which fly away. The file has no known name, so this one is ours, like the other names.
#include "../engine/object.h"
#include "snd_main.h"
#include "tob_main.h"

// FUNCTION: SPEL 0x00440450
int HandleType3(int object)
{
    switch (g_objects[object].m_state)
    {
    case 0:
        if (HitObject(object, 4.2f, 0.0f))
            PlayObjectSound(object, 0);
        break;
    case 1:
        FlyObject(object, 1024, 2.0f);
        break;
    case 3:
        RollObject(object, 1024);
        break;
    }
    return 1;
}

// SYNTHETIC: SPEL 0x004404d0
// $CRT_CPP_Initializer
