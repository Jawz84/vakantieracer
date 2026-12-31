// The view of the player during the race. Defined in cm_plr.cpp.
#ifndef CM_PLR_H
#define CM_PLR_H

extern int g_view;         // 0x004f65e0
extern int g_cameraObject; // 0x004f65e4

void init_player_camera();
void SetCameraObject(int object);
int GetView();
void SetView(int view);

#endif
