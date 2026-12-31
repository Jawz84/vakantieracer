// The cameras of the race. Defined in cm_main.cpp; the names are ours.
#ifndef CM_MAIN_H
#define CM_MAIN_H

#include "../engine/vector.h"

const int CAMERA_COUNT = 10;

const int TANK_CAMERA = 4;
const int FINISH_CAMERA = 5;
const int ARREST_CAMERA = 6; // and of the end of a race that the player lost

// For each kind, such as TANK_CAMERA.
struct RaceCameras
{
    int m_numbers[CAMERA_COUNT]; // in g_cameras
    int m_chunks[CAMERA_COUNT];
};

extern RaceCameras g_raceCameras; // 0x00519c58
extern int g_cameraKind;          // 0x00519ca8

void SetCameraKind(int kind);

#endif
