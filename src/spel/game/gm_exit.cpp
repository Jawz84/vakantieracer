// What is released at the end of the game. The functions lie between gm_clock.cpp and Gm_ini.cpp in a file of their
// own. The name of the file is a guess that keeps this place. The names are ours.
#include <iostream>

// GLOBAL: SPEL 0x0054b8f1
// _Ios_init

// GLOBAL: SPEL 0x0054b8f0
// _Wios_init

#include "../dxdraw/initlib.h"

void ExitAnimations(); // 0x004505f0

// FUNCTION: SPEL 0x004358c0
void ReleaseAnimations()
{
    Log("release_anim_config\n");
    ExitAnimations();
}
