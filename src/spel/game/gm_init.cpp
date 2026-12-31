// Setting up the race. Original file: RED\Game\prog\gm_init.cpp. The names are ours, except
// set_game_render_states and set_game_display, which are in messages.
#include <iostream>

// GLOBAL: SPEL 0x0054b90d
// _Ios_init

// GLOBAL: SPEL 0x0054b90c
// _Wios_init

#include <string.h>
#include <windows.h>

#include "../dxdraw/inifile.h"
#include "../dxdraw/initlib.h"
#include "../engine/d3dev.h"
#include "../engine/ifc_main.h"
#include "anm_type.h"
#include "gm_body.h"
#include "gm_clock.h"
#include "gm_config.h"
#include "settings.h"
#include "triggers.h"

// It belongs to anm_type.cpp. The build links the files by name, and there it would come right
// behind the globals of ai_wmap.cpp, where the program has those of car_cops.cpp: the loops over
// g_wayRecords compare with the address behind that array.
// GLOBAL: SPEL 0x00563538
AnimTypes g_animTypes;

const int BLEND_COUNT = 13;

// Its size is 34 bytes, so it is packed.
#pragma pack(push, 1)
struct Blend
{
    unsigned int m_flag;
    char m_name[30];
};
#pragma pack(pop)

// FUNCTION: SPEL 0x00437ac0
void LogBlends()
{
    Blend blends[BLEND_COUNT] = {
        {D3DPBLENDCAPS_BOTHINVSRCALPHA, "BOTHINVSRCALPHA"},
        {D3DPBLENDCAPS_BOTHSRCALPHA, "BOTHSRCALPHA"},
        {D3DPBLENDCAPS_DESTALPHA, "DESTALPHA"},
        {D3DPBLENDCAPS_DESTCOLOR, "DESTCOLOR"},
        {D3DPBLENDCAPS_INVDESTALPHA, "INVDESTALPHA"},
        {D3DPBLENDCAPS_INVDESTCOLOR, "INVDESTCOLOR"},
        {D3DPBLENDCAPS_INVSRCALPHA, "INVSRCALPHA"},
        {D3DPBLENDCAPS_INVSRCCOLOR, "INVSRCCOLOR"},
        {D3DPBLENDCAPS_ONE, "ONE"},
        {D3DPBLENDCAPS_SRCALPHA, "SRCALPHA"},
        {D3DPBLENDCAPS_SRCALPHASAT, "SRCALPHASAT"},
        {D3DPBLENDCAPS_SRCCOLOR, "SRCCOLOR"},
        {D3DPBLENDCAPS_ZERO, "ZERO"},
    };

    if (GetDebug())
    {
        for (int i = 0; i < BLEND_COUNT; i++)
        {
            if (blends[i].m_flag & g_sourceBlends)
                Log("%s source blend mode supported.\n", blends[i].m_name);
            else
                Log("%s source blend mode not supported.\n", blends[i].m_name);
            if (blends[i].m_flag & g_destinationBlends)
                Log("%s destination blend mode supported.\n", blends[i].m_name);
            else
                Log("%s destination blend mode not supported.\n", blends[i].m_name);
        }
    }
}

// FUNCTION: SPEL 0x00437f20
int FindBlends()
{
    if (!g_unk0x0054cbc2)
        return 0;

    Log("Checking alpha blending capabalities...\n");
    D3DDEVICEDESC hardware;
    D3DDEVICEDESC emulation;
    memset(&hardware, 0, sizeof(hardware));
    hardware.dwSize = sizeof(hardware);
    memset(&emulation, 0, sizeof(emulation));
    emulation.dwSize = sizeof(emulation);
    if (GetDevice()->GetCaps(&hardware, &emulation))
    {
        Log("Can't get alpha caps: alpha blending disabled.\n");
        return 0;
    }
    if (!hardware.dpcTriCaps.dwSrcBlendCaps && !hardware.dpcTriCaps.dwDestBlendCaps)
    {
        Log("No source or destination alpha blending supported.\n");
        return 0;
    }
    g_sourceBlends = hardware.dpcTriCaps.dwSrcBlendCaps;
    g_destinationBlends = hardware.dpcTriCaps.dwDestBlendCaps;
    Log("Alpha blending supported.\n");
    return 1;
}

