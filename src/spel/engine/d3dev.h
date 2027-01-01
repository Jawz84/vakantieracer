// The Direct3D device. Original files: d3dev.h and d3dev.inl, beside array.hpp. The names are ours.
#ifndef D3DEV_H
#define D3DEV_H

#include "vector.h"

#include <d3d.h>

#include "../dxdraw/initlib.h"
#include "../t_array.h"
#include "material.h"

#define D3DEV_SOURCE DX3D_DIRECTORY "d3dev.inl"

// The kinds of drivers, by the GUIDs that go with them.
enum DeviceType
{
    DEVICE_HAL = 1,
    DEVICE_RGB = 3,
    DEVICE_RAMP
};

// Original file: D3devdsc.cpp.
class DeviceDescription
{
public:
    DeviceDescription();                                          // 0x0048ff50
    ~DeviceDescription();
    void Set(const D3DDEVICEDESC& hal, const D3DDEVICEDESC& hel); // 0x0048ff80
    int IsHardware();                                             // 0x0048ffc0
    int GetMinTextureWidth();                                     // 0x0048ffd0
    int GetMaxTextureWidth();                                     // 0x00490010
    int GetMinTextureHeight();                                    // 0x00490050
    int GetMaxTextureHeight();                                    // 0x00490090
    int HasSystemMemoryTextures();                                // 0x004900d0
    int HasVideoMemoryTextures();                                 // 0x00490130
    int CanClip();                                                // 0x00490190
    int IsRgb();                                                  // 0x004901e0
    int GetZBufferDepths();                                       // 0x00490240
    int CanRender(int bits);                                      // 0x004902a0
    int GetMaxLights();                                           // 0x004903b0
    int HasDirectionalLights();                                   // 0x00490400
    int HasParallelLights();                                      // 0x00490460
    int HasPointLights();                                         // 0x004904c0
    int HasSpotLights();                                          // 0x00490520
    void Print();                                                 // 0x00490580

    D3DDEVICEDESC m_hal;
    D3DDEVICEDESC m_hel;
    int m_isSet;
};

class D3dDevice : public DeviceDescription
{
public:
    D3dDevice();                    // 0x0048c680
    ~D3dDevice();                   // 0x0048c810
    void Restore();                 // 0x0048c860
    int Create(GUID guid);          // 0x0048cce0
    int Open(int screen);           // 0x0048cdd0
    int Open(int screen, int type); // 0x0048cf30
    void Close();                   // 0x0048d040
    void ReadDescription();         // 0x0048d070

    int IsInitialized() { return m_isInitialized; }

    // The file and the line of the caller are not in the message.
    // FUNCTION: SPEL 0x00489a90
    void CheckInitialized(const char* file, int line)
    {
        if (IsInitialized() != 1)
            FatalError(" %s(%d) : device was not initialised\n", DX3D_DIRECTORY "d3dev.h", 184);
    }

    void EnableFog(int isOn); // in viewport.h
    void SetFogColor(int color);
    void SetFogStart(float start);
    void SetFogEnd(float end);
    D3DMATRIX GetProjection() { return m_projection; }
    D3DMATRIX GetView() { return m_view; }
    void SetProjection(D3DMATRIX projection);
    void SetWorld(D3DMATRIX world);
    void SetView(D3DMATRIX view);
    void SetTexture(int texture);
    void SetMaterial(int material);
    void SetZBuffer(int isOn);
    void SetTextureFilter(int filter);
    void SetShadeMode(int mode);
    void SetFillMode(int mode);
    void SetTextureBlend(int blend);
    void EnableAlphaBlend();
    void DisableAlphaBlend();

    D3DMATRIX m_projection;
    D3DMATRIX m_view;
    D3DMATRIX m_world;
    IDirect3DDevice2* m_device;
    GUID m_guid;
    int m_screen; // of surface.h
    int m_isInitialized;
    int m_type;
    int m_isFogOn;
    int m_fogColor;
    int m_fogMode;
    float m_fogDensity;
    float m_fogStart;
    float m_fogEnd;
    int m_texture;
    int m_perspective;
    int m_isZBufferOn;
    int m_colorKey;
    int m_textureBlend;
    int m_unk0x2a8;
    int m_material;
    int m_unk0x2b0;
    int m_textureFilter;
    int m_unk0x2b8;
    char m_unk0x2bc[0x04];
    int m_shadeMode;
    int m_fillMode;
    int m_isAlphaBlendOn;
};

