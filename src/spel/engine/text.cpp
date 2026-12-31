// The textures. Original file: C:\libraries\dx3d\text.cpp. The names are ours, except T_ARRAY.
#define ARRAY_CHECKS

#include "texture.h"

#include "../dxdraw/pal.h"
#include "../dxdraw/pformat.h"
#include "../dxdraw/surface.h"
#include "d3dev.h"
#include "material.h"
#include "txformat.h"

#include <string.h>

#define SOURCE "C:\\libraries\\dx3d\\text.cpp"

int GetFreeTexture();
int GetLowestBit(int number); // 0x00485bf0
void GetTextureColorKey(DDCOLORKEY* key);
void SetColorParts(DDPIXELFORMAT format); // 0x00497410
extern DDPIXELFORMAT g_screenFormat;      // 0x005907a0

// 0x00494cf0
IDirectDrawSurface* LoadPcx(const char* name, int* width, int* height, int capabilities, DDPIXELFORMAT* format);
// 0x0048d980
IDirectDrawSurface* LoadTga(const char* name, int* width, int* height, int capabilities, DDPIXELFORMAT* format);

// GLOBAL: SPEL 0x00508e94
float g_mainTextureParts = 16.0f;

// A number of the palette.
// GLOBAL: SPEL 0x00508e98
int g_textureColorKey = 254;

// GLOBAL: SPEL 0x0058aec8
// g_textures
T_ARRAY<Texture> g_textures("c_texture", "_d3d_texture_ptr");

// GLOBAL: SPEL 0x0058af10
float g_mainTextureX;

// GLOBAL: SPEL 0x0058af14
float g_mainTextureY;

// GLOBAL: SPEL 0x0058af18
float g_mainTexturePartWidth;

// GLOBAL: SPEL 0x0058af1c
float g_mainTexturePartHeight;

// GLOBAL: SPEL 0x0058af20
int g_isTextureSquare = 0;

// GLOBAL: SPEL 0x0058af24
int g_textureSource = TEXTURE_SOURCE_PCX;

// FUNCTION: SPEL 0x004870c0
void SetTextureSource(int source)
{
    switch (source)
    {
    case TEXTURE_SOURCE_PCX:
        g_textureSource = TEXTURE_SOURCE_PCX;
        break;
    case TEXTURE_SOURCE_TGA:
        g_textureSource = TEXTURE_SOURCE_TGA;
        break;
    default:
        FatalError("%s[%d] : Unknown texture source type (%d)\n", SOURCE, 53, source);
    }
}

// FUNCTION: SPEL 0x00487100
void SetTextureSquare(int isSquare)
{
    g_isTextureSquare = isSquare != 0;
}

// Into how many parts, across and down, the main texture is divided.
// FUNCTION: SPEL 0x00487120
void SetMainTextureParts(float parts)
{
    if (parts <= 1.0 || parts > 256.0)
        FatalError(" %s(%d) : illegal texture partion %f\n", SOURCE, 74, parts);
    g_mainTextureParts = parts;
}

// FUNCTION: SPEL 0x00487190
void LoadMainTexture(const char* name)
{
    int isSquare = g_isTextureSquare;
    g_isTextureSquare = 1;
    if (LoadTexture(name) != 0)
        FatalError(" %s(%d) : main accummulator texture is not index 0 (must be the first texture added)\n", SOURCE,
                   88);
    g_materials.GetData(g_defaultMaterial, SOURCE, 91)->SetTexture(0);
    g_d3dDevice.SetTexture(0);
    g_isTextureSquare = isSquare;
}

// FUNCTION: SPEL 0x00487400
void InitTextures(int count)
{
    g_textures.Allocate(count);
    g_mainTextureX = 0.0f;
    g_mainTextureY = 0.0f;
    g_mainTexturePartHeight = g_mainTexturePartWidth = 1.0 / g_mainTextureParts;
}

// FUNCTION: SPEL 0x00487440
int RestoreTextures()
{
    for (int i = 0; i < g_textures.m_count; i++)
    {
        if (g_textures.IsUsed(i))
        {
            if (g_textures.GetData(i, SOURCE, 146).m_deviceSurface)
            {
                if (g_textures.GetData(i, SOURCE, 147).m_deviceSurface->IsLost())
                {
                    g_textures.GetData(i, SOURCE, 148).m_deviceSurface->Restore();
                    ReloadTexture(i);
                }
            }
        }
    }
    return -1;
}

