// The speed cameras along the road. The file has no known name, so this one is ours, like the other names.
#include "../engine/ifc_main.h"
#include "../engine/object.h"
#include "../engine/rd_main.h"
#include "../engine/waypoint.h"
#include "events.h"
#include "plr_car.h"
#include "snd_main.h"
#include "tob_main.h"

// The speed cameras that the player has knocked down.
// GLOBAL: SPEL 0x0054d338
int g_camerasKnockedDown = 0;

void RemoveSpeedCamera(int object);

// A speed camera that is knocked down no longer works, and counts for a bonus.
// FUNCTION: SPEL 0x0043dc70
int HandleSpeedCamera(int object)
{
    switch (g_objects[object].m_state)
    {
    case 0:
        if (HitObject(object, 8.0f, 0.0f))
        {
            RemoveSpeedCamera(object);
            PlayObjectSound(object, 0);
            g_message = 51;
            g_camerasKnockedDown++;
        }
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

// FUNCTION: SPEL 0x0043dd10
void RemoveSpeedCamera(int object)
{
    int chunk = g_objects[object].m_chunk;
    if (chunk < 0 || chunk > g_chunkCount)
        chunk = g_objects[g_playerObject].m_chunk;
    // The count uses the argument again: with a variable of its own the function does not match.
    for (object = 0; object < 20; object++)
    {
        int index = WrapChunk(chunk + object);
        int trigger = g_chunks[g_chunkOrder[index]].m_triggers[0];
        int oppositeTrigger = g_chunks[g_chunkOrder[index]].m_triggers[1];
        if (trigger == 1)
            g_chunks[g_chunkOrder[index]].m_triggers[0] = 0;
        if (oppositeTrigger == 1)
            g_chunks[g_chunkOrder[index]].m_triggers[1] = 0;
    }
}

// SYNTHETIC: SPEL 0x0043ddc0
// $CRT_CPP_Initializer
