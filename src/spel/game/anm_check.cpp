// Checks before a race that the files of the animations are there. Original file:
// RED\Game\prog\anm_check.cpp. The functions before 0x0044f7e0 and after 0x0044fa00 lie beside it, so
// for these the file is likely. The names are ours.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include <io.h>
#include <stdio.h>
#include <string.h>

#include "../dxdraw/inifile.h"
#include "../dxdraw/initlib.h"
#include "gm_config.h"
#include "list.h"
#include "settings.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\anm_check.cpp"

int FileExists(const char* name); // 0x004937e0
bool DoesFileExist(const char* name);

// Collects the files that are missing.
class AnimationCheck
{
public:
    AnimationCheck();
    ~AnimationCheck();

    void AddTexture(const char* name, const char* config);
    void AddMesh(const char* name, const char* config);
    void SetTextureExtension(char* name);
    void CheckAnimations(const char* config, const char* description);
    void CheckObjects(); // 0x0044fa00
    void CheckLeague();
    void CheckGeneral();
    void CheckAll();
    void Report(); // 0x0044fdd0: stops the game with a list of the missing files

private:
    List<std::string> m_textures;
    List<std::string> m_meshes;
    List<std::string> m_textureConfigs; // where the names are
    List<std::string> m_meshConfigs;
    List<std::string> m_unk0x40;
};

// FUNCTION: SPEL 0x0044f150
AnimationCheck::AnimationCheck()
{
}

// FUNCTION: SPEL 0x0044f250
AnimationCheck::~AnimationCheck()
{
}

// FUNCTION: SPEL 0x0044f3f0
void AnimationCheck::AddTexture(const char* name, const char* config)
{
    for (int i = 0; i < m_textures.GetCount(); i++)
    {
        if (!strcmpi(m_textures.Get(i).c_str(), name))
            return;
    }
    m_textureConfigs.AddFirst(config);
    m_textures.AddFirst(name);
}

// FUNCTION: SPEL 0x0044f590
void AnimationCheck::AddMesh(const char* name, const char* config)
{
    for (int i = 0; i < m_meshes.GetCount(); i++)
    {
        if (!strcmpi(m_meshes.Get(i).c_str(), name))
            return;
    }
    m_meshConfigs.AddFirst(config);
    m_meshes.AddFirst(name);
}

// Gives a file name the extension of the texture files. A stub, which the comparison of CheckAnimations needs.
// STUB: SPEL 0x0044f740
void AnimationCheck::SetTextureExtension(char* name)
{
}

// FUNCTION: SPEL 0x0044f7e0
void AnimationCheck::CheckAnimations(const char* config, const char* description)
{
    char number[8];
    char key[8];
    char animation[64];
    char texture[64];
    char mesh[64];
    char line[128];
    g_configFiles.Register(config, description);
    set_ini_filename(g_configFiles.Find(description)->c_str());
    int count = read_ini_value_setting("CONFIG", "COUNT");
    for (int i = 0; i < count; i++)
    {
        sprintf(number, "%d", i);
        read_ini_string_setting("CONFIG", number, animation, 63);
        if (strlen(animation) == 0)
            FatalError("%s (%d) Couldn't find animation name for animation %d in INI %s!", SOURCE, 211, i, config);
        int frameCount = read_ini_value_setting(animation, "COUNT");
        for (int frame = 0; frame < frameCount; frame++)
        {
            sprintf(key, "%d", frame);
            read_ini_string_setting(animation, key, line, 127);
            if (strlen(line) == 0)
                FatalError("%s (%d) Couldn't find frame %d for animation %s in INI %s!", SOURCE, 226, frame, animation,
                           config);
            if (get_ini_arguments_online(line, 0) != 2)
                FatalError("%s (%d) Illegal number of arguments!\nFile:%s, animation:%s, frame:%d", SOURCE, 236, config,
                           animation, frame);
            get_ini_argument_string(0, mesh, 64);
            get_ini_argument_string(1, texture, 64);
            if (!DoesFileExist(mesh))
                AddMesh(mesh, config);
            SetTextureExtension(texture);
            if (!DoesFileExist(texture))
                AddTexture(texture, config);
        }
    }
}

// FUNCTION: SPEL 0x0044fce0
void AnimationCheck::CheckLeague()
{
    char key[16];
    char config[64];
    set_ini_filename(g_configFiles.Find("System Settings")->c_str());
    sprintf(key, "LEAGUE%d", g_league);
    read_ini_string_setting("3D Anims", key, config, 63);
    CheckAnimations(config, "League Animations");
}

// FUNCTION: SPEL 0x0044fd50
void AnimationCheck::CheckGeneral()
{
    char config[64];
    set_ini_filename(g_configFiles.Find("System Settings")->c_str());
    read_ini_string_setting("3D Anims", "general", config, 63);
    CheckAnimations(config, "General Animations");
}

// FUNCTION: SPEL 0x0044fdb0
void AnimationCheck::CheckAll()
{
    CheckObjects();
    CheckLeague();
    CheckGeneral();
}

// FUNCTION: SPEL 0x00450110
void CheckAnimationFiles()
{
    AnimationCheck check;
    check.CheckAll();
    check.Report();
}

// Looks in the archives too.
// FUNCTION: SPEL 0x00450170
bool DoesFileExist(const char* name)
{
    if (FileExists(name))
        return true;
    if (_access(name, 0) == -1)
        return false;
    return true;
}

// The functions of the list. console.cpp has its tables.
// TEMPLATE: SPEL 0x004501a0
// ??1?$List@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@@QAE@XZ

// TEMPLATE: SPEL 0x00450200
// ?erase@?$list@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@QAE?AViterator@12@V312@0@Z

// TEMPLATE: SPEL 0x00450290
// ?erase@?$list@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: SPEL 0x00450300
// ?Clear@?$List@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@@UAEXXZ

// TEMPLATE: SPEL 0x004503a0
// ?_Refcnt@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AAEAAEPBD@Z

// TEMPLATE: SPEL 0x004503b0
// ?deallocate@?$allocator@D@std@@QAEXPAXI@Z

// TEMPLATE: SPEL 0x004503c0
// ?insert@?$list@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@QAE?AViterator@12@V312@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@2@@Z