// FUNCTION: SPEL 0x00487680
int LoadTexture(const char* name)
{
    int texture = GetFreeTexture();
    g_textures.GetData(texture, SOURCE, 161).Load(name, 0);
    g_textures.GetData(texture, SOURCE, 162).m_left = 0.0f;
    g_textures.GetData(texture, SOURCE, 163).m_top = 0.0f;
    g_textures.GetData(texture, SOURCE, 164).m_right = 1.0f;
    g_textures.GetData(texture, SOURCE, 165).m_bottom = 1.0f;
    g_textures.GetData(texture, SOURCE, 166).m_isInMainTexture = 0;
    return texture;
}

// FUNCTION: SPEL 0x00487990
int GetFreeTexture()
{
    return g_textures.New();
}

// The same as LoadTexture, but the picture stays in the memory of the computer only.
// FUNCTION: SPEL 0x00487a30
int LoadMemoryTexture(const char* name)
{
    int texture = GetFreeTexture();
    g_textures.GetData(texture, SOURCE, 177).Load(name, 4);
    g_textures.GetData(texture, SOURCE, 178).m_left = 0.0f;
    g_textures.GetData(texture, SOURCE, 179).m_top = 0.0f;
    g_textures.GetData(texture, SOURCE, 180).m_right = 1.0f;
    g_textures.GetData(texture, SOURCE, 181).m_bottom = 1.0f;
    g_textures.GetData(texture, SOURCE, 182).m_isInMainTexture = 0;
    return texture;
}

// FUNCTION: SPEL 0x00487d40
int AddToMainTexture(const char* name)
{
    int texture = GetFreeTexture();
    g_textures.GetData(texture, SOURCE, 192).AddTo(name, 0);
    g_textures.GetData(texture, SOURCE, 193).m_isInMainTexture = 1;
    return texture;
}

// FUNCTION: SPEL 0x00487ea0
Texture::Texture()
{
    m_handle = 0;
    m_memorySurface = 0;
    m_deviceSurface = 0;
    m_memoryTexture = 0;
    m_deviceTexture = 0;
    m_width = 0;
    m_height = 0;
    m_capabilities = 0;
    m_isLoaded = 0;
}

// FUNCTION: SPEL 0x00487ed0
Texture::~Texture()
{
    Release();
}

// The name is cut off at the point, and the kind of file that SetTextureSource chose is put behind it. A name of
// 14 letters or more without a point does not get its end: path[14] is never set, also in the original.
// FUNCTION: SPEL 0x00487f20
IDirectDrawSurface* LoadPicture(const char* name, int* width, int* height, int capabilities, DDPIXELFORMAT* format)
{
    IDirectDrawSurface* surface;
    char path[128];
    strncpy(path, name, 14);
    path[15] = 0;
    char* point = strstr(path, ".");
    if (point)
        *point = 0;
    switch (g_textureSource)
    {
    case TEXTURE_SOURCE_PCX:
        strcat(path, ".pcx");
        surface = LoadPcx(path, width, height, capabilities, format);
        break;
    case TEXTURE_SOURCE_TGA:
        strcat(path, ".tga");
        surface = LoadTga(path, width, height, capabilities, format);
        break;
    default:
        FatalError("%s[%d] : Unknown texture source type (%d)\n", SOURCE, 276, g_textureSource);
    }
    return surface;
}

