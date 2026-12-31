// The colors of the screen. Original file: C:\libraries\dxdraw\Pformat.cpp. The names are ours.
#include "pformat.h"

#include "initlib.h"
#include "pal.h"
#include "surface.h"

#define SOURCE "C:\\libraries\\dxdraw\\Pformat.cpp"

// The color of pictures that is not drawn: its number in their palette, and its parts as they are on the screen.
// In rcpcx.cpp.
extern int g_pictureTransparentIndex; // 0x0050c200
extern int g_transparentRed;          // 0x00590748
extern int g_transparentGreen;        // 0x0059074c
extern int g_transparentBlue;         // 0x00590750

// GLOBAL: SPEL 0x005907a0
DDPIXELFORMAT g_screenFormat = {0};

// GLOBAL: SPEL 0x005907c0
int g_pixelFormatIsReady = 0;

// GLOBAL: SPEL 0x005907c4
int g_redBits = 0;

// GLOBAL: SPEL 0x005907c8
int g_greenBits = 0;

// GLOBAL: SPEL 0x005907cc
int g_blueBits = 0;

// GLOBAL: SPEL 0x005907d0
int g_alphaBits = 0;

// GLOBAL: SPEL 0x005907d4
int g_redMask = 0;

// GLOBAL: SPEL 0x005907d8
int g_greenMask = 0;

// GLOBAL: SPEL 0x005907dc
int g_blueMask = 0;

// GLOBAL: SPEL 0x005907e0
int g_alphaMask = 0;

// GLOBAL: SPEL 0x005907e4
int g_redLoss = 0;

// GLOBAL: SPEL 0x005907e8
int g_greenLoss = 0;

// GLOBAL: SPEL 0x005907ec
int g_blueLoss = 0;

// GLOBAL: SPEL 0x005907f0
int g_alphaLoss = 0;

// GLOBAL: SPEL 0x005907f4
int g_redShift = 0;

// GLOBAL: SPEL 0x005907f8
int g_greenShift = 0;

// GLOBAL: SPEL 0x005907fc
int g_blueShift = 0;

// GLOBAL: SPEL 0x00590800
int g_alphaShift = 0;

// GLOBAL: SPEL 0x00590804
int g_pixelFormat = 0;

// GLOBAL: SPEL 0x00590808
int g_darkColors = 0;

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

#define RED(color) ((color) & 0xff)
#define GREEN(color) (((color) >> 8) & 0xff)
#define BLUE(color) (((color) >> 16) & 0xff)

inline void Darken(int& part)
{
    if (g_darkColors)
        part = part * part / 256;
}

inline int IsTransparent(int color)
{
    return RED(color) == RED(g_transparentColor) && GREEN(color) == GREEN(g_transparentColor) &&
        BLUE(color) == BLUE(g_transparentColor);
}

// Gives a color of 24 bits in the format of the screen. The transparent color stays the transparent color; another
// color that would become the same gets a little less red.
// FUNCTION: SPEL 0x00496c60
int ConvertColor24(int color)
{
    if (!g_pixelFormatIsReady)
        FatalError(" %s(%d) : error please use get_xvga_pixel_format first\n", SOURCE, 233);
    switch (g_screenBits)
    {
    case 8:
        FatalError("%s (%d): Translation from 24 bits to 8 bit palettized not supported.\n", SOURCE, 242);
        break;
    case 16:
    case 24:
        int red, green, blue;
        if (color == g_transparentColor)
        {
            red = g_transparentRed;
            green = g_transparentGreen;
            blue = g_transparentBlue;
        }
        else
        {
            red = RED(color);
            Darken(red);
            red >>= g_redLoss;
            green = GREEN(color);
            Darken(green);
            green >>= g_greenLoss;
            blue = BLUE(color);
            Darken(blue);
            blue >>= g_blueLoss;
        }
        if (red == g_transparentRed && green == g_transparentGreen && blue == g_transparentBlue &&
            color != g_transparentColor)
        {
            if (red)
                red--;
            else
                red = 1;
        }
        color = (red << g_redShift) + (green << g_greenShift) + (blue << g_blueShift);
        break;
    }
    return color;
}

// The same for a color of 32 bits, with its alpha. Here it is the transparent color itself that gets less red,
// not the other colors that become the same.
// FUNCTION: SPEL 0x00496da0
int ConvertColor32(int color)
{
    if (!g_pixelFormatIsReady)
        FatalError(" %s(%d) : error please use get_xvga_pixel_format first\n", SOURCE, 332);
    switch (g_screenBits)
    {
    case 8:
        FatalError("%s (%d): Translation from 24 bits to 8 bit palettized not supported.\n", SOURCE, 341);
        break;
    case 16:
    case 24:
        int red, green, blue, alpha;
        if (IsTransparent(color))
        {
            red = g_transparentRed;
            green = g_transparentGreen;
            blue = g_transparentBlue;
            alpha = 0;
        }
        else
        {
            red = RED(color);
            Darken(red);
            red >>= g_redLoss;
            green = GREEN(color);
            Darken(green);
            green >>= g_greenLoss;
            blue = BLUE(color);
            Darken(blue);
            blue >>= g_blueLoss;
            alpha = (DWORD)color >> 24 >> g_alphaLoss;
        }
        if (red == g_transparentRed && green == g_transparentGreen && blue == g_transparentBlue && IsTransparent(color))
        {
            if (red)
                red--;
            else
                red = 1;
        }
        color = (red << g_redShift) + (green << g_greenShift) + (blue << g_blueShift) + (alpha << g_alphaShift);
        break;
    }
    return color;
}

