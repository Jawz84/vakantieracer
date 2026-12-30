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

extern int g_pixelFormat; // 0x00590804

int ConvertColor(int color, int bits);             // 0x00496f30
void WriteColor(int color, int bits, void* pixel); // 0x00497100

#endif
