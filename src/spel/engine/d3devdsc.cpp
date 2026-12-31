// What a device can do. Original file: C:\libraries\dx3d\D3devdsc.cpp. The functions before 0x0048ffd0 lie
// between Txformat.cpp and it, and Print lies between it and D3dinfo.cpp; that they belong here is a guess.
// The names are ours.
//
// A question that the driver did not answer gives -1, which counts as a yes where the answer is yes or no.
#include <string.h>

#include "d3dev.h"

#define SOURCE "C:\\libraries\\dx3d\\D3devdsc.cpp"

// FUNCTION: SPEL 0x0048ff50
DeviceDescription::DeviceDescription()
{
    memset(&m_hal, 0, sizeof(m_hal));
    memset(&m_hel, 0, sizeof(m_hel));
    m_isSet = 0;
}

// The original has one function for all empty destructors, 0x004b80b0, and that one has another name here.
DeviceDescription::~DeviceDescription()
{
}

// FUNCTION: SPEL 0x0048ff80
void DeviceDescription::Set(const D3DDEVICEDESC& hal, const D3DDEVICEDESC& hel)
{
    m_hal = hal;
    m_hel = hel;
    m_isSet = 1;
}

// FUNCTION: SPEL 0x0048ffc0
int DeviceDescription::IsHardware()
{
    return m_hal.dwFlags != 0;
}

// FUNCTION: SPEL 0x0048ffd0
int DeviceDescription::GetMinTextureWidth()
{
    if (m_isSet != 1)
        FatalError(" %s(%d) : error description is not available\n", SOURCE, 49);
    if (IsHardware())
        return m_hal.dwMinTextureWidth;
    return m_hel.dwMinTextureWidth;
}

// FUNCTION: SPEL 0x00490010
int DeviceDescription::GetMaxTextureWidth()
{
    if (m_isSet != 1)
        FatalError(" %s(%d) : error description is not available\n", SOURCE, 60);
    if (IsHardware())
        return m_hal.dwMaxTextureWidth;
    return m_hel.dwMaxTextureWidth;
}

// FUNCTION: SPEL 0x00490050
int DeviceDescription::GetMinTextureHeight()
{
    if (m_isSet != 1)
        FatalError(" %s(%d) : error description is not available\n", SOURCE, 72);
    if (IsHardware())
        return m_hal.dwMinTextureHeight;
    return m_hel.dwMinTextureHeight;
}

// FUNCTION: SPEL 0x00490090
int DeviceDescription::GetMaxTextureHeight()
{
    if (m_isSet != 1)
        FatalError(" %s(%d) : error description is not available\n", SOURCE, 83);
    if (IsHardware())
        return m_hal.dwMaxTextureHeight;
    return m_hel.dwMaxTextureHeight;
}

// FUNCTION: SPEL 0x004900d0
int DeviceDescription::HasSystemMemoryTextures()
{
    if (m_isSet != 1)
        FatalError(" %s(%d) : error description is not available\n", SOURCE, 95);
    if (IsHardware())
    {
        if (m_hal.dwFlags & D3DDD_DEVCAPS)
            return m_hal.dwDevCaps & D3DDEVCAPS_TEXTURESYSTEMMEMORY;
    }
    else
    {
        if (m_hel.dwFlags & D3DDD_DEVCAPS)
            return m_hel.dwDevCaps & D3DDEVCAPS_TEXTURESYSTEMMEMORY;
    }
    return -1;
}

// FUNCTION: SPEL 0x00490130
int DeviceDescription::HasVideoMemoryTextures()
{
    if (m_isSet != 1)
        FatalError(" %s(%d) : error description is not available\n", SOURCE, 111);
    if (IsHardware())
    {
        if (m_hal.dwFlags & D3DDD_DEVCAPS)
            return m_hal.dwDevCaps & D3DDEVCAPS_TEXTUREVIDEOMEMORY;
    }
    else
    {
        if (m_hel.dwFlags & D3DDD_DEVCAPS)
            return m_hel.dwDevCaps & D3DDEVCAPS_TEXTUREVIDEOMEMORY;
    }
    return -1;
}

