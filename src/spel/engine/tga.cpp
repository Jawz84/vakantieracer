// Reads pictures from TGA files. Original file: C:\libraries\dx3d\Tga.cpp. The names are ours.
#include <stdio.h>
#include <windows.h>

#include <ddraw.h>

#include "../dxdraw/initlib.h"
#include "../dxdraw/pformat.h"
#include "../dxdraw/surface.h"

#define SOURCE "C:\\libraries\\dx3d\\Tga.cpp"

// In a TGA file.
const int TYPE_COLORS = 2;    // the colors themselves, not packed
const int FLAG_TOP_DOWN = 32; // the first row is the top one

FILE* OpenFileForReading(const char* name); // 0x004935d0
void CloseFile(FILE* file);                 // 0x00493740
void ReadPixelFormat();                     // 0x004972c0
void SetColorParts(DDPIXELFORMAT format);   // 0x00497410

extern int g_redLoss;   // 0x005907f4
extern int g_greenLoss; // 0x005907f8
extern int g_blueLoss;  // 0x005907fc

// Reads a picture into a new surface of the given kind. On a screen of 8 bits it only makes the first row black, once
// for each row of the file. Without a file the original returns a surface that is not set.
// FUNCTION: SPEL 0x0048d980
IDirectDrawSurface* LoadTga(const char* name, int* width, int* height, int capabilities, DDPIXELFORMAT* format)
{
    IDirectDrawSurface* surface;
    BYTE nameLength, hasPalette, type, skipped, bits, flags;
    WORD columns, rows;
    BYTE red, green, blue, alpha;
    BYTE* pixels;
    int i, row, step, pitch;
    Log("Rshift: %d, Rpos: %d\n", g_redLoss, g_redShift);
    Log("Gshift: %d, Gpos: %d\n", g_greenLoss, g_greenShift);
    Log("Bshift: %d, Bpos: %d\n", g_blueLoss, g_blueShift);
    SetColorParts(*format);
    FILE* file = OpenFileForReading(name);
    if (file)
    {
        Log("Reading TGA file\n");
        fread(&nameLength, 1, 1, file);
        fread(&hasPalette, 1, 1, file);
        if (hasPalette)
            FatalError("%s[%d] : TGA cannot be colormapped\n", SOURCE, 40);
        fread(&type, 1, 1, file);
        if (type != TYPE_COLORS)
            FatalError("%s[%d] : No RGB uncompressed TGA!(%d)\n", SOURCE, 46, type);
        // The palette, and the place of the picture.
        for (i = 0; i < 5; i++)
            fread(&skipped, 1, 1, file);
        for (i = 0; i < 4; i++)
            fread(&skipped, 1, 1, file);
        fread(&columns, 2, 1, file);
        fread(&rows, 2, 1, file);
        fread(&bits, 1, 1, file);
        fread(&flags, 1, 1, file);
        if (bits != 32 && bits != 24)
        {
            Log("ERROR: load_tga - not a 32 or 24 - bit TGA file(%d)\n", bits);
            return 0;
        }
        *width = columns;
        *height = rows;
        Log("creating surface %d,%d\n", *width, *height);
        surface = CreateSurface(*width, *height, capabilities, format);
        if ((flags & FLAG_TOP_DOWN) == FLAG_TOP_DOWN)
        {
            step = 1;
            row = 0;
        }
        else
        {
            step = -1;
            row = rows - 1;
        }
        RestoreSurface(surface);
        pixels = (BYTE*)LockSurface(surface, &pitch);
        for (int y = 0; y < rows; y++)
        {
            int index = 0;
            WORD* pixel = (WORD*)(pixels + row * pitch);
            for (int x = 0; x < columns; x++)
            {
                fread(&blue, 1, 1, file);
                fread(&green, 1, 1, file);
                fread(&red, 1, 1, file);
                if (bits == 32)
                    fread(&alpha, 1, 1, file);
                if (g_screenBits == 8)
                    pixels[index++] = 0;
                if (g_screenBits == 16)
                {
                    int color;
                    if (bits == 32 && (format->dwFlags & DDPF_ALPHAPIXELS))
                        color = ConvertColor((((((alpha << 8) | red) << 8) | green) << 8) | blue, 32);
                    else
                        color = ConvertColor((((blue << 8) | green) << 8) | red, 24);
                    *pixel++ = color;
                }
            }
            row += step;
        }
        UnlockSurface(surface, pixels);
        CloseFile(file);
        ReadPixelFormat();
    }
    return surface;
}
