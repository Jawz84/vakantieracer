// The Direct3D device. Original file: C:\libraries\dx3d\D3dev.cpp. The functions before 0x0048c860 lie
// between Mesh.cpp and it; that they belong here is a guess. The names are ours.
#define ARRAY_CHECKS

#include "d3dev.h"

#include "../dxdraw/surface.h"
#include "d3dinfo.h"
#include "d3dlib.h"
#include "d3dutils.h"
#include "math3d.h"
#include "viewport.h"

#define SOURCE "C:\\libraries\\dx3d\\D3dev.cpp"

// The text of an error from Direct3D.
// FUNCTION: SPEL 0x0048c370
const char* GetDirect3DError(int error)
{
    switch (error)
    {
    case D3DERR_BADMAJORVERSION:
        return "Bad major version";
    case D3DERR_BADMINORVERSION:
        return "Bad minor version";
    case D3DERR_EXECUTE_CLIPPED_FAILED:
        return "clipped execute failed";
    case D3DERR_EXECUTE_CREATE_FAILED:
        return "create execute failed";
    case D3DERR_EXECUTE_DESTROY_FAILED:
        return "destroy execute failed";
    case D3DERR_EXECUTE_FAILED:
        return "execute failed";
    case D3DERR_EXECUTE_LOCK_FAILED:
        return "execute lock failed";
    case D3DERR_EXECUTE_LOCKED:
        return "execute locked";
    case D3DERR_EXECUTE_NOT_LOCKED:
        return "execute not locked";
    case D3DERR_EXECUTE_UNLOCK_FAILED:
        return "execute unlock failed";
    case D3DERR_LIGHT_SET_FAILED:
        return "Light set failed";
    case D3DERR_MATERIAL_CREATE_FAILED:
        return "Material create failed";
    case D3DERR_MATERIAL_DESTROY_FAILED:
        return "Material destroy failed";
    case D3DERR_MATERIAL_GETDATA_FAILED:
        return "Material get data failed";
    case D3DERR_MATERIAL_SETDATA_FAILED:
        return "Material set data failed";
    case D3DERR_MATRIX_CREATE_FAILED:
        return "Matrix create failed";
    case D3DERR_MATRIX_DESTROY_FAILED:
        return "Matrix destroy failed";
    case D3DERR_MATRIX_GETDATA_FAILED:
        return "Matrix get data failed";
    case D3DERR_MATRIX_SETDATA_FAILED:
        return "Matrix set data failed";
    case D3DERR_SCENE_BEGIN_FAILED:
        return "Scene begin failed";
    case D3DERR_SCENE_END_FAILED:
        return "Scene end failed";
    case D3DERR_SCENE_IN_SCENE:
        return "Scene in scene error";
    case D3DERR_SCENE_NOT_IN_SCENE:
        return "Scene not in scene error";
    case D3DERR_SETVIEWPORTDATA_FAILED:
        return "Set viewport failed";
    case D3DERR_TEXTURE_CREATE_FAILED:
        return "Create texture failed";
    case D3DERR_TEXTURE_DESTROY_FAILED:
        return "Destroy texture failed";
    case D3DERR_TEXTURE_GETSURF_FAILED:
        return "Get texture surface failed";
    case D3DERR_TEXTURE_LOAD_FAILED:
        return "Texture load failed";
    case D3DERR_TEXTURE_LOCK_FAILED:
        return "Texture lock failed";
    case D3DERR_TEXTURE_LOCKED:
        return "Texture locked";
    case D3DERR_TEXTURE_NO_SUPPORT:
        return "No texture support";
    case D3DERR_TEXTURE_NOT_LOCKED:
        return "Texture not locked";
    case D3DERR_TEXTURE_SWAP_FAILED:
        return "Texture swap failed";
    case D3DERR_TEXTURE_UNLOCK_FAILED:
        return "Texture unlock failed";
    case D3DERR_DEVICEAGGREGATED:
        return "D3DERR_DEVICEAGGREGATED";
    case D3DERR_INITFAILED:
        return "D3DERR_INITFAILED";
    case D3DERR_INBEGIN:
        return "D3DERR_INBEGIN";
    case D3DERR_INVALID_DEVICE:
        return "D3DERR_INVALID_DEVICE";
    case D3DERR_INVALIDCURRENTVIEWPORT:
        return "D3DERR_INVALIDCURRENTVIEWPORT";
    case D3DERR_INVALIDPALETTE:
        return "D3DERR_INVALIDPALETTE";
    case D3DERR_INVALIDPRIMITIVETYPE:
        return "D3DERR_INVALIDPRIMITIVETYPE";
    case D3DERR_INVALIDVERTEXTYPE:
        return "D3DERR_INVALIDVERTEXTYPE";
    case D3DERR_LIGHTHASVIEWPORT:
        return "D3DERR_LIGHTHASVIEWPORT";
    case D3DERR_LIGHTNOTINTHISVIEWPORT:
        return "D3DERR_LIGHTNOTINTHISVIEWPORT";
    case D3DERR_NOTINBEGIN:
        return "D3DERR_NOTINBEGIN";
    case D3DERR_NOVIEWPORTS:
        return "D3DERR_NOVIEWPORTS";
    case D3DERR_SURFACENOTINVIDMEM:
        return "D3DERR_SURFACENOTINVIDMEM";
    case D3DERR_TEXTURE_BADSIZE:
        return "D3DERR_TEXTURE_BADSIZE";
    case D3DERR_VIEWPORTDATANOTSET:
        return "D3DERR_VIEWPORTDATANOTSET";
    case D3DERR_VIEWPORTHASNODEVICE:
        return "D3DERR_VIEWPORTHASNODEVICE";
    case D3DERR_ZBUFF_NEEDS_SYSTEMMEMORY:
        return "D3DERR_ZBUFF_NEEDS_SYSTEMMEMORY";
    case D3DERR_ZBUFF_NEEDS_VIDEOMEMORY:
        return "D3DERR_ZBUFF_NEEDS_VIDEOMEMORY";
    default:
        return GetDirectDrawError(error);
    }
}

