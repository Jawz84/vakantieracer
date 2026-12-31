// The Direct3D device. Original files: d3dev.h and d3dev.inl, beside array.hpp. The names are ours.
#ifndef D3DEV_H
#define D3DEV_H

#include "vector.h"

#include <d3d.h>

#include "../dxdraw/initlib.h"
#include "../t_array.h"

#define D3DEV_SOURCE DX3D_DIRECTORY "d3dev.inl"

// Original file: D3devdsc.cpp.
class DeviceDescription
{
public:
    DeviceDescription();                                          // 0x0048ff50
    ~DeviceDescription();

    D3DDEVICEDESC m_hal;
    D3DDEVICEDESC m_hel;
    int m_isSet;
};

class D3dDevice : public DeviceDescription
{
public:
    D3dDevice();                    // 0x0048c680
    ~D3dDevice();                   // 0x0048c810
    int Create(GUID guid);          // 0x0048cce0

    void SetView(D3DMATRIX view);
    void SetTextureFilter(int filter);
    void SetShadeMode(int mode);
    void SetTextureBlend(int blend);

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

const char* GetDirect3DError(int error);  // 0x0048c370

inline IDirect3DDevice2* GetDevice()
{
    return g_d3dDevice.m_device;
}

inline void D3dDevice::SetView(D3DMATRIX view)
{
    m_view = view;
    int error = m_device->SetTransform(D3DTRANSFORMSTATE_VIEW, &m_view);
    if (error)
        FatalError(" %s(%d) : *FOG* error setting transform state <%s>\n", D3DEV_SOURCE, 54, GetDirect3DError(error));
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