// FUNCTION: SPEL 0x00490190
int DeviceDescription::CanClip()
{
    if (m_isSet != 1)
        FatalError(" %s(%d) : error description is not available\n", SOURCE, 127);
    if (IsHardware())
    {
        if (m_hal.dwFlags & D3DDD_BCLIPPING)
            return m_hal.bClipping;
    }
    else
    {
        if (m_hel.dwFlags & D3DDD_BCLIPPING)
            return m_hel.bClipping;
    }
    return -1;
}

// FUNCTION: SPEL 0x004901e0
int DeviceDescription::IsRgb()
{
    if (m_isSet != 1)
        FatalError(" %s(%d) : error description is not available\n", SOURCE, 159);
    if (IsHardware())
    {
        if (m_hal.dwFlags & D3DDD_COLORMODEL)
            return m_hal.dcmColorModel == D3DCOLOR_RGB;
    }
    else
    {
        if (m_hel.dwFlags & D3DDD_COLORMODEL)
            return m_hel.dcmColorModel == D3DCOLOR_RGB;
    }
    return -1;
}

// FUNCTION: SPEL 0x00490240
int DeviceDescription::GetZBufferDepths()
{
    if (m_isSet != 1)
        FatalError(" %s(%d) : error description is not available\n", SOURCE, 177);
    if (IsHardware())
    {
        if (m_hal.dwFlags & D3DDD_DEVICEZBUFFERBITDEPTH)
            return m_hal.dwDeviceZBufferBitDepth;
    }
    else
    {
        if (m_hel.dwFlags & D3DDD_DEVICEZBUFFERBITDEPTH)
            return m_hel.dwDeviceZBufferBitDepth;
    }
    return -1;
}

// If the device can draw with this number of bits per pixel.
// FUNCTION: SPEL 0x004902a0
int DeviceDescription::CanRender(int bits)
{
    int depth;
    if (m_isSet != 1)
        FatalError(" %s(%d) : error description is not available\n", SOURCE, 195);
    switch (bits)
    {
    case 8:
        depth = DDBD_8;
        break;
    case 16:
        depth = DDBD_16;
        break;
    case 24:
        depth = DDBD_24;
        break;
    case 32:
        depth = DDBD_32;
        break;
    case DDBD_8:
    case DDBD_16:
    case DDBD_24:
    case DDBD_32:
        depth = bits;
        break;
    default:
        FatalError(" %s(%d) : unknown render bitdepth value %d bpp\n", SOURCE, 217, bits);
    }
    if (IsHardware())
    {
        if (m_hal.dwFlags & D3DDD_DEVICERENDERBITDEPTH)
            return m_hal.dwDeviceRenderBitDepth & depth;
    }
    else
    {
        if (m_hel.dwFlags & D3DDD_DEVICERENDERBITDEPTH)
            return m_hel.dwDeviceRenderBitDepth & depth;
    }
    return -1;
}

// FUNCTION: SPEL 0x004903b0
int DeviceDescription::GetMaxLights()
{
    if (m_isSet != 1)
        FatalError(" %s(%d) : error description is not available\n", SOURCE, 234);
    if (IsHardware())
    {
        if (m_hal.dwFlags & D3DDD_LIGHTINGCAPS)
            return m_hal.dlcLightingCaps.dwNumLights;
    }
    else
    {
        if (m_hel.dwFlags & D3DDD_LIGHTINGCAPS)
            return m_hel.dlcLightingCaps.dwNumLights;
    }
    return -1;
}

// FUNCTION: SPEL 0x00490400
int DeviceDescription::HasDirectionalLights()
{
    if (m_isSet != 1)
        FatalError(" %s(%d) : error description is not available\n", SOURCE, 250);
    if (IsHardware())
    {
        if (m_hal.dwFlags & D3DDD_LIGHTINGCAPS)
            return m_hal.dlcLightingCaps.dwCaps & D3DLIGHTCAPS_DIRECTIONAL;
    }
    else
    {
        if (m_hel.dwFlags & D3DDD_LIGHTINGCAPS)
            return m_hel.dlcLightingCaps.dwCaps & D3DLIGHTCAPS_DIRECTIONAL;
    }
    return -1;
}

