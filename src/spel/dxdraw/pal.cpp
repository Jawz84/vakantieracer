// The palette of the program, for a screen with 256 colors. Original file: C:\libraries\dxdraw\Pal.cpp. The names
// are ours.
#include "pal.h"

#include <windows.h>

#include <d3dtypes.h>
#include <ddraw.h>

#include "initlib.h"
#include "surface.h"

#define SOURCE "C:\\libraries\\dxdraw\\Pal.cpp"

void SetScreenPalette(int screen); // 0x00493e90

// GLOBAL: SPEL 0x00590438
IDirectDrawPalette* g_directDrawPalette = 0;

// GLOBAL: SPEL 0x0059043c
PALETTEENTRY* g_palette = 0;

// GLOBAL: SPEL 0x00590440
int g_paletteIsMade = 0;

// GLOBAL: SPEL 0x00590444
int g_ignorePalette = 0;

// FUNCTION: SPEL 0x00493dd0
int InitPalette()
{
    if (!g_paletteIsMade)
    {
        g_palette = (PALETTEENTRY*)LocalAlloc(LPTR, PALETTE_SIZE * sizeof(PALETTEENTRY));
        if (!g_palette)
            FatalError(" %s(%d) : error not enough memory to allocate a palette\n", SOURCE, 37);
        if (g_screenBits > 8)
        {
            Log(" %s(%d) : 16 bit screen mode -> ignore palette\n", SOURCE, 42);
            g_ignorePalette = 1;
            return 0;
        }
        HRESULT result = g_directDraw->CreatePalette(DDPCAPS_8BIT | DDPCAPS_ALLOW256, g_palette, &g_directDrawPalette, 0);
        if (result != DD_OK)
            FatalError(" %s(%d) : could not create a palette (%s)\n", SOURCE, 49, GetDirectDrawError(result));
        g_paletteIsMade = 1;
        SetScreenPalette(SCREEN_FRONT);
        SetScreenPalette(SCREEN_BACK);
        SetScreenPalette(SCREEN_BUFFER);
    }
    return 0;
}

// FUNCTION: SPEL 0x00493e90
void SetScreenPalette(int screen)
{
    HRESULT result;
    if (!g_ignorePalette)
    {
        if (!g_paletteIsMade)
            FatalError(" %s(%d) : palette was not initialized\n", SOURCE, 91);
        switch (screen)
        {
        case SCREEN_FRONT:
            RestoreSurface(g_frontSurface);
            result = g_frontSurface->SetPalette(g_directDrawPalette);
            if (result != DD_OK)
                FatalError(" %s(%d) : could not set the palette (%s)\n", SOURCE, 101, GetDirectDrawError(result));
            break;
        case SCREEN_BACK:
            RestoreSurface(g_backSurface);
            result = g_backSurface->SetPalette(g_directDrawPalette);
            if (result != DD_OK)
                FatalError(" %s(%d) : could not set the palette (%s)\n", SOURCE, 110, GetDirectDrawError(result));
            break;
        case SCREEN_BUFFER:
            RestoreSurface(g_bufferScreen);
            result = g_bufferScreen->SetPalette(g_directDrawPalette);
            if (result != DD_OK)
                FatalError(" %s(%d) : could not set the palette (%s)\n", SOURCE, 119, GetDirectDrawError(result));
            break;
        default:
            FatalError(" %s(%d) : unknown focus defined\n", SOURCE, 123);
            break;
        }
    }
}

// FUNCTION: SPEL 0x00493fb0
int SetPaletteColors(PALETTEENTRY* colors, int first, int count)
{
    if (!g_ignorePalette)
    {
        if (!g_paletteIsMade)
            FatalError(" %s(%d) : palette was not initialized\n", SOURCE, 151);
        if (first < 0)
            FatalError(" %s(%d) : illegal palette base entry (%d)\n", SOURCE, 155, first);
        if (first + count < 0 || first + count > PALETTE_SIZE)
            FatalError(" %s(%d) : trying to reference an illegal palette entry (%d)\n", SOURCE, 158, first + count);
        HRESULT result = g_directDrawPalette->SetEntries(0, first, count, colors);
        if (result != DD_OK)
            FatalError(" %s(%d) : could set entries (%s)\n", SOURCE, 162, GetDirectDrawError(result));
    }
    return 0;
}

// The message on an error is that of the function above.
// FUNCTION: SPEL 0x00494070
int GetPaletteColors(PALETTEENTRY* colors, int first, int count)
{
    if (!g_ignorePalette)
    {
        if (!g_paletteIsMade)
            FatalError(" %s(%d) : palette was not initialized\n", SOURCE, 190);
        if (first < 0)
            FatalError(" %s(%d) : illegal palette base entry (%d)\n", SOURCE, 193, first);
        if (first + count < 0 || first + count > PALETTE_SIZE)
            FatalError(" %s(%d) : trying to reference an illegal palette entry (%d)\n", SOURCE, 196, first + count);
        HRESULT result = g_directDrawPalette->GetEntries(0, first, count, colors);
        if (result != DD_OK)
            FatalError(" %s(%d) : could set entries (%s)\n", SOURCE, 200, GetDirectDrawError(result));
    }
    return 0;
}

// Sets the flags of the colors: 0, D3DPAL_READONLY or D3DPAL_RESERVED.
// FUNCTION: SPEL 0x00494130
void SetPaletteFlags(PALETTEENTRY* colors, int first, int count, int flags, int isShown)
{
    if (!g_ignorePalette)
    {
        if (!g_paletteIsMade)
            FatalError(" %s(%d) : palette was not initialized\n", SOURCE, 238);
        if (first < 0)
            FatalError(" %s(%d) : illegal palette base entry (%d)\n", SOURCE, 241, first);
        if (first + count < 0 || first + count > PALETTE_SIZE)
            FatalError(" %s(%d) : trying to reference an illegal palette entry (%d)\n", SOURCE, 244, first + count);
        if (flags != 0 && flags != D3DPAL_READONLY && flags != D3DPAL_RESERVED)
            FatalError(" %s(%d) : illegal flag value %d\n", SOURCE, 250, flags);
        for (int i = first; i < first + count; i++)
            colors[i].peFlags = flags;
        if (isShown)
            SetPaletteColors(colors, first, count);
    }
}
