// The Direct3D device and the inline functions that set its states. Original file:
// Libs\Win3DLib\Include\d3dev.inl. The names are ours.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#ifndef D3DEV_H
#define D3DEV_H

#include "vector.h"

#include <d3d.h>

#include "../dxdraw/initlib.h"

#define D3DEV_SOURCE "..\\..\\Libs\\Win3DLib\\Include\\d3dev.inl"

const char* GetDirect3DError(int error); // 0x0048c370

extern IDirect3DDevice2* g_device; // 0x0058b1d4

// What the device was last set to.
extern int g_deviceTextureBlend;  // 0x0058b21c
extern int g_deviceTextureFilter; // 0x0058b22c
extern int g_deviceShadeMode;     // 0x0058b238

inline void SetTextureBlend(int blend)
{
    if (g_deviceTextureBlend != blend)
    {
        g_deviceTextureBlend = blend;
        int error = g_device->SetRenderState(D3DRENDERSTATE_TEXTUREMAPBLEND, blend);
        if (error)
            FatalError(" %s(%d) : *BLENDING* error setting render state <%s>\n", D3DEV_SOURCE, 565,
                       GetDirect3DError(error));
    }
}

inline void SetTextureFilter(int filter)
{
    if (g_deviceTextureFilter != filter)
    {
        g_deviceTextureFilter = filter;
        if (filter == 0)
        {
            int error = g_device->SetRenderState(D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_NEAREST);
            if (error)
                FatalError(" %s(%d) : *FILTERING* error setting light state <%s>\n", D3DEV_SOURCE, 354,
                           GetDirect3DError(error));
            error = g_device->SetRenderState(D3DRENDERSTATE_TEXTUREMIN, D3DFILTER_NEAREST);
            if (error)
                FatalError(" %s(%d) : *FILTERING* error setting light state <%s>\n", D3DEV_SOURCE, 357,
                           GetDirect3DError(error));
        }
        else
        {
            int error = g_device->SetRenderState(D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_LINEAR);
            if (error)
                FatalError(" %s(%d) : *FILTERING* error setting light state <%s>\n", D3DEV_SOURCE, 361,
                           GetDirect3DError(error));
            error = g_device->SetRenderState(D3DRENDERSTATE_TEXTUREMIN, D3DFILTER_LINEAR);
            if (error)
                FatalError(" %s(%d) : *FILTERING* error setting light state <%s>\n", D3DEV_SOURCE, 364,
                           GetDirect3DError(error));
        }
    }
}

inline void SetShadeMode(int mode)
{
    if (g_deviceShadeMode != mode)
    {
        g_deviceShadeMode = mode;
        int error = g_device->SetRenderState(D3DRENDERSTATE_SHADEMODE, mode);
        if (error)
            FatalError(" %s(%d) : *SHADE MODE* error setting light state <%s>\n", D3DEV_SOURCE, 442,
                       GetDirect3DError(error));
    }
}

#endif
