// The textures. Defined in text.cpp; the names are ours.
#ifndef TEXTURE_H
#define TEXTURE_H

#include "../t_array.h"
#include "str.h"
#include "vector.h" // before d3d.h, for the operators

#include <d3d.h>

// Where the pictures of the textures come from.
enum TextureSource
{
    TEXTURE_SOURCE_PCX,
    TEXTURE_SOURCE_TGA
};

class Texture
{
public:
    Texture();                                     // 0x00487ea0
    ~Texture();                                    // 0x00487ed0
    int Load(const char* name, int capabilities);  // 0x00488060
    int AddTo(const char* name, int capabilities); // 0x00488490
    void Release();                                // 0x00488950

    D3DTEXTUREHANDLE m_handle;
    IDirectDrawSurface* m_memorySurface;
    IDirectDrawSurface* m_deviceSurface;
    IDirect3DTexture2* m_memoryTexture;
    IDirect3DTexture2* m_deviceTexture;
    String m_name;
    int m_width;
    int m_height;
    int m_capabilities;
    int m_isLoaded;

    // The part of the picture that is used, from 0 to 1.
    float m_left;
    float m_top;
    float m_right;
    float m_bottom;
    int m_isInMainTexture;
};

extern T_ARRAY<Texture> g_textures; // 0x0058aec8

// The size of one picture in the texture that holds the small ones.
extern float g_mainTexturePartWidth;  // 0x0058af18
extern float g_mainTexturePartHeight; // 0x0058af1c

void InitTextures(int count);            // 0x00487400
int RestoreTextures();                   // 0x00487440
int LoadTexture(const char* name);       // 0x00487680
int LoadMemoryTexture(const char* name); // 0x00487a30
int AddToMainTexture(const char* name);  // 0x00487d40
void ReloadTexture(int texture);         // 0x004889b0

#endif
