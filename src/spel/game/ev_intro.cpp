// The flight of the camera before the race. The file has no known name, so this one is ours, like the other
// names.
#include <string> // the original has its start-up function here (0x00429f80)

#include "cm_plr.h"
#include "events.h"
#include "paths.h"
#include "plr_car.h"

int FindIntroPath();

// Starts the flight of the camera before the race, or the engines when there is no path for it.
// FUNCTION: SPEL 0x00429ee0
void StartIntro()
{
    int path = FindIntroPath();
    if (path != -1)
    {
        StartCameraPath(path);
        return;
    }
    StartAction(1, InitStartEngines, UpdateStartEngines, EndStartEngines);
    SetView(g_playerCar + 5);
}

// The first path of type 1, or -1.
// FUNCTION: SPEL 0x00429f20
int FindIntroPath()
{
    for (int i = 0; i < g_pathCount; i++)
        if (g_paths[i].m_type == 1)
            return i;
    return -1;
}

// SetGameState starts an action with the next three before the race.
// FUNCTION: SPEL 0x00429f50
void InitIntro()
{
    StartIntro();
}

// FUNCTION: SPEL 0x00429f60
int UpdateIntro()
{
    return 1;
}

// FUNCTION: SPEL 0x00429f70
void EndIntro()
{
}

// SYNTHETIC: SPEL 0x00429f80
// $CRT_CPP_Initializer
