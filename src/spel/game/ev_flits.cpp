// The finish and the flash of a speed camera. Original file: RED\Game\prog\ev_flits.cpp. The ones
// before 0x00428c90 lie between ev_cops.cpp and it, and those after 0x00428da0 between it and
// ev_g_ovr.cpp, so for these the file is a guess. The names are ours.
#include "../dxdraw/clipblit.h"
#include "../dxdraw/inifile.h"
#include "../dxdraw/initlib.h"
#include "../dxdraw/pal.h"
#include "../dxdraw/pformat.h"
#include "../dxdraw/surface.h"
#include "../engine/camera.h"
#include "../engine/d3dev.h"
#include "../engine/object.h"
#include "../engine/rd_main.h"
#include "../engine/waypoint.h"
#include "cm_main.h"
#include "events.h"
#include "gfx_flag.h"
#include "gm_body.h"
#include "plr_car.h"
#include "plr_main.h"
#include "settings.h"
#include "tob_main.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\ev_flits.cpp"

// GLOBAL: SPEL 0x004f6840
int g_finishStart = -1;

// GLOBAL: SPEL 0x00519d00
int g_isFinishTextShown = 0;

// GLOBAL: SPEL 0x00519d04
PALETTEENTRY g_flashPalette[256];

// GLOBAL: SPEL 0x0051a104
int g_flashFrame;

// GLOBAL: SPEL 0x00563a2c
int g_finishText = 0;

void ClearScreen(int screen, int color); // 0x00492390

// The camera waits further along the road and looks at the player.
// FUNCTION: SPEL 0x00428920
void InitFinish()
{
    int camera = g_raceCameras.m_numbers[FINISH_CAMERA];
    g_cameras[camera].LockTarget(g_objects[g_playerObject].m_type, Vector3(0.0f, 20.0f, 0.0f));
    Vector3 position = g_chunks[g_chunkOrder[g_objects[g_playerObject].m_chunk + 3]].m_position;
    position.y += 40.0f;
    g_cameras[camera].SetPosition(position);
    g_cameras[camera].Update();
    SetCameraKind(FINISH_CAMERA);
    PlaySample("FINISH_JUICHEN", 0);
}

// Waits 1.5 seconds and then for Escape, Enter or the space bar.
// FUNCTION: SPEL 0x00428a30
int UpdateFinish()
{
    if (g_finishStart == -1)
        g_finishStart = GetTickCount();
    if (GetTickCount() - g_finishStart < 1500)
        return 0;
    if (!g_isFinishTextShown)
    {
        if (g_unk0x0054cbc2)
            ShowFlag(1);
        g_isFinishTextShown = 1;
        g_finishText = 5;
    }
    if (!IsKeyDown(VK_ESCAPE) && !IsKeyDown(VK_RETURN) && !IsKeyDown(VK_SPACE))
        return 0;
    while (IsKeyDown(VK_ESCAPE) || IsKeyDown(VK_RETURN) || IsKeyDown(VK_SPACE))
        ;
    return 1;
}

// FUNCTION: SPEL 0x00428af0
void EndFinish()
{
    SetFinishPosition(g_camerasKnockedDown);
    g_isFinished = 1;
    SetGameState(4);
}

// Goes from one shade to another. The check never does anything: a byte is not above 255.
// FUNCTION: SPEL 0x00428b40
unsigned char MixShades(unsigned char from, unsigned char to, int percentage)
{
    unsigned char shade = from + (to - from) * percentage / 100;
    if (shade > 255)
        shade = 255;
    return shade;
}

