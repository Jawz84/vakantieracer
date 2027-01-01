// The camera that flies along a path before the race and then moves to the player's car. The
// original file is not known: it lies between prt_main.cpp and pth_cop.cpp, so its name is a guess.
// The names are ours.
#include <windows.h>

#include "../engine/camera.h"
#include "../engine/d3dutils.h"
#include "../engine/object.h"
#include "cm_main.h"
#include "events.h"
#include "paths.h"
#include "plr_car.h"
#include "settings.h"

// The path camera is the one of the arrest.
const int PATH_CAMERA = ARREST_CAMERA;

// GLOBAL: SPEL 0x0055af08
unsigned int g_cameraPathStart;

// 0 while it waits, 1 along the path, 2 on the way to the car.
// GLOBAL: SPEL 0x0055af0c
int g_cameraPathPhase;

// The path gets a second more each time.
// FUNCTION: SPEL 0x0044bf70
PathState MakeCameraState(int path)
{
    PathState state;
    state.m_isRunning = 1;
    state.m_tension = 0.5f;
    state.m_camera = g_raceCameras.m_numbers[PATH_CAMERA];
    state.m_object = g_objects[g_playerObject].m_type;
    state.m_path = path;
    state.m_isRepeated = 0;
    state.m_isClosed = 0;
    g_paths[path].m_time += 1000;
    AddActivePath(&state);
    return state;
}

// The code only matches with a reference to the camera for the last call.
// FUNCTION: SPEL 0x0044c000
void PlacePathCamera(int path, PathState* state)
{
    int camera = g_raceCameras.m_numbers[PATH_CAMERA];
    g_cameras[camera].UnlockPosition();
    g_cameras[camera].UnlockTarget();
    g_cameras[camera].m_isTilting = 0;
    SetCameraKind(PATH_CAMERA);
    g_cameras[camera].SetPosition(GetPathPosition(path, state->m_stepCount, 0, state->m_tension, state->m_isClosed));
    Camera& pathCamera = g_cameras[camera];
    pathCamera.LockTarget(state->m_object, g_cameras[0].GetTargetLockOffset());
}

// FUNCTION: SPEL 0x0044c0d0
int StartCameraPath(int path)
{
    if (g_gameState != 1)
        return 0;
    PathState state = MakeCameraState(path);
    PlacePathCamera(path, &state);
    g_cameraPathStart = GetTickCount();
    g_cameraPathPhase = 0;
    return 1;
}

// FUNCTION: SPEL 0x0044c140
void EndCameraPath(PathState* state)
{
    StartAction(1, InitStartEngines, UpdateStartEngines, EndStartEngines);
}

// Gives true at the end of the path.
// FUNCTION: SPEL 0x0044c160
bool MoveAlongPath(PathState* state)
{
    int step = state->m_step % state->m_stepCount;
    int camera = state->m_camera;
    Vector3 position =
        GetPathPosition(state->m_path, state->m_stepCount, step, state->m_tension, state->m_isClosed);
    state->m_step++;
    if (state->m_step >= state->m_stepCount - 2)
        return true;
    g_cameras[camera].SetPosition(position);
    return false;
}

// Goes a part of the way to where the camera behind the car is. Gives true when it is there.
// FUNCTION: SPEL 0x0044c1e0
bool MoveToPlayer(float part)
{
    int type = g_objects[g_playerObject].m_type;
    int camera = g_raceCameras.m_numbers[PATH_CAMERA];
    Vector3 offset = g_cameras[g_raceCameras.m_numbers[0]].GetPositionLockOffset();
    D3DMATRIX matrix = g_objectTypes[type].m_matrix;
    offset = RotateVector(offset, matrix);
    Vector3 position = g_cameras[camera].m_position;
    Vector3 target = offset + g_objectTypes[type].m_position;
    Vector3 way = target - position;
    if (Magnitude(way) <= 1.0f)
        return true;
    g_cameras[camera].SetPosition(position + way * part);
    return false;
}

// FUNCTION: SPEL 0x0044c390
int UpdateCameraPath(PathState* state)
{
    switch (g_cameraPathPhase)
    {
    case 0:
        if (GetTickCount() - g_cameraPathStart >= 1000)
            g_cameraPathPhase = 1;
        break;
    case 1:
        if (MoveAlongPath(state))
            g_cameraPathPhase = 2;
        break;
    case 2:
        if (MoveToPlayer(0.1f))
        {
            state->m_isRunning = 0;
            return 1;
        }
        break;
    }
    return 0;
}

// SYNTHETIC: SPEL 0x0044c400
// $CRT_CPP_Initializer