// FUNCTION: SPEL 0x00490460
int DeviceDescription::HasParallelLights()
{
    if (m_isSet != 1)
        FatalError(" %s(%d) : error description is not available\n", SOURCE, 266);
    if (IsHardware())
    {
        if (m_hal.dwFlags & D3DDD_LIGHTINGCAPS)
            return m_hal.dlcLightingCaps.dwCaps & D3DLIGHTCAPS_PARALLELPOINT;
    }
    else
    {
        if (m_hel.dwFlags & D3DDD_LIGHTINGCAPS)
            return m_hel.dlcLightingCaps.dwCaps & D3DLIGHTCAPS_PARALLELPOINT;
    }
    return -1;
}

// FUNCTION: SPEL 0x004904c0
int DeviceDescription::HasPointLights()
{
    if (m_isSet != 1)
        FatalError(" %s(%d) : error description is not available\n", SOURCE, 282);
    if (IsHardware())
    {
        if (m_hal.dwFlags & D3DDD_LIGHTINGCAPS)
            return m_hal.dlcLightingCaps.dwCaps & D3DLIGHTCAPS_POINT;
    }
    else
    {
        if (m_hel.dwFlags & D3DDD_LIGHTINGCAPS)
            return m_hel.dlcLightingCaps.dwCaps & D3DLIGHTCAPS_POINT;
    }
    return -1;
}

// FUNCTION: SPEL 0x00490520
int DeviceDescription::HasSpotLights()
{
    if (m_isSet != 1)
        FatalError(" %s(%d) : error description is not available\n", SOURCE, 298);
    if (IsHardware())
    {
        if (m_hal.dwFlags & D3DDD_LIGHTINGCAPS)
            return m_hal.dlcLightingCaps.dwCaps & D3DLIGHTCAPS_SPOT;
    }
    else
    {
        if (m_hel.dwFlags & D3DDD_LIGHTINGCAPS)
            return m_hel.dlcLightingCaps.dwCaps & D3DLIGHTCAPS_SPOT;
    }
    return -1;
}

// FUNCTION: SPEL 0x00490580
void DeviceDescription::Print()
{
    Log("**** Device description ****\n");
    if (IsRgb())
    {
        if (IsHardware())
            Log("Type             : HARDWARE RGB driver\n");
        else
            Log("Type             : SOFTWARE RGB driver\n");
    }
    else
    {
        if (IsHardware())
            Log("Type             : HARDWARE RAMP driver\n");
        else
            Log("Type             : SOFTWARE RAMP driver\n");
    }
    Log("Render bitdepths : %s %s %s %s\n", CanRender(8) ? "8 bpp" : ",", CanRender(16) ? "16 bpp" : ",",
        CanRender(24) ? "24 bpp" : ",", CanRender(32) ? "32 bpp" : ".");
    Log("Zbuffer bitdepth : %d bpp\n", GetZBufferDepths());
    Log("**** Light information ****\n");
    Log("Maximum lights   : %d\n", GetMaxLights());
    Log("Allowed types    : ");
    if (HasSpotLights())
        Log("spot");
    if (HasPointLights())
        Log(", point");
    if (HasParallelLights())
        Log(", parallel");
    if (HasDirectionalLights())
        Log(", directional lights\n");
    else
        Log("lights\n");
    Log("**** Texture information ****\n");
    if (HasSystemMemoryTextures())
        Log("Texture memory   : SYSTEM\n");
    if (HasVideoMemoryTextures())
        Log("Texture memory   : VIDEO\n");
    Log("Min texture size : (%d,%d)\n", GetMinTextureWidth(), GetMinTextureHeight());
    Log("Max texture size : (%d,%d)\n", GetMaxTextureWidth(), GetMaxTextureHeight());
    Log("**** Miscellaneous ****\n");
    Log("Clipping         : %s\n", CanClip() ? "yes" : "no");
}
