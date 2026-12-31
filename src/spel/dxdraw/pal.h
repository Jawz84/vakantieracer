// The palette of the program. From Davilex's dxdraw library; the names are ours.
#ifndef PAL_H
#define PAL_H

#include <windows.h>

const int PALETTE_SIZE = 256;

extern PALETTEENTRY* g_palette; // 0x0059043c

int SetPaletteColors(PALETTEENTRY* colors, int first, int count); // 0x00493fb0

#endif
