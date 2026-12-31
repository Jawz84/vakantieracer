// The view of the player during the race. These functions lie between cm_main.cpp and ev_cops.cpp, so
// the name of the file is a guess. init_player_camera is in the messages of the program, the other
// names are ours.
#include "cm_plr.h"

// GLOBAL: SPEL 0x004f65e0
int g_view = -1;

// The object that the camera of the race looks at.
// GLOBAL: SPEL 0x004f65e4
int g_cameraObject = -1;

// STUB: SPEL 0x004270b0
void SetView(int view)
{
}
