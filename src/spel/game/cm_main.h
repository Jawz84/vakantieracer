// The cameras of the race. Defined in cm_main.cpp; the names are ours.
#ifndef CM_MAIN_H
#define CM_MAIN_H

const int TANK_CAMERA = 4;
const int FINISH_CAMERA = 5;
const int ARREST_CAMERA = 6; // and of the end of a race that the player lost

// The camera of each kind, such as TANK_CAMERA.
extern int g_cameraNumbers[20]; // 0x00519c58
extern int g_cameraKind;        // 0x00519ca8
extern int g_view;              // 0x004f65e0

void SetCameraKind(int kind); // 0x00426430
void SetView(int view);       // 0x004270b0

#endif
