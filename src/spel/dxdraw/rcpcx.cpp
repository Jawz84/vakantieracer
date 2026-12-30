// Pictures in PCX files. Original file: C:\libraries\dxdraw\Rcpcx.cpp. 0x00494210 lies between Pal.cpp and it.
// The names are ours.
#include <stdio.h>

#include "initlib.h"
#include "pal.h"

#define SOURCE "C:\\libraries\\dxdraw\\Rcpcx.cpp"

const int ERROR_FILE_OPEN = 1000;

int SeekFile(FILE* file, int offset, int origin); // 0x00493470
FILE* OpenFileForReading(const char* name);        // 0x004935d0
void CloseFile(FILE* file);                        // 0x00493740

// The number of the color in a picture that is not drawn. That is a guess: ReadPalette keeps the other colors
// different from it.
// GLOBAL: SPEL 0x0050c200
int g_pictureTransparentIndex = 254;

// GLOBAL: SPEL 0x0050c204
int g_changeSameColors = 1;

// The parts of that color on the screen.
// GLOBAL: SPEL 0x00590748
int g_transparentRed = 0;

// GLOBAL: SPEL 0x0059074c
int g_transparentGreen = 0;

// GLOBAL: SPEL 0x00590750
int g_transparentBlue = 0;

// Reads the palette at the end of a PCX file.
// FUNCTION: SPEL 0x00494210
int LoadPalette(const char* path, int isShown)
{
    unsigned char colors[PALETTE_SIZE * 3];
    FILE* file = OpenFileForReading(path);
    if (!file)
        return ERROR_FILE_OPEN;
    SeekFile(file, -PALETTE_SIZE * 3, SEEK_END);
    fread(colors, PALETTE_SIZE * 3, 1, file);
    if (ferror(file))
        FatalError(" %s(%d) : error reading\n", SOURCE, 265);
    for (int i = 0; i < PALETTE_SIZE; i++)
    {
        g_palette[i].peRed = colors[i * 3];
        g_palette[i].peGreen = colors[i * 3 + 1];
        g_palette[i].peBlue = colors[i * 3 + 2];
    }
    if (isShown)
        SetPaletteColors(g_palette, 0, PALETTE_SIZE);
    CloseFile(file);
    return 0;
}

// Does the same for a file that is open, and gives the caller the colors as well. The transparent color becomes the
// one of the screen, and another color that is equal to it gets a little more red.
// FUNCTION: SPEL 0x004942f0
int ReadPalette(FILE* file, unsigned char* colors)
{
    int red;
    int green;
    int blue;
    int i;
    SeekFile(file, -PALETTE_SIZE * 3, SEEK_END);
    fread(colors, PALETTE_SIZE * 3, 1, file);
    if (ferror(file))
        FatalError(" %s(%d) : error reading\n", SOURCE, 292);
    for (i = 0; i < PALETTE_SIZE; i++)
    {
        g_palette[i].peRed = colors[i * 3];
        g_palette[i].peGreen = colors[i * 3 + 1];
        g_palette[i].peBlue = colors[i * 3 + 2];
        if (i == g_pictureTransparentIndex)
        {
            colors[i * 3] = g_transparentRed;
            g_palette[i].peRed = g_transparentRed;
            colors[i * 3 + 1] = g_transparentGreen;
            g_palette[i].peGreen = g_transparentGreen;
            colors[i * 3 + 2] = g_transparentBlue;
            g_palette[i].peBlue = g_transparentBlue;
            red = g_palette[i].peRed;
            green = g_palette[i].peGreen;
            blue = g_palette[i].peBlue;
        }
    }
    if (g_changeSameColors)
    {
        for (i = 0; i < PALETTE_SIZE; i++)
        {
            if (i != g_pictureTransparentIndex && red == g_palette[i].peRed && green == g_palette[i].peGreen &&
                blue == g_palette[i].peBlue)
            {
                g_palette[i].peRed = g_transparentRed + 1;
                colors[i * 3] = g_transparentRed + 1;
            }
        }
    }
    return 0;
}
