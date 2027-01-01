// The mesh and the texture of each object. Original file: RED\Engine\prog\obj_mstx.cpp. The names are ours,
// except those in the messages. An "anim" in there is an object of the .ini file of a stage: a name with a
// mesh and a texture.
#include "obj_mstx.h"

#include <stdio.h>
#include <string.h>

#include <string> // the original has its start-up function here (0x00480b80)

#include "../dxdraw/inifile.h"
#include "../dxdraw/initlib.h"
#include "mesh.h"
#include "texture.h"

#define SOURCE "D:\\Work\\RED\\Engine\\prog\\obj_mstx.cpp"

const int ANIM_COUNT = 1000;
const int NAME_SIZE = 128;

struct Anim
{
    Anim();
    ~Anim() {}

    char m_name[NAME_SIZE];
    int m_mesh; // -1 when the place is free
    int m_texture;
};

// GLOBAL: SPEL 0x00569808
Anim g_anims[ANIM_COUNT];

// It clears a quarter of the name only, also in the original.
// FUNCTION: SPEL 0x004803a0
Anim::Anim()
{
    memset(m_name, 0, NAME_SIZE / 4);
    m_mesh = -1;
    m_texture = -1;
}

// It does not compare the last four letters, the extension. Two of the logs get the whole String instead of its
// text, also in the original. The text comes first in there, so they still print it.
// FUNCTION: SPEL 0x004803d0
int FindTexture(const char* name)
{
    int isFound = 0;
    int length = strlen(name) - 4;
    Log("Zoeken naar: %s\n", name);
    int i = 0;
    while (i < g_textures.m_count && !isFound)
    {
        if (g_textures.IsUsed(i))
        {
            Log("Compare %s with", name);
            Log(" %s\n", g_textures[i].m_name);
            if (_strnicmp(name, g_textures[i].m_name.GetText(), length) == 0)
            {
                isFound = 1;
                Log("Found %s\n", g_textures[i].m_name);
            }
        }
        if (!isFound)
            i++;
    }
    if (!isFound)
    {
        Log("Need to create new texture %s\n", name);
        return -1;
    }
    return i;
}

inline int LoadTextureOnceInline(const char* name, int hasOwnTexture, int isOnDevice)
{
    int texture = FindTexture(name);
    if (texture == -1)
    {
        if (hasOwnTexture)
        {
            if (isOnDevice)
                return LoadTexture(name);
            return LoadMemoryTexture(name);
        }
        return AddToMainTexture(name);
    }
    return texture;
}

// FUNCTION: SPEL 0x00480540
int LoadTextureOnce(const char* name, int hasOwnTexture, int isOnDevice)
{
    return LoadTextureOnceInline(name, hasOwnTexture, isOnDevice);
}

// Where the name of the file starts in a path.
inline int FindFileName(const char* path)
{
    int i;
    for (i = strlen(path); i >= 0; i--)
        if (path[i] == '\\')
            break;
    if (i < 0)
        i = 0;
    else
        i++;
    return i;
}

// Looks a name up in the .ini file, for the files of its mesh and its texture. The names of the files are left
// as they were when it is not in there.
// FUNCTION: SPEL 0x00480590
int ReadAnim(const char* name, const char* path, char* mesh, char* texture)
{
    int i = 0;
    set_ini_filename(path);
    int count = read_ini_value_setting("objects", "count");
    Log("Anim to find: %s\n", name);
    // With the test in the while itself the compiler makes other code.
    while (1)
    {
        if (i >= count)
            break;
        char key[8];
        char line[256];
        char text[NAME_SIZE];
        sprintf(key, "%d", i);
        read_ini_string_setting("objects", key, line, 256);
        if (get_ini_arguments_online(line, ",") < 6)
            FatalError("(%s):%d. Illegal entry in %s:%d file", SOURCE, 309, path, i);
        get_ini_argument_string(4, text, NAME_SIZE);
        if (text[0] == ' ')
            memcpy(text, text + 1, NAME_SIZE - 1);
        Log("Name: %s\n", text);
        if (_strcmpi(text, name) == 0)
        {
            get_ini_argument_string(0, text, NAME_SIZE);
            int start = FindFileName(text);
            memset(mesh, 0, NAME_SIZE);
            strcpy(mesh, text + start);
            Log("Found mesh: %s", mesh);
            get_ini_argument_string(1, text, NAME_SIZE);
            start = FindFileName(text);
            memset(texture, 0, NAME_SIZE);
            strcpy(texture, text + start);
            Log("Found texture: %s\n", texture);
        }
        i++;
    }
    return 1;
}

