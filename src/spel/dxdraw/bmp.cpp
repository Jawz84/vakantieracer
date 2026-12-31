// Writes the screen to a file. Original file: C:\libraries\dxdraw\Bmp.cpp. The name save_bmp is original, the
// others are ours.
#include <stdio.h>
#include <windows.h>

#include "initlib.h"
#include "pformat.h"
#include "surface.h"

// How far each part of a color has to move up to fill 8 bits.
extern int g_redLoss;   // 0x005907e4
extern int g_greenLoss; // 0x005907e8
extern int g_blueLoss;  // 0x005907ec

void ReadPixelFormat(); // 0x004972c0

// GLOBAL: SPEL 0x00590f10
static BITMAPFILEHEADER g_fileHeader;

// GLOBAL: SPEL 0x00590f20
static BITMAPINFOHEADER g_infoHeader;

// Works for a screen of 16 bits. UnlockSurface gets another address than LockSurface gave; the original does that.
// FUNCTION: SPEL 0x0049b930
void save_bmp(int, const char* path)
{
    FILE* file = fopen(path, "wb");
    if (!file)
        FatalError(" %s(%d) : (save_bmp) can't create file %s.", "C:\\libraries\\dxdraw\\Bmp.cpp", 63, path);

    g_fileHeader.bfType = 'B' | 'M' << 8;
    g_fileHeader.bfReserved1 = 0;
    g_fileHeader.bfReserved2 = 0;
    g_fileHeader.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
    g_fileHeader.bfSize = g_screenWidth * g_screenHeight * 3 + sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
    g_infoHeader.biSize = sizeof(BITMAPINFOHEADER);
    g_infoHeader.biWidth = g_screenWidth;
    g_infoHeader.biHeight = g_screenHeight;
    g_infoHeader.biPlanes = 1;
    g_infoHeader.biBitCount = 24;
    g_infoHeader.biCompression = BI_RGB;
    g_infoHeader.biSizeImage = 0;
    g_infoHeader.biXPelsPerMeter = 0;
    g_infoHeader.biYPelsPerMeter = 0;
    g_infoHeader.biClrUsed = 0;
    g_infoHeader.biClrImportant = 0;
    fwrite(&g_fileHeader, 1, sizeof(g_fileHeader), file);
    fwrite(&g_infoHeader, 1, sizeof(g_infoHeader), file);

    ReadPixelFormat();
    int pitch;
    unsigned char* line = (unsigned char*)LockSurface(g_frontSurface, &pitch);
    line += (g_screenHeight - 1) * pitch;
    for (int y = 0; y < g_screenHeight; y++)
    {
        unsigned short* pixel = (unsigned short*)line;
        for (int x = 0; x < g_screenWidth; x++)
        {
            unsigned short color = *pixel;
            unsigned char red = (color & g_redMask) >> (g_greenBits + g_blueBits) << g_redLoss;
            unsigned char green = (color & g_greenMask) >> g_blueBits << g_greenLoss;
            unsigned char blue = (color & g_blueMask) << g_blueLoss;
            fwrite(&blue, 1, 1, file);
            fwrite(&green, 1, 1, file);
            fwrite(&red, 1, 1, file);
            pixel++;
        }
        line -= pitch;
    }
    UnlockSurface(g_frontSurface, line);
    fclose(file);
}