// Gives a color with this many bits in the format of the screen. With 8 bits it is a number in the palette.
// FUNCTION: SPEL 0x00496f30
int ConvertColor(int color, int bits)
{
    if (!g_pixelFormatIsReady)
        FatalError(" %s(%d) : error please use get_xvga_pixel_format first\n", SOURCE, 423);
    switch (bits)
    {
    case 8:
        if (g_screenBits == 8)
            return color;
        else if (g_screenBits == 16)
        {
            int red = g_palette[color].peRed;
            Darken(red);
            int green = g_palette[color].peGreen;
            Darken(green);
            int blue = g_palette[color].peBlue;
            Darken(blue);
            red >>= g_redLoss;
            green >>= g_greenLoss;
            blue >>= g_blueLoss;
            if (color != g_pictureTransparentIndex && red == g_transparentRed && green == g_transparentGreen &&
                blue == g_transparentBlue)
                red = g_transparentRed + 1;
            return (red << g_redShift) + (green << g_greenShift) + (blue << g_blueShift);
        }
        else if (g_screenBits == 24)
            return (((g_palette[color].peRed << 8) | g_palette[color].peGreen) << 8) | g_palette[color].peBlue;
        break;
    case 16:
        if (g_screenBits == 8)
        {
            FatalError("not yet supported\n");
            return color;
        }
        else if (g_screenBits == 16)
            return color;
        else if (g_screenBits == 24)
            return color;
        break;
    case 24:
        return (short)ConvertColor24(color);
    case 32:
        return (short)ConvertColor32(color);
    }
    return 0;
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

// Finds where a part of the color lies in a pixel, and how many bits it has, and keeps that.
#define SET_COLOR_PART(PART_MASK, MASK, LOSS, SHIFT, BITS, COUNT) \
    { \
        int mask = PART_MASK; \
        int shift; \
        for (shift = 0; !(mask & 1); shift++) \
            mask >>= 1; \
        SHIFT = shift; \
        for (COUNT = 0; mask & 1; COUNT++) \
            mask >>= 1; \
        BITS = COUNT; \
        LOSS = 8 - COUNT; \
        MASK = PART_MASK; \
    }

// Asks DirectDraw how the screen keeps its colors.
// FUNCTION: SPEL 0x004972c0
void ReadPixelFormat()
{
    int count;
    RestoreSurface(g_frontSurface);
    memset(&g_screenFormat, 0, sizeof(g_screenFormat));
    g_screenFormat.dwSize = sizeof(g_screenFormat);
    int error = g_frontSurface->GetPixelFormat(&g_screenFormat);
    if (error)
        FatalError(" %s(%d) : unable to get pixelformat (%s).", SOURCE, 612, GetDirectDrawError(error));
    if (g_screenFormat.dwFlags & DDPF_PALETTEINDEXED8)
    {
        g_pixelFormatIsReady = 1;
        g_pixelFormat = PIXEL_FORMAT_NONE;
        return;
    }
    SET_COLOR_PART(g_screenFormat.dwRBitMask, g_redMask, g_redLoss, g_redShift, g_redBits, count)
    SET_COLOR_PART(g_screenFormat.dwGBitMask, g_greenMask, g_greenLoss, g_greenShift, g_greenBits, count)
    SET_COLOR_PART(g_screenFormat.dwBBitMask, g_blueMask, g_blueLoss, g_blueShift, g_blueBits, count)
    g_pixelFormatIsReady = 1;
}

// The same for another format than the screen's, with the alpha if it has that.
// FUNCTION: SPEL 0x00497410
void SetColorParts(DDPIXELFORMAT format)
{
    int red, green, blue, alpha = 0;
    if (format.dwFlags & DDPF_PALETTEINDEXED8)
        return;
    SET_COLOR_PART(format.dwRBitMask, g_redMask, g_redLoss, g_redShift, g_redBits, red)
    SET_COLOR_PART(format.dwGBitMask, g_greenMask, g_greenLoss, g_greenShift, g_greenBits, green)
    SET_COLOR_PART(format.dwBBitMask, g_blueMask, g_blueLoss, g_blueShift, g_blueBits, blue)
    if (format.dwFlags & DDPF_ALPHAPIXELS)
    {
        SET_COLOR_PART(format.dwRGBAlphaBitMask, g_alphaMask, g_alphaLoss, g_alphaShift, g_alphaBits, alpha)
        Log(" RGBA: %d:%d:%d:%d\n", red, green, blue, alpha);
    }
    else
    {
        g_alphaShift = 32;
        g_alphaBits = 0;
        g_alphaLoss = 0;
        g_alphaMask = 0;
        Log(" RGB: %d:%d:%d\n", red, green, blue);
    }
}
