// The fonts of the game. Original file: RED\Game\prog\gfx_asci.cpp. The names are ours.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include "../dxdraw/clipblit.h"
#include "../dxdraw/initlib.h"
#include "gfx_asci.h"
#include "settings.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\gfx_asci.cpp"

// The fonts for 256 colors, then the ones for high color.
// GLOBAL: SPEL 0x004f7010
Font g_fonts[RESOLUTION_COUNT][FONT_COUNT] = {
    {
        {"lo_fnt3.fnt"},
        {"lomid.fnt"},
        {"logeel.fnt"},
        {"lo_geld.fnt"},
        {"lo_vlag.fnt"},
        {"lo_bts.fnt"},
        {"lo_fnt1.fnt"},
        {"marc10.fnt"},
        {"slider13.fnt"},
        {"slider15.fnt"},
        {"lo_fnt1.fnt"},
        {"lo_fnt2.fnt"},
        {"lo_fnt4.fnt"},
        {"lo_fnt1.fnt"},
        {"lo_fnt8.fnt"},
        {"lo_fnt9.fnt"},
        {"lo_fnt1.fnt"},
    },
    {
        {"olfnt03.fnt"},
        {"himid.fnt"},
        {"higeel.fnt"},
        {"hi_geld.fnt"},
        {"hi_vlag.fnt"},
        {"hi_bts.fnt"},
        {"olfnt07.fnt"},
        {"marc10.fnt"},
        {"slider13.fnt"},
        {"slider15.fnt"},
        {"olfnt01.fnt"},
        {"olfnt02.fnt"},
        {"olfnt04.fnt"},
        {"olfnt06.fnt"},
        {"olfnt08.fnt"},
        {"olfnt09.fnt"},
        {"lo_fnt1.fnt"},
    },
};

// GLOBAL: SPEL 0x0051a798
int g_fontResolution = 0;

// FUNCTION: SPEL 0x0042a540
int CheckFontIndex(int index)
{
    if (index < 0 || index >= FONT_COUNT)
        FatalError("%s (%d) Incorrect font index: %d", SOURCE, 75, index);
    return index;
}

// FUNCTION: SPEL 0x0042a570
int CheckResolutionIndex(int index)
{
    if (index < 0 || index >= RESOLUTION_COUNT)
        FatalError("%s (%d) Incorrect resolution index: %d", SOURCE, 97, index);
    return index;
}

// FUNCTION: SPEL 0x0042a5a0
void SetSpacing(Font* font, int paletteSpacing, int spacing)
{
    SetFont(font);
    if (g_isPaletteMode)
        SetFontSpacing(paletteSpacing, 0);
    else
        SetFontSpacing(spacing, 0);
}

// FUNCTION: SPEL 0x0042a5e0
void LoadFonts()
{
    g_fontResolution = !g_isPaletteMode;
    for (int i = 0; i < FONT_COUNT; i++)
        if (LoadFont(GET_FONT(i)) == FONT_NOT_FOUND)
            FatalError("%s (%d): Cannot open font file! Index = %d", SOURCE, 153, i);
    SetSpacing(GET_FONT(2), -4, -4);
    SetSpacing(GET_FONT(6), 0, -2);
    SetSpacing(GET_FONT(3), -3, -4);
    SetSpacing(GET_FONT(5), -2, -4);
    SetSpacing(GET_FONT(10), 0, -2);
    SetSpacing(GET_FONT(11), -1, -4);
    SetSpacing(GET_FONT(12), 0, -3);
    SetSpacing(GET_FONT(13), 0, -2);
    SetSpacing(GET_FONT(0), -2, -8);
    SetSpacing(GET_FONT(14), -5, -14);
    SetSpacing(GET_FONT(15), -1, -2);
    SetSpacing(GET_FONT(16), 0, 0);
    if (!g_resolution)
        SetOnEvenColumns(0);
}
