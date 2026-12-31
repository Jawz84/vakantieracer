// Loads the 3D animations that a race needs. Original file: RED\Game\prog\anm_main.cpp. The first two
// functions lie between anm_check.cpp and it, so for these the file is a guess. The names are ours.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include <string.h>
#include <windows.h>

#include "../dxdraw/inifile.h"
#include "../dxdraw/initlib.h"
#include "../engine/animsys.h"
#include "gm_config.h"
#include "settings.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\anm_main.cpp"

// FUNCTION: SPEL 0x004505d0
void InitAnimations()
{
    g_animSystem.Init(300, 100, 300, 300);
}

// FUNCTION: SPEL 0x004505f0
void ExitAnimations()
{
    g_animSystem.Exit();
}

// Loads the animations of a file, which has a section for each with an object and a texture per frame.
// FUNCTION: SPEL 0x00450600
void LoadAnimationFile(const char* description)
{
    char number[64];
    char animation[64];
    char line[64];
    char object[64];
    char texture[64];
    int anim;
    set_ini_filename(g_configFiles.Find(description)->c_str());
    int count = read_ini_value_setting("CONFIG", "COUNT");
    for (int i = 0; i < count; i++)
    {
        wsprintf(number, "%d", i);
        read_ini_string_setting("CONFIG", number, animation, 64);
        if (strlen(animation) == 0)
            FatalError("%s (%d) Couldn't find animation name for animation %d in INI %s!", SOURCE, 109, i,
                       g_configFiles.Find(description)->c_str());
        int frameCount = read_ini_value_setting(animation, "COUNT");
        if (frameCount)
            anim = g_animSystem.AddAnim(animation, frameCount);
        for (int frame = 0; frame < frameCount; frame++)
        {
            wsprintf(number, "%d", frame);
            read_ini_string_setting(animation, number, line, 64);
            if (strlen(line) == 0)
                FatalError("%s (%d) Couldn't find frame %d for animation %s in INI %s!", SOURCE, 127, frame, animation,
                           g_configFiles.Find(description)->c_str());
            if (get_ini_arguments_online(line, 0) != 2)
                FatalError("%s (%d) Illegal number of arguments!\nFile:%s, animation:%s, frame:%d", SOURCE, 135,
                           g_configFiles.Find(description)->c_str(), animation, frame);
            get_ini_argument_string(0, object, 64);
            get_ini_argument_string(1, texture, 64);
            Log("File:%s, Animation:%s, Adding frame %d with object %s, texture:%s\n",
                g_configFiles.Find(description)->c_str(), animation, frame, object, texture);
            g_animSystem.AddFrame(anim, object, texture);
        }
    }
}

// key is where System Settings has the name of the file.
// FUNCTION: SPEL 0x00450860
void LoadAnimationKey(const char* key, const char* description)
{
    char file[64];
    set_ini_filename(g_configFiles.Find("System Settings")->c_str());
    read_ini_string_setting("3D Anims", key, file, 63);
    if (strlen(file) == 0)
        FatalError("%s (%d) Couldn't find filename for 3D-animations!\nSearching key:%s", SOURCE, 174, key);
    g_configFiles.Register(file, description);
    LoadAnimationFile(description);
}

// FUNCTION: SPEL 0x004508f0
void LoadAnimations()
{
    char key[64];
    LoadAnimationKey("general", "General Animations");
    wsprintf(key, "%d", g_stage);
    LoadAnimationKey(key, "Etappe Animations");
    wsprintf(key, "League%d", g_league);
    LoadAnimationKey(key, "League Animations");
}