extern D3dDevice g_d3dDevice; // 0x0058af78

int OpenDevice(int screen);               // 0x0048c640
int OpenDevice(int screen, int type);     // 0x0048c650
void CloseDevice();                       // 0x0048c670
const char* GetDirect3DError(int error);  // 0x0048c370

inline IDirect3DDevice2* GetDevice()
{
    return g_d3dDevice.m_device;
}

inline void D3dDevice::SetWorld(D3DMATRIX world)
{
#ifdef ARRAY_CHECKS
    CheckInitialized(D3DEV_SOURCE, 17);
#endif
    m_world = world;
    int error = GetDevice()->SetTransform(D3DTRANSFORMSTATE_WORLD, &m_world);
    if (error)
        FatalError(" %s(%d) : *FOG* error setting transform state <%s>\n", D3DEV_SOURCE, 20, GetDirect3DError(error));
}

inline void D3dDevice::SetView(D3DMATRIX view)
{
#ifdef ARRAY_CHECKS
    CheckInitialized(D3DEV_SOURCE, 51);
#endif
    m_view = view;
    int error = GetDevice()->SetTransform(D3DTRANSFORMSTATE_VIEW, &m_view);
    if (error)
        FatalError(" %s(%d) : *FOG* error setting transform state <%s>\n", D3DEV_SOURCE, 54, GetDirect3DError(error));
}

inline void D3dDevice::SetProjection(D3DMATRIX projection)
{
#ifdef ARRAY_CHECKS
    CheckInitialized(D3DEV_SOURCE, 86);
#endif
    m_projection = projection;
    int error = GetDevice()->SetTransform(D3DTRANSFORMSTATE_PROJECTION, &m_projection);
    if (error)
        FatalError(" %s(%d) : *FOG* error setting transform state <%s>\n", D3DEV_SOURCE, 89, GetDirect3DError(error));
}

// The fog material gets the color as well.
inline void D3dDevice::SetFogColor(int color)
{
    m_fogColor = color;
    if (m_isFogOn)
    {
        int error = m_device->SetRenderState(D3DRENDERSTATE_FOGCOLOR, m_fogColor);
        if (error)
            FatalError(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_SOURCE, 122, GetDirect3DError(error));
        int red = m_fogColor >> 16;
        int green = (m_fogColor >> 8) & 255;
        int blue = m_fogColor & 255;
        Vector3 fog;
        fog.x = red / 255.0f;
        fog.y = green / 255.0f;
        fog.z = blue / 255.0f;
        g_materials[g_fogMaterial]->SetColor(fog);
    }
}

inline void D3dDevice::SetFogStart(float start)
{
    m_fogStart = start;
    if (m_isFogOn)
    {
        int error = m_device->SetLightState(D3DLIGHTSTATE_FOGSTART, *(DWORD*)&m_fogStart);
        if (error)
            FatalError(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_SOURCE, 168, GetDirect3DError(error));
    }
}

// FUNCTION: SPEL 0x00441170
inline void D3dDevice::SetFogEnd(float end)
{
    m_fogEnd = end;
    if (m_isFogOn)
    {
        int error = m_device->SetLightState(D3DLIGHTSTATE_FOGEND, *(DWORD*)&m_fogEnd);
        if (error)
            FatalError(" %s(%d) : *FOG* error setting render state <%s>\n", D3DEV_SOURCE, 184, GetDirect3DError(error));
    }
}

inline void D3dDevice::EnableAlphaBlend()
{
    if (!m_isAlphaBlendOn)
    {
        m_isAlphaBlendOn = 1;
        m_device->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, 1);
    }
}

inline void D3dDevice::DisableAlphaBlend()
{
    if (m_isAlphaBlendOn)
    {
        m_isAlphaBlendOn = 0;
        m_device->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, 0);
    }
}