// Only in high color, and not for the buffer itself. Nothing calls this one and the next.
// FUNCTION: SPEL 0x00428b80
void FillScreen(int screen, int color)
{
    if (!g_isPaletteMode && screen != SCREEN_BUFFER)
    {
        CopyScreen(screen, SCREEN_BUFFER, 0, 0, g_screenWidth - 1, g_screenHeight - 1, 0);
        int pixel = ConvertColor(color, 8);
        pixel |= pixel << 16;
        int pitch;
        int* pixels = (int*)LockSurface(g_bufferScreen, &pitch);
        pitch >>= 2;
        int start = 0;
        for (int y = 0; y < g_screenHeight; y++)
        {
            for (int x = 0; x < g_screenWidth / 2; x++)
                pixels[start + x] = pixel;
            start += pitch;
        }
        UnlockSurface(g_bufferScreen, pixels);
        CopyScreen(SCREEN_BUFFER, screen, 0, 0, g_screenWidth - 1, g_screenHeight - 1, 0);
    }
}

// FUNCTION: SPEL 0x00428c90
void FillScreen(int screen, COLORREF color)
{
    int red = GetRValue(color);
    int green = GetGValue(color);
    int blue = GetBValue(color);
    int pitch;
    int* pixels;
    switch (screen)
    {
    case SCREEN_BACK:
        pixels = (int*)LockSurface(g_backSurface, &pitch);
        break;
    case SCREEN_BUFFER:
        pixels = (int*)LockSurface(g_bufferScreen, &pitch);
        break;
    default:
        FatalError("%s (%d) Illegal focus for fade-out\nFocus=%d", SOURCE, 162, screen);
        break;
    }
    unsigned short pixel = (((red << 6) | green) << 5) | blue;
    int pair = (pixel << 16) + pixel;
    int start = 0;
    for (int y = 0; y < g_screenHeight; y++)
    {
        for (int x = 0; x < g_screenWidth / 2; x++)
            pixels[start + x] = pair;
        start += pitch >> 2;
    }
    UnlockScreen(screen, pixels);
}

// FUNCTION: SPEL 0x00428da0
void FillPalette(int, PALETTEENTRY* palette, COLORREF color)
{
    int red = GetRValue(color);
    int green = GetGValue(color);
    int blue = GetBValue(color);
    for (int i = 0; i < 256; i++)
    {
        palette[i].peRed = red;
        palette[i].peGreen = green;
        palette[i].peBlue = blue;
    }
}

// Keeps the palette, because the flash is made with it.
// FUNCTION: SPEL 0x00428de0
void InitFlash()
{
    if (g_isPaletteMode)
    {
        GetPaletteColors(g_flashPalette, 0, 255);
        SetPaletteFlags(g_flashPalette, 0, 255, D3DPAL_READONLY, 1);
        g_flashFrame = 0;
    }
}

// FUNCTION: SPEL 0x00428e20
void EndFlash()
{
    if (g_isPaletteMode)
    {
        SetPaletteFlags(g_flashPalette, 0, 255, D3DPAL_READONLY, 1);
        SetPaletteColors(g_flashPalette, 0, 255);
    }
}

// FUNCTION: SPEL 0x00428e60
int UpdateFlash()
{
    if (g_isPaletteMode)
    {
        PALETTEENTRY color;
        color.peRed = 235;
        color.peGreen = 235;
        color.peBlue = 235;
        color.peFlags = 0;
        PALETTEENTRY palette[256];
        for (int i = 0; i < 256; i++)
            palette[i] = color;
        SetPaletteColors(palette, 0, 255);
        g_flashFrame++;
        return g_flashFrame >= 2;
    }
    ClearScreen(GetRenderfocus(), ConvertColor(15, 8));
    return 1;
}

// FUNCTION: SPEL 0x00428ef0
void InitFogChange()
{
}

// FUNCTION: SPEL 0x00428f00
int UpdateFogChange()
{
    if (!g_isFogChanging || g_objects[g_playerObject].m_chunk <= g_objects[g_playerObject].m_unk0x34)
        return 0;
    g_fogFrame++;
    if (g_fogFrame == g_fogInterval)
    {
        g_fogRed += 5;
        g_fogGreen += 2;
        g_fogBlue -= 5;
        g_d3dDevice.SetFogColor((((g_fogRed << 8) | g_fogGreen) << 8) | g_fogBlue);
        g_fogFrame = 0;
    }
    return 0;
}

// FUNCTION: SPEL 0x004290a0
void EndFogChange()
{
}
