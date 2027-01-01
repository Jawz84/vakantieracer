// The two textures that the others share. The code lies between obj_mstx.cpp and rd_plane.cpp, and the program
// has no file name for it. That it is a file of its own is a guess. The names are ours, except those in the
// messages.
#include "obj_mstx_cache.h"

#include <string> // the original has its start-up function here (0x00480df0)

#include "../dxdraw/initlib.h"
#include "texture.h"

// GLOBAL: SPEL 0x0058ab48
TextureCache g_textureCache;

// FUNCTION: SPEL 0x00480bd0
TexturePipeline::TexturePipeline()
{
    m_texture = 0;
    m_current = 0;
    m_isFilled = false;
}

// Gives a texture the surface of the pipeline instead of one of its own.
// FUNCTION: SPEL 0x00480be0
bool TexturePipeline::Add(int texture)
{
    Log("TXTCACHE Adding texture %d\n", texture);
    if (!m_isFilled)
    {
        Log("Texture cache not yet filled while adding\n");
        return false;
    }
    int isSameSize = g_textures[texture].m_width == g_textures[m_texture].m_width &&
                     g_textures[texture].m_height == g_textures[m_texture].m_height;
    if (!isSameSize)
    {
        Log("Texture cache width (%d) not equal to texture width (%d)\n", g_textures[texture].m_width,
            g_textures[m_texture].m_width);
        return false;
    }
    g_textures[texture].m_deviceSurface = g_textures[m_texture].m_deviceSurface;
    g_textures[m_texture].m_deviceSurface->AddRef();
    g_textures[texture].m_deviceTexture = g_textures[m_texture].m_deviceTexture;
    g_textures[texture].m_deviceTexture->AddRef();
    g_textures[texture].m_handle = g_textures[m_texture].m_handle;
    return true;
}

// FUNCTION: SPEL 0x00480cb0
TextureCache::TextureCache()
{
}

// FUNCTION: SPEL 0x00480cd0
TextureCache::~TextureCache()
{
}

// The 4 marks a texture that shares its surface.
// FUNCTION: SPEL 0x00480ce0
void TextureCache::Fill(int pipeline, int texture)
{
    Log("TXTCACHE Filling pipeline %d\n", pipeline);
    TexturePipeline* p = &m_pipelines[pipeline];
    Log("TXTCACHE Filling with texture %d\n", texture);
    g_textures[texture].m_capabilities = 4;
    p->m_texture = texture;
    p->m_current = texture;
    p->m_isFilled = true;
}

// FUNCTION: SPEL 0x00480d30
bool TextureCache::Add(int pipeline, int texture)
{
    Log("TXTCACHE Adding to pipeline %d\n", pipeline);
    return m_pipelines[pipeline].Add(texture);
}

// FUNCTION: SPEL 0x00480d60
bool TextureCache::IsFilled(int pipeline)
{
    return m_pipelines[pipeline].m_isFilled;
}

// Puts the picture of a texture on the surface that it shares, unless it is there already.
// FUNCTION: SPEL 0x00480d70
void TextureCache::Use(int texture)
{
    for (int i = 0; i < PIPELINE_COUNT; i++)
    {
        if (g_textures[m_pipelines[i].m_texture].m_deviceSurface == g_textures[texture].m_deviceSurface &&
            g_textures[texture].m_capabilities == 4 && m_pipelines[i].m_current != texture)
        {
            ReloadTexture(texture);
            m_pipelines[i].m_current = texture;
        }
    }
}

// FUNCTION: SPEL 0x00480dd0
void TextureCache::Clear()
{
    for (int i = 0; i < PIPELINE_COUNT; i++)
        m_pipelines[i].m_current = -1;
}

// SYNTHETIC: SPEL 0x00480df0
// $CRT_CPP_Initializer
