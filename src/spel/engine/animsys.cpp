// The objects that the program loaded, with their names. Original file: C:\libraries\dx3d\Animsys.cpp. The
// functions before 0x00484080 lie between Object3d.cpp and it, and SetUseMainTexture between it and Math3d.cpp;
// that they belong here is a guess. The names are ours, except T_ARRAY.
#define ARRAY_CHECKS

#include "animsys.h"

#include <stdlib.h>
#include <string.h>

#include "../dxdraw/initlib.h"
#include "mesh.h"
#include "mesh_list.h"
#include "texture.h"

#define SOURCE "C:\\libraries\\dx3d\\Animsys.cpp"

// GLOBAL: SPEL 0x00563448
AnimSystem g_animSystem;

// FUNCTION: SPEL 0x004838b0
AnimSystem::AnimSystem()
    : m_meshes("Meshlist", "meshes_t"), m_textures("Texturelist", "textures_t"), m_names("Animnamelist", "anim_name_t")
{
    m_isInitialized = 0;
    m_useMainTexture = 0;
}

// FUNCTION: SPEL 0x00483ad0
AnimSystem::~AnimSystem()
{
    if (m_isInitialized == 1)
        Exit();
}

// FUNCTION: SPEL 0x00483c30
void AnimSystem::Exit()
{
    Log("Exit animsys\n");
    if (m_isInitialized)
    {
        FreeAnims();
        m_meshes.Delete();
        m_textures.Delete();
        m_names.Delete();
    }
    m_isInitialized = 0;
}

// FUNCTION: SPEL 0x00483d70
void AnimSystem::Init(int meshCount, int textureCount, int frameCount, int animCount)
{
    Log("init animsys: meshes %d, textures %d, frames %d, anims %d\n", meshCount, textureCount, frameCount, animCount);
    m_meshes.Allocate(meshCount);
    m_textures.Allocate(textureCount);
    g_meshItemArray.Allocate(frameCount);
    g_meshListArray.Allocate(animCount);
    m_names.Allocate(animCount);
    m_frameCount = frameCount;
    m_animCount = animCount;
    m_textureCount = textureCount;
    m_meshCount = meshCount;
    m_isInitialized = 1;
}

// FUNCTION: SPEL 0x00484080
int AnimSystem::AddAnim(const char* name, int frameCount)
{
    Log("adding anim: %s, frames %d\n", name, frameCount);
    CheckInitialized();
    int anim = g_meshListArray.New();
    Log("  - anim index %d\n", anim);
    g_meshListArray[anim].m_count = frameCount;
    Log("  - allocate memory for frame indices\n");
    if (!(g_meshListArray[anim].m_items = (int*)malloc(frameCount * sizeof(int))))
        FatalError("%s[%d] not enough memory to allocated frame index table (anim %d)\n", SOURCE, 124, anim);
    g_meshListArray[anim].m_isFilled = 0;
    for (int i = 0; i < frameCount; i++)
        g_meshListArray[anim].m_items[i] = -1;
    Log("  - add name to list\n");
    int place = m_names.New();
    if (strlen(name) < sizeof(AnimName))
        strcpy(m_names[place].m_text, name);
    else
        FatalError("%s[%d] anim name is to long max [%d]\n", SOURCE, 146, sizeof(AnimName));
    return anim;
}

// FUNCTION: SPEL 0x00484470
int AnimSystem::AddFrame(int anim, char* meshName, char* textureName)
{
    Log("adding frame: anim %d, mesh %s, texture %s\n", anim, meshName, textureName);
    CheckInitialized();
    int mesh = GetMeshIndex(meshName);
    int texture = GetTextureIndex(textureName);
    int frame = g_meshItemArray.New();
    Log("  - framelist: frame %d\n", frame);
    g_meshItemArray[frame].m_mesh = m_meshes[mesh].m_index;
    g_meshItemArray[frame].m_texture = m_textures[texture].m_index;
    g_meshItemArray[frame].m_loadedMesh = mesh;
    g_meshItemArray[frame].m_loadedTexture = texture;
    Log("  - framelist: mesh       %d\n", g_meshItemArray[frame].m_mesh);
    Log("  - framelist: texture    %d\n", g_meshItemArray[frame].m_texture);
    Log("  - framelist: ld_mesh    %d\n", g_meshItemArray[frame].m_loadedMesh);
    Log("  - framelist: ld_texture %d\n", g_meshItemArray[frame].m_loadedTexture);
    int index = GetFreeFrame(anim);
    Log("  - indexlist: index %d\n", index);
    g_meshListArray[anim].m_items[index] = frame;
    g_meshListArray[anim].m_isFilled = 1;
    return frame;
}

