// The sounds of the race. Defined in snd_main.cpp; the names are ours.
#ifndef SND_MAIN_H
#define SND_MAIN_H

#include "../sound_lib/csndeng.h"

extern CSndEngine g_sndEngine; // 0x0054d0b8

void PlayObjectSound(int object, int loop);

#endif
