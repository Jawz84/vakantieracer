// Pictures and texts at the fixed places of the dashboard. Defined in gfx_main.cpp; the names are
// ours, except draw_2d_display.
#ifndef GFX_MAIN_H
#define GFX_MAIN_H

#include "../dxdraw/ascii.h"
#include "settings.h"

struct IDirectDrawSurface;

struct OverlayItem
{
    int m_animation; // -1 for a text
    int m_x;
    int m_y;
};

const int OVERLAY_ITEM_COUNT = 84;

extern OverlayItem g_overlayItems[2][OVERLAY_ITEM_COUNT]; // 0x004f8830
extern char g_waitScreens[MAX_STAGES][13];                // 0x0051d2b4

IDirectDrawSurface* GetScreenSurface(int focus);                                // 0x0042d670
void draw_2d_display();                                                         // 0x0042d720
void LoadAnims();                                                               // 0x0042d6b0
void FreeAnims();                                                               // 0x0042d6f0
void DrawWaitScreen(int focus, int stage);                                      // 0x0042d730
int GetFrameImage(const char* source, int line, int animation, int frame);      // 0x0042d870

// What is drawn is given by its number in g_overlayItems. x and y are added to its place.
void DrawOverlayText(int focus, int item, Font* font, int isCentered, int x, int y, const char* format,
                     ...); // 0x0042d8c0
void DrawOverlayItem(int focus, int item, int frame, int isCentered, int x, int y); // 0x0042da10

#endif
