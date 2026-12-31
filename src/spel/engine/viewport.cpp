// The viewports. Original file: C:\libraries\dx3d\Viewport.cpp. The functions before 0x0048e450 lie
// between D3dlib.cpp and it; that they belong here is a guess. The names are ours.
#define ARRAY_CHECKS

#include "viewport.h"

#include "d3dlib.h"

#define SOURCE "C:\\libraries\\dx3d\\Viewport.cpp"

// The material that the screen is cleared with when there is no fog. Nothing sets it.
// GLOBAL: SPEL 0x00509ffc
int g_backgroundMaterial = -1;

// GLOBAL: SPEL 0x0058b2a0
T_ARRAY<Viewport*>* g_viewports;

// GLOBAL: SPEL 0x0058b2a4
int g_hasViewports = 0;

// GLOBAL: SPEL 0x0058b2a8
int g_viewport;

// FUNCTION: SPEL 0x0048e280
void InitViewports(int count)
{
    if (!g_hasViewports)
    {
        g_viewports = new T_ARRAY<Viewport*>("_d3d_viewport_ptr", "viewport_t", count);
        g_hasViewports = 1;
    }
}

// It leaves the flag set, so the viewports are not made again after this.
// FUNCTION: SPEL 0x0048e3d0
void CloseViewports()
{
    if (g_hasViewports)
    {
        delete g_viewports;
        g_hasViewports = 1;
    }
}

// FUNCTION: SPEL 0x0048e450
int GetFreeViewport()
{
    if (!g_hasViewports)
        FatalError(" %s(%d) : viewport array not initialised\n", SOURCE, 49);
    return g_viewports->New();
}

// FUNCTION: SPEL 0x0048e500
int AddViewport()
{
    if (!g_hasViewports)
        FatalError(" %s(%d) : viewport array not initialised\n", SOURCE, 60);
    int viewport = GetFreeViewport();
    Viewport* data = new Viewport;
    g_viewports->GetData(viewport, SOURCE, 64) = data;
    return viewport;
}

// FUNCTION: SPEL 0x0048e600
void SelectViewport(int viewport)
{
    if (!g_hasViewports)
        FatalError(" %s(%d) : viewport array not initialised\n", SOURCE, 73);
    g_viewport = viewport;
    g_viewports->GetData(viewport, SOURCE, 77)->Select();
}

// FUNCTION: SPEL 0x0048e6e0
Viewport::Viewport()
{
    int error = g_direct3d->CreateViewport(&m_viewport, 0);
    if (error)
        FatalError(" %s(%d) : D3DError Creating viewport : %s\n", SOURCE, 151, GetDirect3DError(error));
    m_ratio = (float)g_screenHeight / g_screenWidth;
    memset(&m_data, 0, sizeof(m_data));
    m_data.dwSize = sizeof(m_data);
    m_data.dwX = 0;
    m_data.dwY = 0;
    m_data.dwWidth = g_screenWidth;
    m_data.dwHeight = g_screenHeight;
    m_data.dvClipX = -1.0f;
    m_data.dvClipY = m_ratio;
    m_data.dvClipWidth = 2.0f;
    m_data.dvClipHeight = m_ratio * 2.0f;
    m_data.dvMinZ = 0.0f;
    m_data.dvMaxZ = 1.0f;
    error = g_d3dDevice.m_device->AddViewport(m_viewport);
    if (error)
        FatalError(" %s(%d) :D3DError Creating viewport : %s\n", SOURCE, 175, GetDirect3DError(error));
    error = m_viewport->SetViewport2(&m_data);
    if (error)
        FatalError(" %s(%d) : error setting viewport : %s\n", SOURCE, 179, GetDirect3DError(error));
    error = g_d3dDevice.m_device->SetCurrentViewport(m_viewport);
    if (error)
        FatalError(" %s(%d) :D3DError Setting viewport : %s\n", SOURCE, 183, GetDirect3DError(error));
    m_unk0x30 = 1;
}

// Clears the picture, the depth buffer or both, by the flags of Direct3D.
// FUNCTION: SPEL 0x0048e820
void Viewport::Clear(int planes)
{
    D3DRECT area;
    area.x1 = m_data.dwX;
    area.y1 = m_data.dwY;
    area.x2 = m_data.dwX + m_data.dwWidth;
    area.y2 = m_data.dwY + m_data.dwHeight;
    int error = m_viewport->Clear(1, &area, planes);
    if (error)
        FatalError(" %s(%d) :D3DError Clearing z-buffer : %s\n", SOURCE, 225, GetDirect3DError(error));
}
