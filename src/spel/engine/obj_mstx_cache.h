// The two textures that the others share. The messages of the program call it TXTCACHE, and the two parts
// pipelines. Defined in obj_mstx_cache.cpp; the other names are ours.
#ifndef OBJ_MSTX_CACHE_H
#define OBJ_MSTX_CACHE_H

const int PIPELINE_COUNT = 2;

// Packed: the size of a pipeline is odd.
#pragma pack(push, 1)
class TexturePipeline
{
public:
    TexturePipeline();
    ~TexturePipeline() {}
    bool Add(int texture);

    int m_texture; // the one that has the surface
    int m_current; // the one whose picture is on it
    bool m_isFilled;
};

class TextureCache
{
public:
    TextureCache();
    ~TextureCache();
    void Fill(int pipeline, int texture);
    bool Add(int pipeline, int texture);
    bool IsFilled(int pipeline);
    void Use(int texture);
    void Clear();

    TexturePipeline m_pipelines[PIPELINE_COUNT];
};
#pragma pack(pop)

extern TextureCache g_textureCache; // 0x0058ab48

#endif