// GLOBAL: SPEL 0x0058af78
D3dDevice g_d3dDevice;

// FUNCTION: SPEL 0x0048c640
int OpenDevice(int screen)
{
    return g_d3dDevice.Open(screen);
}

// FUNCTION: SPEL 0x0048c650
int OpenDevice(int screen, int type)
{
    return g_d3dDevice.Open(screen, type);
}

// FUNCTION: SPEL 0x0048c670
void CloseDevice()
{
    g_d3dDevice.Close();
}

// FUNCTION: SPEL 0x0048c680
D3dDevice::D3dDevice()
{
    Vector3 from(2.0f, 30.0f, 30.0f);
    Vector3 at(0.0f, 0.0f, 0.0f);
    Vector3 up(0.0f, 1.0f, 0.0f);
    m_isInitialized = 0;
    m_screen = SCREEN_FRONT;
    m_view = GetViewMatrix(from, at, up, 0.0f);
    m_projection = GetProjectionMatrix(10.0f, 12500.0f, PI * 0.2f);
    m_world = g_identityMatrix;
    m_isFogOn = 0;
    m_fogColor = 0xffffff;
    m_perspective = 1;
    m_fogStart = 3.25f;
    m_fogEnd = 50.0f;
    m_fogMode = 3;
    m_unk0x2b8 = 0;
    m_fogDensity = 0.8f;
    m_textureFilter = 0;
    m_fillMode = D3DFILL_SOLID;
    m_unk0x2a8 = 0;
    m_texture = -1;
    m_shadeMode = D3DSHADE_GOURAUD;
    m_isZBufferOn = 1;
    m_colorKey = 1;
    m_unk0x2b0 = 2;
    m_textureBlend = D3DTBLEND_DECAL;
    m_material = -1;
    m_isAlphaBlendOn = 0;
}

// FUNCTION: SPEL 0x0048c810
D3dDevice::~D3dDevice()
{
    Close();
}

