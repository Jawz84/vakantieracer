// The colors of the screen: from the palette or from 24 bits to what the screen wants. Defined in Pformat.cpp of
// Davilex's dxdraw library; the names are ours.
#ifndef PFORMAT_H
#define PFORMAT_H

extern int g_pixelFormat; // 0x00590804

void WriteColor(int color, int bits, void* pixel); // 0x00497100

#endif
