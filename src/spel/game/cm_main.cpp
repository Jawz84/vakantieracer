// The cameras of the race. Original file: RED\Game\prog\cm_main.cpp. The names are ours.
#include "cm_main.h"

// GLOBAL: SPEL 0x00519c58
RaceCameras g_raceCameras = {0};

// GLOBAL: SPEL 0x00519ca8
int g_cameraKind = 0;

// The comparison needs these stubs: without them the calls look the same. They lie between
// cm_main.cpp and ev_cops.cpp, so the file is a guess.
// STUB: SPEL 0x00426430
void SetCameraKind(int kind)
{
}