// Gives the new device all that was set before.
// FUNCTION: SPEL 0x0048c860
void D3dDevice::Restore()
{
    SetProjection(m_projection);
    SetView(m_view);
    SetWorld(m_world);
    int error = m_device->SetRenderState(D3DRENDERSTATE_TEXTUREPERSPECTIVE, m_perspective);
    if (error)
        FatalError(" %s(%d) : *TEXTURE* error setting render state <%s>\n", SOURCE, 133, GetDirect3DError(error));
    error = m_device->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, m_colorKey);
    if (error)
        FatalError(" %s(%d) : *COLORKEY* error setting render state <%s>\n", SOURCE, 136, GetDirect3DError(error));
    error = m_device->SetRenderState(D3DRENDERSTATE_ZENABLE, m_isZBufferOn);
    if (error)
        FatalError(" %s(%d) : *ZBUFFER* error setting render state <%s>\n", SOURCE, 139, GetDirect3DError(error));
    error = m_device->SetRenderState(D3DRENDERSTATE_TEXTUREMAPBLEND, m_textureBlend);
    if (error)
        FatalError(" %s(%d) : *BLENDING* error setting render state <%s>\n", SOURCE, 142, GetDirect3DError(error));
    EnableFog(m_isFogOn);
}

// FUNCTION: SPEL 0x0048cce0
int D3dDevice::Create(GUID guid)
{
    m_guid = guid;
    Log("Creating d3d_device with GUID:%d\n", guid);
    switch (m_screen)
    {
    case SCREEN_FRONT:
        return g_direct3d->CreateDevice(guid, g_frontSurface, &m_device);
    case SCREEN_BACK:
        return g_direct3d->CreateDevice(guid, g_backSurface, &m_device);
    case SCREEN_BUFFER:
        return g_direct3d->CreateDevice(guid, g_bufferScreen, &m_device);
    default:
        FatalError(" %s(%d) : Illegal focus for 3d device\n", SOURCE, 181);
    }
    return 0;
}

// Takes the graphics card, and when that does not work or there are only 256 colors, the processor.
// FUNCTION: SPEL 0x0048cdd0
int D3dDevice::Open(int screen)
{
    DeviceInfo info(100);
    m_screen = screen;
    if (g_screenBits > 8)
    {
        m_type = DEVICE_HAL;
        if (Create(IID_IDirect3DHALDevice))
        {
            m_type = DEVICE_RGB;
            if (Create(IID_IDirect3DRGBDevice))
                return 0;
        }
    }
    else
    {
        m_type = DEVICE_RAMP;
        m_unk0x2b0 = 1;
        if (Create(IID_IDirect3DRampDevice))
            return 0;
    }
    m_isInitialized = 1;
    ReadDescription();
    Restore();
    return 1;
}

// FUNCTION: SPEL 0x0048cf30
int D3dDevice::Open(int screen, int type)
{
    m_screen = screen;
    m_type = type;
    switch (type)
    {
    case DEVICE_HAL:
        if (Create(IID_IDirect3DHALDevice))
            return 0;
        break;
    case DEVICE_RGB:
        if (Create(IID_IDirect3DRGBDevice))
            return 0;
        break;
    case DEVICE_RAMP:
        if (Create(IID_IDirect3DRampDevice))
            return 0;
        break;
    default:
        FatalError(" %s(%d) : requested unknown device type\n", SOURCE, 272);
    }
    m_isInitialized = 1;
    ReadDescription();
    Restore();
    return 1;
}

// FUNCTION: SPEL 0x0048d040
void D3dDevice::Close()
{
    if (m_isInitialized == 1)
    {
        m_device->Release();
        m_isInitialized = 0;
    }
}

// FUNCTION: SPEL 0x0048d070
void D3dDevice::ReadDescription()
{
    CheckInitialized(SOURCE, 298);
    D3DDEVICEDESC hal;
    D3DDEVICEDESC hel;
    hal.dwSize = sizeof(hal);
    hel.dwSize = sizeof(hel);
    int error = m_device->GetCaps(&hal, &hel);
    if (error)
        FatalError(" %s(%d) : error getting device caps <%s>\n", SOURCE, 304, GetDirect3DError(error));
    Set(hal, hel);
    Print();
}
