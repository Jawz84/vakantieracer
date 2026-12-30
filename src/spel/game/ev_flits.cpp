// The finish and the flash of a speed camera. Original file: RED\Game\prog\ev_flits.cpp. The ones
// before 0x00428c90 lie between ev_cops.cpp and it, and those after 0x00428da0 between it and
// ev_g_ovr.cpp, so for these the file is a guess. The names are ours.
#include "../dxdraw/inifile.h"
#include "../engine/camera.h"
#include "../engine/ifc_main.h"
#include "../engine/object.h"
#include "../engine/waypoint.h"
#include "cm_main.h"
#include "events.h"
#include "plr_car.h"
#include "plr_main.h"
#include "settings.h"

// GLOBAL: SPEL 0x004f6840
int g_finishStart = -1;

// GLOBAL: SPEL 0x00519d00
int g_isFinishTextShown = 0;

// GLOBAL: SPEL 0x00563a2c
int g_finishText = 0;

extern int g_camerasKnockedDown; // 0x0054d338

void ShowResults(int results); // 0x0042cae0

// The camera waits further along the road and looks at the player.
// FUNCTION: SPEL 0x00428920
void InitFinish()
{
    int camera = g_cameraNumbers[FINISH_CAMERA];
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
            ShowResults(1);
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

// FUNCTION: SPEL 0x00428ef0
void FUN_00428ef0()
{
}

// FUNCTION: SPEL 0x004290a0
void FUN_004290a0()
{
}
