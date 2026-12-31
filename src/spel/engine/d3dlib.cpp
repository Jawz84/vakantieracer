// Starting and stopping Direct3D, and the depth buffer. Original file: C:\libraries\dx3d\D3dlib.cpp.
// ForceSoftware lies between Tga.cpp and it, and the functions from 0x0048e1d0 on between it and Viewport.cpp; that
// they belong here is a guess. The names are ours.
#define ARRAY_CHECKS

#include "d3dlib.h"

#include "../dxdraw/pal.h"
#include "../dxdraw/surface.h"
#include "d3dev.h"
#include "light.h"
#include "material.h"
#include "math3d.h"
#include "txformat.h"
#include "viewport.h"

#define SOURCE "C:\\libraries\\dx3d\\D3dlib.cpp"

int CreateZBuffer(int screen, int depth, int width, int height);
int ClearZBuffer();

extern IDirectDraw2* g_directDraw2; // 0x0058b45c

// GLOBAL: SPEL 0x0058b290
IDirectDrawSurface* g_zBuffer = 0;

// GLOBAL: SPEL 0x0058b294
IDirect3D2* g_direct3d = 0;

// GLOBAL: SPEL 0x0058b298
int g_hasZBuffer = 0;

// GLOBAL: SPEL 0x0058b29c
int g_isSoftwareForced = 0;

// FUNCTION: SPEL 0x0048dd20
void ForceSoftware(int isForced)
{
    g_isSoftwareForced = isForced;
}

// FUNCTION: SPEL 0x0048dd30
void GetDirect3D()
{
    int error = g_directDraw2->QueryInterface(IID_IDirect3D2, (void**)&g_direct3d);
    if (error)
        FatalError(" %s(%d) : D3DError : %s\n", SOURCE, 34, GetDirect3DError(error));
}

// FUNCTION: SPEL 0x0048dd70
void ReleaseDirect3D()
{
    g_direct3d->Release();
}

// FUNCTION: SPEL 0x0048dd80
int InitDirect3D(int screen, int lightCount, int materialCount, int sineCount)
{
    // The original has the date here on which it was built, not a number.
    Log("init 3d library: version %d\n", "Feb 21 2000");
    InitMath3d(sineCount);
    GetDirect3D();
    Log("init z-buffer\n");
    if (!CreateZBuffer(screen, 16, g_screenWidth, g_screenHeight))
        FatalError(" %s(%d) : D3D : Error creating Z-buffer \n", SOURCE, 64);
    Log("z-buffer initialized : %d\n", g_hasZBuffer);
    Log("init d3d device\n");
    if (g_isSoftwareForced)
        OpenDevice(screen, DEVICE_RGB);
    else
        OpenDevice(screen);
    Log("setting palette\n");
    SetPaletteColors(g_palette, 0, PALETTE_SIZE);
    Log("enum texture formats\n");
    FindTextureFormats();
    if (g_screenBits > 8)
        SelectTextureFormat(TEXTURE_FORMAT_RGB);
    else
        SelectTextureFormat(TEXTURE_FORMAT_PALETTE_8);
    Log("init lights\n");
    InitLights(lightCount);
    Log("init materials\n");
    InitMaterials(materialCount);
    Log("init viewport\n");
    InitViewports(10);
    Log("add a viewport\n");
    SelectViewport(AddViewport());
    Log("init viewport ok\n");
    Log("clear z-buffer\n");
    ClearZBuffer();
    Log("clear z-buffer ok\n");
    return 1;
}

// FUNCTION: SPEL 0x0048dee0
int CreateZBuffer(int screen, int depth, int width, int height)
{
    DDSURFACEDESC description;
    memset(&description, 0, sizeof(description));
    description.dwSize = sizeof(description);
    description.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_ZBUFFERBITDEPTH;
    description.ddsCaps.dwCaps = DDSCAPS_ZBUFFER;
    description.dwHeight = height;
    description.dwWidth = width;
    description.dwZBufferBitDepth = depth;
    if (screen == SCREEN_BUFFER)
        description.ddsCaps.dwCaps |= DDSCAPS_SYSTEMMEMORY;
    int error = g_directDraw->CreateSurface(&description, &g_zBuffer, 0);
    if (error)
        FatalError(" %s(%d) : D3DError Z-buffer creation : %s\n", SOURCE, 140, GetDirect3DError(error));
    switch (screen)
    {
    case SCREEN_FRONT:
        error = g_frontSurface->AddAttachedSurface(g_zBuffer);
        if (error)
            FatalError(" %s(%d) : D3DError Z-buffer attachment to screen: %s\n", SOURCE, 151,
                       GetDirect3DError(error));
        break;
    case SCREEN_BACK:
        error = g_backSurface->AddAttachedSurface(g_zBuffer);
        if (error)
            FatalError(" %s(%d) : D3DError Z-buffer attachment to backscreen: %s\n", SOURCE, 158,
                       GetDirect3DError(error));
        break;
    case SCREEN_BUFFER:
        error = g_bufferScreen->AddAttachedSurface(g_zBuffer);
        if (error)
            FatalError(" %s(%d) : D3DError Z-buffer attachment to bufferscreen: %s\n", SOURCE, 165,
                       GetDirect3DError(error));
        break;
    default:
        FatalError(" %s(%d) : Illegal focus for z-buffer\n", SOURCE, 170);
    }
    g_hasZBuffer = 1;
    return 1;
}

// Clears the picture, and the depth buffer when it is in use.
// FUNCTION: SPEL 0x0048e050
int ClearZBuffer()
{
    int planes = D3DCLEAR_TARGET;
    if (g_hasZBuffer && g_d3dDevice.m_isZBufferOn)
        planes = D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER;
    g_viewports->GetData(g_viewport, SOURCE, 192)->Clear(planes);
    return 0;
}

// FUNCTION: SPEL 0x0048e110
int ClearViewport(int planes)
{
    int flags = 0;
    if (g_hasZBuffer && g_d3dDevice.m_isZBufferOn)
        flags = planes | D3DCLEAR_ZBUFFER;
    g_viewports->GetData(g_viewport, SOURCE, 207)->Clear(flags);
    return 0;
}

// FUNCTION: SPEL 0x0048e1d0
void ReleaseZBuffer()
{
    if (g_hasZBuffer)
    {
        g_zBuffer->Release();
        g_hasZBuffer = 0;
    }
}

// FUNCTION: SPEL 0x0048e1f0
void RestoreZBuffer()
{
    if (g_hasZBuffer && g_zBuffer->IsLost())
        g_zBuffer->Restore();
}

// FUNCTION: SPEL 0x0048e220
void CloseDirect3D()
{
    Log("releasing lights\n");
    CloseLights();
    Log("releasing materials\n");
    CloseMaterials();
    Log("releasing viewport\n");
    CloseViewports();
    Log("releasing zbuffer\n");
    ReleaseZBuffer();
    Log("releasing d3d device\n");
    CloseDevice();
    Log("releasing d3dlib done\n");
    ReleaseDirect3D();
}
