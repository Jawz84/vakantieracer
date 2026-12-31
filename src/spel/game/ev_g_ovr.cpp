// The end of a race that the player lost. Original file: RED\Game\prog\ev_g_ovr.cpp. The first one
// lies between ev_flits.cpp and it and the last one between it and ev_main.cpp, so for these the
// file is a guess. The names are ours.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include <windows.h>

#include <ddraw.h>

#include "../dxdraw/initlib.h"
#include "../engine/camera.h"
#include "../engine/object.h"
#include "../engine/timing.h"
#include "cm_main.h"
#include "cm_plr.h"
#include "events.h"
#include "plr_car.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\ev_g_ovr.cpp"

// A text that flies into the picture. Nothing calls the functions that make and draw it.
struct FlyingText
{
    int m_isInitted;
    int m_isVisible;
    int m_isLeaving;
    IDirectDrawSurface* m_surface;
    IDirectDrawSurface* m_screen;
    int m_width;
    int m_height;
    int m_y;
    int m_stepCount;
    int m_step;
    char m_text[20];
};

// 0 when the car is broken, 1 when the time is over and 2 after the third arrest.
// GLOBAL: SPEL 0x004f68d8
int g_gameOverCause = -1;

// The camera goes round the car.
// GLOBAL: SPEL 0x0051a108
int g_orbitSteps = 0;

// GLOBAL: SPEL 0x0051a10c
float g_orbitDistance = 0.0f;

// GLOBAL: SPEL 0x0051a110
int g_unk0x0051a110 = 0;

// GLOBAL: SPEL 0x0051a114
int g_orbitAngle = 0;

// GLOBAL: SPEL 0x0051a118
int g_orbitAngleStep = 0;

// GLOBAL: SPEL 0x0051a11c
Vector3 g_orbitOffset;

// Gives the camera of the game over the place of the current one.
// FUNCTION: SPEL 0x00429260
void PlaceGameOverCamera()
{
    int from = g_cameraKind;
    int to = g_raceCameras.m_numbers[ARREST_CAMERA];
    Vector3 position, target;

    if (g_cameras[from].m_position_lock)
        position = g_cameras[from].GetPositionLockOffset();
    else
    {
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
    }
    if (g_cameras[from].m_target_lock)
        target = g_cameras[from].GetTargetLockOffset();
    else
    {
        target.x = 0.0f;
        target.y = 0.0f;
        target.z = 0.0f;
    }
    int type = g_objects[g_playerObject].m_type;
    g_cameras[to].LockPosition(type, position);
    g_cameras[to].LockTarget(type, target);
    g_cameras[to].Update();
    SetCameraKind(ARREST_CAMERA);
}

// FUNCTION: SPEL 0x004293a0
void ShowFlyingText(FlyingText* text)
{
    if (!text->m_isInitted)
        FatalError("%s (%d) Text structure not initted yet!", SOURCE, 181);
    text->m_isVisible = 1;
}

// FUNCTION: SPEL 0x004297c0
void DeleteFlyingText(FlyingText* text)
{
    if (!text->m_isInitted)
        FatalError("%s (%d) Text not initted yet!", SOURCE, 442);
    text->m_surface->Release();
    text->m_isVisible = 0;
    text->m_isInitted = 0;
}

// FUNCTION: SPEL 0x00429800
void InitGameOver()
{
    SetView(1);
    PlaceGameOverCamera();
    switch (g_gameOverCause)
    {
    case -1:
        FatalError("%s (%d) No game over mode set!", SOURCE, 480);
        break;
    case 0:
        g_finishText = 6;
        break;
    case 1:
        break;
    case 2:
        g_finishText = 7;
        break;
    default:
        FatalError("%s (%d) Illegal game over mode set: %d!", SOURCE, 498, g_gameOverCause);
        break;
    }

    g_orbitSteps = (int)(8.0f / g_timing.GetUnk0x0c());
    g_unk0x0051a110 = 0;
    Vector3 offset = g_cameras[g_raceCameras.m_numbers[g_cameraKind]].GetPositionLockOffset();
    g_orbitOffset = offset;
    g_orbitAngle = -1024;
    g_orbitDistance = (float)sqrt(offset.x * offset.x + offset.z * offset.z);
    g_orbitAngleStep = (int)(4096.0f / g_orbitSteps);
}

// FUNCTION: SPEL 0x00429a30
void EndGameOver()
{
    SetGameState(4);
}
