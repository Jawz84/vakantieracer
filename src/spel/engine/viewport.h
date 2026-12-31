// The part of the screen that is drawn to. The names are ours.
#ifndef VIEWPORT_H
#define VIEWPORT_H

#include "../t_array.h"
#include "d3dev.h"

// The program has one copy of the two SetBackground functions for all files, with the path and without the
// array checks of the game. So they do not depend on ARRAY_CHECKS here.
#define GAME_VIEWPORT_SOURCE "..\\..\\Libs\\Win3DLib\\Include\\viewport.inl"

class Viewport
{
public:
    Viewport();             // 0x0048e6e0
    void Clear(int planes); // 0x0048e820

    void Select()
    {
        int error = g_d3dDevice.m_device->SetCurrentViewport(m_viewport);
        if (error)
            FatalError(" %s(%d) :D3DError Setting viewport : %s\n", DX3D_DIRECTORY "viewport.inl", 70,
                       GetDirect3DError(error));
    }

    // FUNCTION: SPEL 0x004411c0
    void SetBackground(D3DMATERIALHANDLE material)
    {
        int error = m_viewport->SetBackground(material);
        if (error)
            FatalError(" %s(%d) : error setting material as background <%s>\n", GAME_VIEWPORT_SOURCE, 94,
                       GetDirect3DError(error));
    }

    D3DVIEWPORT2 m_data;
    IDirect3DViewport2* m_viewport;
    int m_unk0x30;
    char m_unk0x34[0x08];
    float m_ratio;
};

extern T_ARRAY<Viewport*>* g_viewports; // 0x0058b2a0
extern int g_viewport;                  // 0x0058b2a8: the current one
extern int g_backgroundMaterial;        // 0x00509ffc

void InitViewports(int count);    // 0x0048e280
void CloseViewports();            // 0x0048e3d0
int AddViewport();                // 0x0048e500
void SelectViewport(int viewport); // 0x0048e600

// Lets the screen be cleared with the color of this material.
// FUNCTION: SPEL 0x00441090
inline void Material::SetBackground(int viewport)
{
    m_data.dwRampSize = 1;
    SetChanged(1);
    Update();
    g_viewports->m_items[viewport]->SetBackground(m_handle);
}

// In the fog the screen gets the color of the fog.
inline void D3dDevice::EnableFog(int isOn)
{
#ifdef ARRAY_CHECKS
    CheckInitialized(D3DEV_SOURCE, 234);
#endif
    m_isFogOn = isOn;
    int error = m_device->SetRenderState(D3DRENDERSTATE_FOGENABLE, isOn);
    if (error)
        FatalError(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_SOURCE, 240, GetDirect3DError(error));
    error = m_device->SetRenderState(D3DRENDERSTATE_FOGCOLOR, m_fogColor);
    if (error)
        FatalError(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_SOURCE, 243, GetDirect3DError(error));
    error = m_device->SetLightState(D3DLIGHTSTATE_FOGDENSITY, *(DWORD*)&m_fogDensity);
    if (error)
        FatalError(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_SOURCE, 246, GetDirect3DError(error));
    error = m_device->SetLightState(D3DLIGHTSTATE_FOGSTART, *(DWORD*)&m_fogStart);
    if (error)
        FatalError(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_SOURCE, 249, GetDirect3DError(error));
    error = m_device->SetLightState(D3DLIGHTSTATE_FOGEND, *(DWORD*)&m_fogEnd);
    if (error)
        FatalError(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_SOURCE, 252, GetDirect3DError(error));
    error = m_device->SetLightState(D3DLIGHTSTATE_FOGMODE, m_fogMode);
    if (error)
        FatalError(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_SOURCE, 255, GetDirect3DError(error));

    if (isOn)
    {
        int red = m_fogColor >> 16;
        int green = (m_fogColor >> 8) & 255;
        int blue = m_fogColor & 255;
        float x = red / 255.0f;
        float y = green / 255.0f;
        float z = blue / 255.0f;
        Vector3 fog(x, y, z);
        Material* material = g_materials.GetData(g_fogMaterial, D3DEV_SOURCE, 262);
        material->SetAmbient(fog);
        material->SetDiffuse(fog);
        g_materials.GetData(g_fogMaterial, D3DEV_SOURCE, 263)->SetBackground(g_viewport);
    }
    else if (g_backgroundMaterial != -1)
        g_materials.GetData(g_backgroundMaterial, D3DEV_SOURCE, 266)->SetBackground(g_viewport);
}

#endif
