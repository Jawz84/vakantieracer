// The fuel station, where the car is repaired. Original file: RED\Game\prog\ev_tank.cpp. The ones
// before 0x0042a380 lie between ev_main.cpp and it, so for these the file is a guess. The names
// are ours.
#include "../engine/camera.h"
#include "../engine/object.h"
#include "../engine/timing.h"
#include "cm_main.h"
#include "gm_clock.h"
#include "plr_car.h"
#include "plr_main.h"

// The kind of camera before the visit.
// GLOBAL: SPEL 0x0051a2b0
int g_tankOldCamera = 0;

// GLOBAL: SPEL 0x0051a768
float g_tankHeightStep = 0.0f;

// GLOBAL: SPEL 0x0051a774
float g_tankAngleStep = 0.0f;

// GLOBAL: SPEL 0x0051a77c
float g_tankDistance = 0.0f;

// GLOBAL: SPEL 0x0051a780
int g_tankPointCount = 0;

// GLOBAL: SPEL 0x0051a784
int g_tankPoint = 0;

// 0 while the camera moves away, 1 during the repair and 2 while the camera comes back.
// GLOBAL: SPEL 0x0051a788
int g_tankState = 0;

// GLOBAL: SPEL 0x0051a78c
int g_unk0x0051a78c = 0;

// GLOBAL: SPEL 0x0051a794
int g_tankOldView = 0;

void FUN_0043b090();   // empty
void MakeTankPoints(); // 0x00429fd0

// FUNCTION: SPEL 0x0042a120
void InitTank()
{
    Vector3 offset;

    g_tankOldView = g_view;
    SetView(1);
    g_tankOldCamera = g_cameraKind;
    int camera = g_cameraNumbers[TANK_CAMERA];
    if (g_cameras[g_cameraNumbers[g_tankOldCamera]].m_position_lock)
        offset = g_cameras[g_cameraNumbers[g_tankOldCamera]].GetPositionLockOffset();
    else
    {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
    }
    int type = g_objects[g_playerObject].m_type;
    g_cameras[camera].LockTarget(type, Vector3(0.0f, 20.0f, 0.0f));
    g_cameras[camera].LockPosition(type, offset);

    g_tankDistance = (float)sqrt(offset.x * offset.x + offset.z * offset.z);
    g_tankPointCount = (int)(2.0f / g_timing.GetUnk0x0c());
    g_tankAngleStep = (float)(1800 / g_tankPointCount);
    if (g_objects[g_playerObject].m_unk0x34 > g_objects[g_playerObject].m_chunk)
        g_tankAngleStep = -g_tankAngleStep;
    if (g_unk0x0054cffc < 0)
        g_tankAngleStep = -g_tankAngleStep;
    g_tankHeightStep = 20.0f / g_tankPointCount;
    g_tankPoint = 0;
    g_cameras[camera].Update();
    MakeTankPoints();
    SetCameraKind(TANK_CAMERA);
    g_tankState = 0;
    g_unk0x0051a78c = g_objects[g_playerObject].m_unk0x50;
    g_objects[g_playerObject].m_unk0x50 = 1;
    CreateTimer(2, 200, 1);
}

// FUNCTION: SPEL 0x0042a340
void StartTankRepair()
{
    FUN_0043b090();
    g_tankState = 1;
    ResetTimer(2);
    g_tankPoint = g_tankPointCount - 1;
    if (g_turboLevel)
        SetUnk0x0054d00c(100);
}