// The sizes are powers of 2. When the card refuses the texture for its size, the picture is made square.
// FUNCTION: SPEL 0x00488060
int Texture::Load(const char* name, int capabilities)
{
    int width;
    int height;
    m_name = name;
    m_capabilities = capabilities;
    SetColorParts(*GetTexturePixelFormat());
    m_memorySurface =
        LoadPicture(name, &width, &height, DDSCAPS_TEXTURE | DDSCAPS_SYSTEMMEMORY, GetTexturePixelFormat());
    SetColorParts(*GetTexturePixelFormat());
    m_width = width;
    m_height = height;
    int mustBeSquare = 0;
    int error;
again:
    if (m_width != m_height && (g_isTextureSquare || mustBeSquare))
    {
        int power = GetLowestBit(m_width);
        power += GetLowestBit(m_height);
        power /= 2;
        m_width = 1;
        m_width <<= power;
        width = m_width;
        height = m_height = width;
        IDirectDrawSurface* surface =
            CreateSurface(width, height, DDSCAPS_TEXTURE | DDSCAPS_SYSTEMMEMORY, GetTexturePixelFormat());
        error = surface->Blt(0, m_memorySurface, 0, DDBLT_WAIT, 0);
        if (error)
            FatalError(" %s(%d) : blt_surf_2_surf blitting error (%s).", SOURCE, 343, GetDirectDrawError(error));
        m_memorySurface->Release();
        m_memorySurface = surface;
    }
    error = m_memorySurface->QueryInterface(IID_IDirect3DTexture2, (void**)&m_memoryTexture);
    if (error)
    {
        if (error != D3DERR_TEXTURE_BADSIZE)
            FatalError(" %s(%d) : D3DError : %s\n", SOURCE, 356, GetDirect3DError(error));
        else if (g_d3dDevice.IsHardware())
        {
            mustBeSquare = 1;
            goto again;
        }
    }
    if (g_d3dDevice.IsHardware())
    {
        if (capabilities != 4)
        {
            Log("************** HAL EXISTS **************\n");
            m_deviceSurface = CreateSurface(width, height, DDSCAPS_ALLOCONLOAD | DDSCAPS_VIDEOMEMORY | DDSCAPS_TEXTURE,
                                            GetTexturePixelFormat());
            error = m_deviceSurface->QueryInterface(IID_IDirect3DTexture2, (void**)&m_deviceTexture);
            if (error)
                FatalError(" %s(%d) : D3DError query texture interface : %s\n", SOURCE, 379, GetDirect3DError(error));
            error = m_deviceTexture->Load(m_memoryTexture);
            if (error)
                FatalError(" %s(%d) : D3DError texture load : %s\n", SOURCE, 384, GetDirect3DError(error));
            m_isLoaded = 1;
        }
    }
    else
    {
        Log("************** NO HAL **************\n");
        m_deviceSurface = m_memorySurface;
        m_deviceSurface->AddRef();
        if (GetTextureFormatType() == TEXTURE_FORMAT_PALETTE_8)
        {
            Log("Setting texture palette\n");
            error = m_memorySurface->SetPalette(g_directDrawPalette);
            if (error)
                FatalError(" %s(%d) : D3DError setting device texture palette : %s\n", SOURCE, 402,
                           GetDirect3DError(error));
            error = m_deviceSurface->SetPalette(g_directDrawPalette);
            if (error)
                FatalError(" %s(%d) : D3DError setting device texture palette : %s\n", SOURCE, 405,
                           GetDirect3DError(error));
        }
        error = m_deviceSurface->QueryInterface(IID_IDirect3DTexture2, (void**)&m_deviceTexture);
        if (error)
            FatalError(" %s(%d) : D3DError query texture interface : %s\n", SOURCE, 412, GetDirect3DError(error));
    }
    DDCOLORKEY key;
    GetTextureColorKey(&key);
    error = m_memorySurface->SetColorKey(DDCKEY_SRCBLT, &key);
    if (error)
        FatalError(" %s(%d) : failed to set memory color key(%s)\n", SOURCE, 420, GetDirectDrawError(error));
    if (capabilities != 4)
    {
        error = m_deviceSurface->SetColorKey(DDCKEY_SRCBLT, &key);
        if (error)
            FatalError(" %s(%d) : D3DError SetColorKey : %s \n", SOURCE, 424, GetDirectDrawError(error));
    }
    if (g_d3dDevice.IsHardware())
    {
        if (capabilities != 4)
        {
            IDirect3DDevice2* device = g_d3dDevice.m_device;
            error = m_deviceTexture->GetHandle(device, &m_handle);
            if (error)
            {
                if (error == D3DERR_TEXTURE_BADSIZE)
                {
                    m_deviceTexture->Release();
                    if (g_d3dDevice.IsHardware())
                    {
                        mustBeSquare = 1;
                        goto again;
                    }
                }
                else
                    FatalError(" %s(%d) : D3DError get texturehandle : %s\n", SOURCE, 433, GetDirect3DError(error));
            }
        }
    }
    else
    {
        IDirect3DDevice2* device = g_d3dDevice.m_device;
        error = m_memoryTexture->GetHandle(device, &m_handle);
        if (error)
            FatalError(" %s(%d) : D3DError get texturehandle : %s\n", SOURCE, 446, GetDirect3DError(error));
    }
    SetColorParts(g_screenFormat);
    return 0;
}