// FUNCTION: SPEL 0x00484870
int AnimSystem::FindTexture(const char* name)
{
    for (int i = 0; i < m_textureCount; i++)
        if (m_textures.IsUsed(i) && _strcmpi(name, m_textures[i].m_name) == 0)
            return m_textures[i].m_index;
    FatalError("find_texture_index : texture <%s> not found.\n", name);
    return 0;
}

// FUNCTION: SPEL 0x00484a10
int AnimSystem::Find(const char* name)
{
    for (int i = 0; i < m_animCount; i++)
        if (m_names.IsUsed(i) && _strcmpi(name, m_names[i].m_text) == 0)
            return i;
    FatalError("find_anim_name_index : anim <%s> not found.\n", name);
    return 0;
}

// FUNCTION: SPEL 0x00484b50
bool AnimSystem::IsLoaded(const char* name)
{
    for (int i = 0; i < m_animCount; i++)
        if (m_names.IsUsed(i) && _strcmpi(name, m_names[i].m_text) == 0)
            return true;
    return false;
}

// FUNCTION: SPEL 0x00484c80
void AnimSystem::FreeAnims()
{
    Log("%s[%d] : \n", SOURCE, 342);
    for (int i = 0; i < m_animCount; i++)
    {
        Log("%s[%d] : \n", SOURCE, 347);
        if (g_meshListArray.IsUsed(i))
        {
            Log("%s[%d] : \n", SOURCE, 350);
            free(g_meshListArray[i].m_items);
        }
    }
    Log("%s[%d] : \n", SOURCE, 354);
}

// The mesh of a file, that is loaded when it is not there yet. The number of meshes is in index first.
// FUNCTION: SPEL 0x00484de0
int AnimSystem::GetMeshIndex(char* name)
{
    Log(" get mesh index: %s\n", name);
    int i;
    int index = m_meshes.m_count;
    for (i = 0; i < index; i++)
    {
        if (m_meshes.IsUsed(i) && _strcmpi(name, m_meshes[i].m_name) == 0)
        {
            Log("  - already used: index %d\n", i);
            m_meshes[i].m_useCount++;
            return i;
        }
    }
    index = m_meshes.New();
    Log("  - not yet used: adding to list %d\n", index);
    strcpy(m_meshes[index].m_name, _strupr(name));
    m_meshes[index].m_index = LoadMesh(MESH_LVERTEX, name);
    m_meshes[index].m_useCount = 1;
    return index;
}

// The same for a texture.
// FUNCTION: SPEL 0x004851a0
int AnimSystem::GetTextureIndex(char* name)
{
    Log(" get texture index: %s\n", name);
    int i;
    int index = m_textures.m_count;
    for (i = 0; i < index; i++)
    {
        if (m_textures.IsUsed(i) && _strcmpi(name, m_textures[i].m_name) == 0)
        {
            Log("  - already used: index %d\n", i);
            m_textures[i].m_useCount++;
            return i;
        }
    }
    index = m_textures.New();
    Log("  - not yet used: adding to list %d\n", index);
    strcpy(m_textures[index].m_name, _strupr(name));
    if (m_useMainTexture)
        m_textures[index].m_index = AddToMainTexture(name);
    else
        m_textures[index].m_index = LoadTexture(name);
    m_textures[index].m_useCount = 1;
    return index;
}

// The first place in the list of an anim that has no frame yet.
// FUNCTION: SPEL 0x004855c0
int AnimSystem::GetFreeFrame(int anim)
{
    for (int i = 0; i < g_meshListArray[anim].m_count; i++)
        if (g_meshListArray[anim].m_items[i] == -1)
            return i;
    FatalError("(%s[%d]) no free index in index frame list for anim [%d] max frames (%d)\n", SOURCE, 484, anim,
               i - 1);
    return -1;
}

// FUNCTION: SPEL 0x00485730
void AnimSystem::CheckInitialized()
{
    if (!m_isInitialized)
        FatalError("Animsystem not initialised (%s[%d])\n", SOURCE, 495);
}

// FUNCTION: SPEL 0x00485750
void AnimSystem::SetUseMainTexture(int useMainTexture)
{
    m_useMainTexture = useMainTexture;
}

// TEMPLATE: SPEL 0x00485760
// T_ARRAY<MeshItem>::operator[]

// TEMPLATE: SPEL 0x004857f0
// T_ARRAY<MeshList>::operator[]

// TEMPLATE: SPEL 0x00485880
// T_ARRAY<int>::Delete

// TEMPLATE: SPEL 0x004858e0
// T_ARRAY<LoadedFile>::operator[]

// TEMPLATE: SPEL 0x00485980
// T_ARRAY<AnimName>::Allocate

// TEMPLATE: SPEL 0x00485a60
// T_ARRAY<AnimName>::New

// TEMPLATE: SPEL 0x00485af0
// T_ARRAY<AnimName>::operator[]
