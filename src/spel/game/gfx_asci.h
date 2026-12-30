// The fonts of the game. Defined in gfx_asci.cpp; the names are ours.
#ifndef GFX_ASCI_H
#define GFX_ASCI_H

#include "../dxdraw/ascii.h"

const int FONT_COUNT = 17;
const int RESOLUTION_COUNT = 2;

extern Font g_fonts[RESOLUTION_COUNT][FONT_COUNT]; // 0x004f7010
extern int g_fontResolution;                       // 0x0051a798

int CheckFontIndex(int index);       // 0x0042a540
int CheckResolutionIndex(int index); // 0x0042a570

// Not an inline function: that gives other code.
#define GET_FONT(index) (&g_fonts[CheckResolutionIndex(g_fontResolution)][CheckFontIndex(index)])

#endif