inline void D3dDevice::SetTexture(int texture)
{
#ifdef ARRAY_CHECKS
    CheckInitialized(D3DEV_SOURCE, 282);
#endif
    if (m_texture != texture)
    {
        m_texture = texture;
        int error = m_device->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE,
                                             g_textures.GetData(texture, D3DEV_SOURCE, 289).m_handle);
        if (error)
            FatalError(" %s(%d) : *TEXTURE* error setting render state <%s>\n", D3DEV_SOURCE, 290,
                       GetDirect3DError(error));
    }
}

inline void D3dDevice::SetMaterial(int material)
{
    CheckInitialized(D3DEV_SOURCE, 405);
    if (m_material != material)
    {
        m_material = material;
        int error = m_device->SetLightState(D3DLIGHTSTATE_MATERIAL,
                                            g_materials.GetData(material, D3DEV_SOURCE, 408)->m_handle);
        if (error)
            FatalError(" %s(%d) : *MATERIAL* error setting light state <%s>\n", D3DEV_SOURCE, 409,
                       GetDirect3DError(error));
    }
}

inline void D3dDevice::SetZBuffer(int isOn)
{
    if (m_isZBufferOn != isOn)
    {
        m_isZBufferOn = isOn;
        int error = m_device->SetRenderState(D3DRENDERSTATE_ZENABLE, isOn);
        if (error)
            FatalError(" %s(%d) : *ZBUFFER* error setting render state <%s>\n", D3DEV_SOURCE, 336,
                       GetDirect3DError(error));
    }
}

inline void D3dDevice::SetTextureFilter(int filter)
{
    if (m_textureFilter != filter)
    {
        m_textureFilter = filter;
        if (filter == 0)
        {
            int error = m_device->SetRenderState(D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_NEAREST);
            if (error)
                FatalError(" %s(%d) : *FILTERING* error setting light state <%s>\n", D3DEV_SOURCE, 354,
                           GetDirect3DError(error));
            error = m_device->SetRenderState(D3DRENDERSTATE_TEXTUREMIN, D3DFILTER_NEAREST);
            if (error)
                FatalError(" %s(%d) : *FILTERING* error setting light state <%s>\n", D3DEV_SOURCE, 357,
                           GetDirect3DError(error));
        }
        else
        {
            int error = m_device->SetRenderState(D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_LINEAR);
            if (error)
                FatalError(" %s(%d) : *FILTERING* error setting light state <%s>\n", D3DEV_SOURCE, 361,
                           GetDirect3DError(error));
            error = m_device->SetRenderState(D3DRENDERSTATE_TEXTUREMIN, D3DFILTER_LINEAR);
            if (error)
                FatalError(" %s(%d) : *FILTERING* error setting light state <%s>\n", D3DEV_SOURCE, 364,
                           GetDirect3DError(error));
        }
    }
}

inline void D3dDevice::SetShadeMode(int mode)
{
    if (m_shadeMode != mode)
    {
        m_shadeMode = mode;
        int error = m_device->SetRenderState(D3DRENDERSTATE_SHADEMODE, mode);
        if (error)
            FatalError(" %s(%d) : *SHADE MODE* error setting light state <%s>\n", D3DEV_SOURCE, 442,
                       GetDirect3DError(error));
    }
}

inline void D3dDevice::SetFillMode(int mode)
{
    CheckInitialized(D3DEV_SOURCE, 458); // the line is a guess
    if (m_fillMode != mode)
    {
        m_fillMode = mode;
        int error = m_device->SetRenderState(D3DRENDERSTATE_FILLMODE, mode);
        if (error)
            FatalError(" %s(%d) : *FILL MODE* error setting light state <%s>\n", D3DEV_SOURCE, 462,
                       GetDirect3DError(error));
    }
}

inline void D3dDevice::SetTextureBlend(int blend)
{
    if (m_textureBlend != blend)
    {
        m_textureBlend = blend;
        int error = m_device->SetRenderState(D3DRENDERSTATE_TEXTUREMAPBLEND, blend);
        if (error)
            FatalError(" %s(%d) : *BLENDING* error setting render state <%s>\n", D3DEV_SOURCE, 565,
                       GetDirect3DError(error));
    }
}

#endif
