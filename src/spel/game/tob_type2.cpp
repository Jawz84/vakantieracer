// Objects of type 2, which fly away. The file has no known name, so this one is ours, like the other names.
#include "../engine/object.h"
#include "snd_main.h"
#include "tob_main.h"

// FUNCTION: SPEL 0x0043fe20
int HandleType2(int object)
{
    switch (g_objects[object].m_state)
    {
    case 0:
        if (HitObject(object, 4.0f, 0.0f))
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

// SYNTHETIC: SPEL 0x0043fea0
// $CRT_CPP_Initializer
