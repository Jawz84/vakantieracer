// The fuel station, where the car is repaired. Original file: RED\Game\prog\ev_tank.cpp. The ones
// before 0x0042a380 lie between ev_main.cpp and it, so for these the file is a guess. The names
// are ours.
#include "../engine/camera.h"
#include "../engine/object.h"
#include "../engine/timing.h"
#include "cm_main.h"
#include "cm_plr.h"
#include "gm_clock.h"
#include "plr_car.h"
#include "plr_main.h"

struct Tank
{
    int m_oldCamera;        // the kind of camera before the visit
    Vector3 m_points[100];  // the way of the camera
    char m_unk0x4b4[0x4b8 - 0x4b4];
    float m_heightStep;
    char m_unk0x4bc[0x4c4 - 0x4bc];
    float m_angleStep;
    char m_unk0x4c8[0x4cc - 0x4c8];
    float m_distance;
    int m_pointCount;
    int m_point;
    int m_state;            // 0 while the camera moves away, 1 during the repair, 2 while it comes back
    int m_unk0x4dc;
    char m_unk0x4e0[0x4e4 - 0x4e0];
    int m_oldView;
};

// GLOBAL: SPEL 0x0051a2b0
Tank g_tank;

void FUN_0043b090(); // empty

void MakeTankPoints(); // 0x00429fd0

// FUNCTION: SPEL 0x0042a120
void InitTank()
{
    Vector3 offset;

    g_tank.m_oldView = g_view;
    SetView(1);
    g_tank.m_oldCamera = g_cameraKind;
    int camera = g_raceCameras.m_numbers[TANK_CAMERA];
    if (g_cameras[g_raceCameras.m_numbers[g_tank.m_oldCamera]].m_position_lock)
        offset = g_cameras[g_raceCameras.m_numbers[g_tank.m_oldCamera]].GetPositionLockOffset();
    else
    {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
    }
    int type = g_objects[g_playerObject].m_type;
    g_cameras[camera].LockTarget(type, Vector3(0.0f, 20.0f, 0.0f));
    g_cameras[camera].LockPosition(type, offset);

    g_tank.m_distance = (float)sqrt(offset.x * offset.x + offset.z * offset.z);
    g_tank.m_pointCount = (int)(2.0f / g_timing.GetUnk0x0c());
    g_tank.m_angleStep = (float)(1800 / g_tank.m_pointCount);
    if (g_objects[g_playerObject].m_unk0x34 > g_objects[g_playerObject].m_chunk)
        g_tank.m_angleStep = -g_tank.m_angleStep;
    if (g_unk0x0054cffc < 0)
        g_tank.m_angleStep = -g_tank.m_angleStep;
    g_tank.m_heightStep = 20.0f / g_tank.m_pointCount;
    g_tank.m_point = 0;
    g_cameras[camera].Update();
    MakeTankPoints();
    SetCameraKind(TANK_CAMERA);
    g_tank.m_state = 0;
    g_tank.m_unk0x4dc = g_objects[g_playerObject].m_unk0x50;
    g_objects[g_playerObject].m_unk0x50 = 1;
    CreateTimer(2, 200, 1);
}

// FUNCTION: SPEL 0x0042a340
void StartTankRepair()
{
    FUN_0043b090();
    g_tank.m_state = 1;
    ResetTimer(2);
    g_tank.m_point = g_tank.m_pointCount - 1;
    if (g_turboLevel)
        SetUnk0x0054d00c(100);
}
