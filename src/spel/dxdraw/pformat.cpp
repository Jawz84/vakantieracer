// The colors of the screen. Original file: C:\libraries\dxdraw\Pformat.cpp. The names are ours.
#include "pformat.h"

#include "initlib.h"
#include "pal.h"

#define SOURCE "C:\\libraries\\dxdraw\\Pformat.cpp"

// GLOBAL: SPEL 0x005907c0
int g_pixelFormatIsReady = 0;

// GLOBAL: SPEL 0x005907c8
int g_greenBits = 0;

// GLOBAL: SPEL 0x005907cc
int g_blueBits = 0;

// GLOBAL: SPEL 0x005907d4
int g_redMask = 0;

// GLOBAL: SPEL 0x005907d8
int g_greenMask = 0;

// GLOBAL: SPEL 0x005907dc
int g_blueMask = 0;

// GLOBAL: SPEL 0x005907e4
int g_redLoss = 0;

// GLOBAL: SPEL 0x005907e8
int g_greenLoss = 0;

// GLOBAL: SPEL 0x005907ec
int g_blueLoss = 0;

// GLOBAL: SPEL 0x005907f4
int g_redShift = 0;

// GLOBAL: SPEL 0x005907f8
int g_greenShift = 0;

// GLOBAL: SPEL 0x005907fc
int g_blueShift = 0;

// GLOBAL: SPEL 0x00590804
int g_pixelFormat = 0;

// GLOBAL: SPEL 0x00590808
int g_darkColors = 0;

int ConvertColor24(int color); // 0x00496c60

// FUNCTION: SPEL 0x00496c40
void SetPixelFormat(int format)
{
    g_pixelFormat = format;
}

// With 1, ConvertColor24 and ConvertColor make each part of a color darker: its square divided by 256.
// FUNCTION: SPEL 0x00496c50
void SetDarkColors(int isDark)
{
    g_darkColors = isDark;
}

// Writes the color at the pixel, in the format of the screen.
// FUNCTION: SPEL 0x00497100
void WriteColor(int color, int bits, void* pixel)
{
    if (!g_pixelFormatIsReady)
        FatalError(" %s(%d) : error please use get_xvga_pixel_format first\n", SOURCE, 509);
    switch (bits)
    {
    case 8:
        if (g_screenBits == 8)
            *(unsigned char*)pixel = color;
        else if (g_screenBits == 16)
        {
            unsigned short red = (unsigned char)(g_palette[color].peRed >> g_redLoss);
            unsigned short green = (unsigned char)(g_palette[color].peGreen >> g_greenLoss);
            unsigned short blue = (unsigned char)(g_palette[color].peBlue >> g_blueLoss);
            *(unsigned short*)pixel = (blue << g_blueShift) + (green << g_greenShift) + (red << g_redShift);
        }
        else if (g_screenBits == 24)
        {
            ((unsigned char*)pixel)[2] = g_palette[color].peRed;
            ((unsigned char*)pixel)[1] = g_palette[color].peGreen;
            ((unsigned char*)pixel)[0] = g_palette[color].peBlue;
        }
        break;
    case 16:
        if (g_screenBits == 8)
            FatalError("not yet supported\n");
        else if (g_screenBits == 16)
            *(unsigned short*)pixel = color;
        else if (g_screenBits == 24)
        {
            unsigned char red = (color & g_redMask) >> g_redShift;
            unsigned char green = (color & g_greenMask) >> g_greenShift;
            unsigned char blue = (color & g_blueMask) >> g_blueShift;
            ((unsigned char*)pixel)[2] = red << g_redLoss;
            ((unsigned char*)pixel)[1] = green << g_greenLoss;
            ((unsigned char*)pixel)[0] = blue << g_blueLoss;
        }
        break;
    case 24:
        if (g_screenBits == 16)
            *(unsigned short*)pixel = ConvertColor24(color);
        else
            FatalError("%s (%d): Translation from 24 bits to % bits not supported.\n", SOURCE, 575, g_screenBits);
        break;
    }
}
