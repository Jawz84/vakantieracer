// The cameras of the race. Defined in cm_main.cpp; the names are ours.
#ifndef CM_MAIN_H
#define CM_MAIN_H

#include "../engine/vector.h"

const int CAMERA_COUNT = 10;

const int TANK_CAMERA = 4;
const int FINISH_CAMERA = 5;
const int ARREST_CAMERA = 6; // and of the end of a race that the player lost
const int LOOK_CAMERA = 7;

// For each kind, such as TANK_CAMERA.
struct RaceCameras
{
    int m_numbers[CAMERA_COUNT]; // in g_cameras
    int m_chunks[CAMERA_COUNT];
};

extern float g_lookMoveStep;      // 0x004f6080
extern float g_lookTurnStep;      // 0x004f6084: whole steps of the table of sines
extern RaceCameras g_raceCameras; // 0x00519c58
extern int g_cameraKind;          // 0x00519ca8
extern int g_cameraChunk;         // 0x00519cac

void init_any_camera(int index);
void InitLookCamera(int index);
void init_start_camera(int index);
void init_tankstation_camera(int index);
void init_temp_camera(int index);
void init_ai_cockpit_camera(int index);
void init_topview_camera(int index);
void SetCameraKind(int kind);
void HandleRaceCamera();
D3DMATRIX ReadCameraMatrix();
void WriteCameraMatrix(D3DMATRIX matrix);

#endif