// Puts the picture in the next free place of the main texture, the first one.
// FUNCTION: SPEL 0x00488490
int Texture::AddTo(const char* name, int capabilities)
{
    int width;
    int height;
    m_name = name;
    m_capabilities = capabilities;
    SetColorParts(*GetTexturePixelFormat());
    m_memorySurface =
        LoadPicture(name, &width, &height, DDSCAPS_TEXTURE | DDSCAPS_SYSTEMMEMORY, GetTexturePixelFormat());
    SetColorParts(*GetTexturePixelFormat());
    m_width = width;
    m_height = height;
    m_left = g_mainTextureX;
    m_right = g_mainTextureX + g_mainTexturePartWidth;
    m_top = g_mainTextureY;
    m_bottom = g_mainTextureY + g_mainTexturePartHeight;
    RECT destination;
    destination.left = g_textures.GetData(0, SOURCE, 496).m_width * m_left;
    destination.right = g_textures.GetData(0, SOURCE, 497).m_width * m_right;
    destination.top = g_textures.GetData(0, SOURCE, 498).m_height * m_top;
    destination.bottom = g_textures.GetData(0, SOURCE, 499).m_height * m_bottom;
    Log("dest %d,%d: %d,%d\n", destination.left, destination.top, destination.right, destination.bottom);
    RECT source;
    source.left = 0;
    source.right = m_width;
    source.top = 0;
    source.bottom = m_height;
    Log("src %d,%d: %d,%d\n", source.left, source.top, source.right, source.bottom);
    int error = g_textures.GetData(0, SOURCE, 512).m_memorySurface->Blt(&destination, m_memorySurface, &source,
                                                                        DDBLT_WAIT, 0);
    if (error)
        FatalError(" %s(%d) : blt_surf_2_surf blitting error (%s).", SOURCE, 513, GetDirectDrawError(error));
    m_memorySurface->Release();
    m_memorySurface = 0;
    g_mainTextureX += g_mainTexturePartWidth;
    if (g_mainTextureX >= 1.0)
    {
        g_mainTextureY += g_mainTexturePartHeight;
        if (g_mainTextureY >= 1.0)
            FatalError("%s[%d] : out of main texture space for software texture <%s>\n", SOURCE, 524, name);
        g_mainTextureX = 0.0f;
    }
    SetColorParts(g_screenFormat);
    if (g_d3dDevice.IsHardware())
        ReloadTexture(0);
    return 0;
}

// FUNCTION: SPEL 0x00488950
void Texture::Release()
{
    if (m_memorySurface)
    {
        m_memorySurface->Release();
        m_memorySurface = 0;
    }
    if (m_deviceSurface)
    {
        m_deviceSurface->Release();
        m_deviceSurface = 0;
    }
    if (m_memoryTexture)
    {
        m_memoryTexture->Release();
        m_memoryTexture = 0;
    }
    if (m_deviceTexture)
    {
        m_deviceTexture->Release();
        m_deviceTexture = 0;
    }
    m_width = 0;
    m_height = 0;
    m_capabilities = 0;
    m_isLoaded = 0;
}

// FUNCTION: SPEL 0x004889b0
void ReloadTexture(int texture)
{
    if (texture < 0 || texture > g_textures.m_count)
        FatalError(" %s(%d) : Illegal texturenumber (%d) to reload\n", SOURCE, 604, texture);
    if (g_d3dDevice.IsHardware())
    {
        if (g_textures.GetData(texture, SOURCE, 610).m_isInMainTexture == 1)
        {
            int error = g_textures.GetData(0, SOURCE, 611).m_deviceTexture->Load(
                g_textures.GetData(0, SOURCE, 611).m_memoryTexture);
            if (error)
                FatalError(" %s(%d) : D3DError get texturehandle : %s\n", SOURCE, 612, GetDirect3DError(error));
        }
        else
        {
            int error = g_textures.GetData(texture, SOURCE, 615).m_deviceTexture->Load(
                g_textures.GetData(texture, SOURCE, 615).m_memoryTexture);
            if (error)
                FatalError(" %s(%d) : D3DError get texturehandle : %s\n", SOURCE, 616, GetDirect3DError(error));
        }
    }
}

// FUNCTION: SPEL 0x00488d00
void GetTextureColorKey(DDCOLORKEY* key)
{
    key->dwColorSpaceLowValue = key->dwColorSpaceHighValue = ConvertColor(g_textureColorKey, 8);
}

// TEMPLATE: SPEL 0x00488d20
// T_ARRAY<Texture>::Allocate

// TEMPLATE: SPEL 0x00488e80
// T_ARRAY<Texture>::GetData
