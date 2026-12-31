// Pictures and texts at the fixed places of the dashboard. Defined in gfx_main.cpp; the names are
// ours, except draw_2d_display.
#ifndef GFX_MAIN_H
#define GFX_MAIN_H

#include "../dxdraw/ascii.h"
#include "settings.h"

struct IDirectDrawSurface;

extern char g_waitScreens[MAX_STAGES][13];                // 0x0051d2b4

IDirectDrawSurface* GetScreenSurface(int focus);                                // 0x0042d670

#endif