// FUNCTION: SPEL 0x00437ff0
void CheckAlphaBlending()
{
    if (g_unk0x0054cbc2 && FindBlends())
        LogBlends();
    else
        g_alphaBlending = 0;
}

// FUNCTION: SPEL 0x00438140
void set_game_render_states()
{
    Log("set_game_render_states\n");
    if (g_unk0x0054cbc2)
        g_d3dDevice.SetTextureBlend(D3DTBLEND_MODULATE);
    else
        g_d3dDevice.SetTextureBlend(D3DTBLEND_COPY);

    set_ini_filename(g_configFiles.Find("Game Settings")->c_str());
    if (read_ini_value_setting("OPTIONS", "FILTER") == 2)
    {
        if (g_unk0x0054cbc2)
            g_d3dDevice.SetTextureFilter(2);
    }
    else
    {
        g_d3dDevice.SetTextureFilter(0);
    }
    if (g_unk0x0054cbc2)
        g_d3dDevice.SetShadeMode(D3DSHADE_GOURAUD);
}

// FUNCTION: SPEL 0x00438330
void set_game_display()
{
    switch (GetResolution())
    {
    case 0:
        g_resolution = 0;
        g_unk0x0054cbc2 = 0;
        g_isPaletteMode = 1;
        break;
    case 1:
        g_resolution = 1;
        g_unk0x0054cbc2 = 0;
        g_isPaletteMode = 1;
        break;
    case 2:
    case 3:
        g_resolution = 1;
        g_unk0x0054cbc2 = 1;
        g_isPaletteMode = 0;
        break;
    case 4:
        g_resolution = 2;
        g_unk0x0054cbc2 = 1;
        g_isPaletteMode = 0;
        break;
    case 7:
        g_resolution = 3;
        g_unk0x0054cbc2 = 1;
        g_isPaletteMode = 0;
        break;
    case 8:
        g_resolution = 4;
        g_unk0x0054cbc2 = 1;
        g_isPaletteMode = 0;
        break;
    case 9:
        g_resolution = 5;
        g_unk0x0054cbc2 = 1;
        g_isPaletteMode = 0;
        break;
    case 5:
    case 6:
        g_resolution = 0;
        g_unk0x0054cbc2 = 1;
        g_isPaletteMode = 0;
        break;
    default:
        FatalError("(set_game_display) %s(%d) : Invalid resolution GAME supports only 320x200 OR 640x480",
                   "D:\\Work\\RED\\Game\\prog\\gm_init.cpp", 462);
    }
    SetRoadUnk0x9a(g_unk0x0054cbc2);
}

// How long a distance may take at a speed, in milliseconds. Easier races give more time.
// FUNCTION: SPEL 0x004384d0
int GetTimeForDistance(float speed, int distance)
{
    int length = distance * 10.0f;
    if (!g_unk0x0054cbc6)
        return (int)(length / (speed * 0.4f)) * 1000;
    return (int)(length / (speed * 0.65f)) * 1000;
}

// FUNCTION: SPEL 0x00438530
void InitTimers()
{
    CreateTimer(0, g_stages[g_stage].m_timer * 1000, 0);

    set_ini_filename(g_configFiles.Find("Game Settings")->c_str());
    g_checkpointSpeed = read_ini_value_setting("PLAYER", "checkpoint_speed");
    if (g_checkpointSpeed <= 0)
        g_checkpointSpeed = 50;
    g_timeLeft = read_ini_value_setting("PLAYER", "checkpoint_value") * g_checkpointSpeed;
    if (g_timeLeft <= 0)
        g_timeLeft = 5000;
    CreateTimer(11, g_timeLeft, 1);
}

// FUNCTION: SPEL 0x00438650
void InitColorKey()
{
    DDCOLORKEY key;
    key.dwColorSpaceLowValue = 0;
    key.dwColorSpaceHighValue = 0;
    int error = g_bufferScreen->SetColorKey(DDCKEY_SRCBLT, &key);
    if (error)
        FatalError("Error setting color key %s!", GetDirectDrawError(error));
}

// FUNCTION: SPEL 0x004386a0
void ResetLap()
{
    g_lap = 0;
}