inline int FindMesh(const char* name)
{
    int isFound = 0;
    int i = 0;
    while (i < g_meshArray.m_count && !isFound)
    {
        if (g_meshArray.IsUsed(i) == 1 && _strcmpi(name, g_meshes[i].m_name.GetText()) == 0)
            isFound = 1;
        else
            i++;
    }
    if (!isFound)
        return -1;
    return i;
}

inline int LoadMeshOnce(const char* name)
{
    int mesh = FindMesh(name);
    if (mesh == -1)
        return LoadMesh(MESH_LVERTEX, name);
    return mesh;
}

inline int FindFreeAnim()
{
    for (int i = 0; i < ANIM_COUNT; i++)
        if (g_anims[i].m_mesh < 0)
            break;
    return i;
}

// It changes the extension of the path that it gets to INI, also for the caller. Only the end address of the loop
// in FindFreeAnim does not compare: that lies in g_railArray, because rd_plane.cpp and rd_rail.cpp are linked after
// this file in the original.
// FUNCTION: SPEL 0x004807c0
int CreateAnim(const char* name, char* path, int hasOwnTexture, int isOnDevice)
{
    Log("(%s)%d\n", SOURCE, 379);
    int anim = FindFreeAnim();
    Log("(%s)%d\n", SOURCE, 389);
    if (anim == ANIM_COUNT)
        return -1;
    Log("(%s)%d\n", SOURCE, 398);
    char mesh[NAME_SIZE];
    char texture[NAME_SIZE];
    memset(&path[strlen(path) - 3], 0, 3);
    strcat(path, "INI");
    Log("(%s)%d\n", SOURCE, 406);
    memset(mesh, 0, NAME_SIZE);
    memset(texture, 0, NAME_SIZE);
    ReadAnim(name, path, mesh, texture);
    Log("(%s)%d\n", SOURCE, 413);
    g_anims[anim].m_mesh = LoadMeshOnce(mesh);
    Log("(%s)%d\n", SOURCE, 418);
    g_anims[anim].m_texture = LoadTextureOnceInline(texture, hasOwnTexture, isOnDevice);
    Log("(%s)%d\n", SOURCE, 423);
    strcpy(g_anims[anim].m_name, name);
    Log("Created ANIM %s with index %d: Mesh:%d Texture:%d\n", name, anim, g_anims[anim].m_mesh,
        g_anims[anim].m_texture);
    return anim;
}

inline int FindAnim(const char* name)
{
    for (int i = 0; i < ANIM_COUNT; i++)
        if (g_anims[i].m_mesh >= 0 && _strcmpi(name, g_anims[i].m_name) == 0)
            return i;
    return -1;
}

// FUNCTION: SPEL 0x00480ab0
int GetAnim(const char* name, char* path, int* mesh, int* texture, int hasOwnTexture, int isOnDevice)
{
    int anim = FindAnim(name);
    if (anim == -1)
    {
        anim = CreateAnim(name, path, hasOwnTexture, isOnDevice);
        if (anim != -1)
        {
            *mesh = g_anims[anim].m_mesh;
            *texture = g_anims[anim].m_texture;
            return 1;
        }
        FatalError("Error during object loading. (%s):%d", SOURCE, 483);
        return 1;
    }
    *mesh = g_anims[anim].m_mesh;
    *texture = g_anims[anim].m_texture;
    return 1;
}

// SYNTHETIC: SPEL 0x00480b80
// $CRT_CPP_Initializer
