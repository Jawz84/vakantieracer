// Objects of type 22, which fly away and let paper fly up. The file has no known name, so this one is ours,
// like the other names.
#include "../engine/object.h"
#include "particles.h"
#include "plr_car.h"
#include "snd_main.h"
#include "tob_main.h"

// FUNCTION: SPEL 0x0043fd50
int HandleType22(int object)
{
    switch (g_objects[object].m_state)
    {
    case 0:
        if (HitObject(object, 3.5f, 0.0f))
        {
            StartPaper(object, g_playerObject);
            PlayObjectSound(object, 0);
        }
        break;
    case 1:
        FlyObject(object, 1024, 4.2f);
        break;
    case 3:
        RollObject(object, 1024);
        break;
    }
    return 1;
}

// FUNCTION: SPEL 0x0043fde0
int CollideType22(int)
{
    return 1;
}

// SYNTHETIC: SPEL 0x0043fdf0
// $CRT_CPP_Initializer
