// The objects that the program loaded, with their names. Defined in Animsys.cpp; the names are ours. The
// messages of the program call a list of meshes an anim, and a mesh with its texture a frame.
#ifndef ANIMSYS_H
#define ANIMSYS_H

#include "../t_array.h"

// Packed: the sizes of the items are odd.
#pragma pack(push, 1)
struct LoadedFile
{
    char m_name[13];
    int m_index; // of the mesh or the texture
    int m_useCount;
};

struct AnimName
{
    char m_text[25];
};
#pragma pack(pop)

class AnimSystem
{
public:
    AnimSystem();
    ~AnimSystem();
    void Exit();
    void Init(int meshCount, int textureCount, int frameCount, int animCount);
    int AddAnim(const char* name, int frameCount);
    int AddFrame(int anim, char* meshName, char* textureName);
    int FindTexture(const char* name);
    int Find(const char* name);
    bool IsLoaded(const char* name);
    void FreeAnims();
    int GetMeshIndex(char* name);
    int GetTextureIndex(char* name);
    int GetFreeFrame(int anim);
    void CheckInitialized();
    void SetUseMainTexture(int useMainTexture);

    int m_isInitialized;
    int m_animCount;
    int m_frameCount;
    int m_textureCount;
    int m_meshCount;
    int m_useMainTexture; // for the textures that are loaded from now on
    T_ARRAY<LoadedFile> m_meshes;
    T_ARRAY<LoadedFile> m_textures;
    T_ARRAY<AnimName> m_names;
};

extern AnimSystem g_animSystem; // 0x00563448

#endif
