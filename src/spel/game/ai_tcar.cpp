// What a car of the traffic does in a frame. The file has no known name, so this one is ours, like the
// other names.
#include "../engine/object.h"
#include "ai_traf.h"
#include "snd_main.h"

int HandleTraffic(int object); // 0x0040dbd0
void RollCar(int object);      // 0x00416a00
void PitchCar(int object);     // 0x00416b10

// FUNCTION: SPEL 0x004134a0
int HandleTrafficCar(int object)
{
    PitchCar(object);
    RollCar(object);
    HandleTraffic(object);
    PlayObjectSound(object, 1);
    for (int i = 0; i < g_objects[object].m_subObjectCount; i++)
        g_objectTypes[g_objects[object].GetSubObject(i)].UpdateMatrix();
    return 1;
}

// SYNTHETIC: SPEL 0x00413520
// $CRT_CPP_Initializer
