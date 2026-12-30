// The surfaces of DirectDraw: pictures in memory, and the screens. From Davilex's dxdraw library; the names
// are ours.
#ifndef SURFACE_H
#define SURFACE_H

#include <windows.h>

#include <ddraw.h>

enum Screen
{
    SCREEN_FRONT,
    SCREEN_BACK,
    SCREEN_BUFFER
};

extern IDirectDrawSurface* g_frontSurface; // 0x0058b474
extern IDirectDrawSurface* g_backSurface;  // 0x0058b478
extern int g_unk0x0058b4a8;

void RestoreSurface(IDirectDrawSurface* surface);                                                   // 0x00491f30

#endif
