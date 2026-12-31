// The colors of the screen: from the palette or from 24 bits to what the screen wants. Defined in Pformat.cpp of
// Davilex's dxdraw library; the names are ours.
#ifndef PFORMAT_H
#define PFORMAT_H

// How the pixels of a picture are changed when it is read. The log calls the first "none": they are copied.
enum PixelFormat
{
    PIXEL_FORMAT_NONE,
    PIXEL_FORMAT_16,
    PIXEL_FORMAT_24,
    PIXEL_FORMAT_24_TO_16 = 4
};

// How many bits each part of a color has on the screen, and how far it is moved up.
extern int g_redBits;     // 0x005907c4
extern int g_greenBits;   // 0x005907c8
extern int g_blueBits;    // 0x005907cc
extern int g_redShift;    // 0x005907f4
extern int g_greenShift;  // 0x005907f8
extern int g_blueShift;   // 0x005907fc
extern int g_pixelFormat; // 0x00590804

// Which bits of a pixel of the screen are which color.
extern int g_redMask;   // 0x005907d4
extern int g_greenMask; // 0x005907d8
extern int g_blueMask;  // 0x005907dc

int ConvertColor(int color, int bits);             // 0x00496f30
void WriteColor(int color, int bits, void* pixel); // 0x00497100

#endif
