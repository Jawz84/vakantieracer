// The sounds of the race. Defined in snd_main.cpp; the names are ours.
#ifndef SND_MAIN_H
#define SND_MAIN_H

#include "../sound_lib/csndeng.h"

extern CSndEngine g_sndEngine; // 0x0054d0b8

void SetSoundVolume();
void SetMusicVolume();
void SetObjectSound(int object, const char* name);
void PlayObjectSound(int object, int loop);
void PlaySoundAtObject(int object, int source, int loop);
void UpdateListener();
void StartMusic();
void StopMusic();

#endif
