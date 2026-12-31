// The palette of the program. From Davilex's dxdraw library; the names are ours.
#ifndef PAL_H
#define PAL_H

#include <windows.h>

#include <ddraw.h>

const int PALETTE_SIZE = 256;

extern IDirectDrawPalette* g_directDrawPalette; // 0x00590438
extern PALETTEENTRY* g_palette;                 // 0x0059043c

int SetPaletteColors(PALETTEENTRY* colors, int first, int count);                         // 0x00493fb0
int GetPaletteColors(PALETTEENTRY* colors, int first, int count);                         // 0x00494070
void SetPaletteFlags(PALETTEENTRY* colors, int first, int count, int flags, int isShown); // 0x00494130

#endif
