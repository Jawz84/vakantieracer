// The sounds. Original file: C:\libraries\dxdraw\Sound.cpp. The names are ours. The functions before
// 0x495600 lie between Rcpcx.cpp and it, so for these the file is a guess.
#include "sound.h"

// GLOBAL: SPEL 0x00590760
int g_soundBufferCount = 0;

// GLOBAL: SPEL 0x0059076c
SoundBuffer* g_soundBuffers = 0;

// GLOBAL: SPEL 0x00590788
int g_soundEnabled = 0;
