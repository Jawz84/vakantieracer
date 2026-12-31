// The sounds of the race. Original file: C:\work\sound_lib\csndeng.cpp. The first function lies
// between cstlist.cpp and it, and those after 0x004729b0 between it and misc.cpp, so for these the
// file is a guess. The names of the functions are ours.
//
// The messages have the path and the line of the original source, so they are written out here.
#include "csndeng.h"

#include <string.h>

#include "../dxdraw/inifile.h"
#include "../dxdraw/initlib.h"
#include "../dxdraw/sound.h"

#define SOURCE "C:\\work\\sound_lib\\csndeng.cpp"

// GLOBAL: SPEL 0x00563a54
int g_soundEngineCount;

// In metres per second.
// GLOBAL: SPEL 0x004e0d98
const float CSndEngine::s_speedOfSound = 340.0f;

// GLOBAL: SPEL 0x004e0d9c
const float CSndEngine::s_version = 1.13f;

// SYNTHETIC: SPEL 0x00471f90
// $CRT_CPP_Initializer

// FUNCTION: SPEL 0x00471fc0
void CSndEngine::Dump()
{
    int i;
    Log("=================================\n");
    Log("=== Dump of object CSndEngine ===\n");
    Log("=================================\n");
    Log("Master volume: %d\n", m_masterVolume);
    Log("Listener position: %f, %f, %f\n", m_listener._41, m_listener._42, m_listener._43);
    Log("Listener velocity: %f, %f, %f\n", m_listenerVelocity.x, m_listenerVelocity.y, m_listenerVelocity.z);
    Log("Number of sample groups read: %d\n", m_groupCount);
    for (i = 0; i < m_groupCount; i++)
        Log("Group %d : %s\n", i, m_groups[i].c_str());
    Log("Number of sound types: %d\n", m_types.m_count);
    for (i = 0; i < m_types.m_count; i++)
    {
        m_types.Get(i).Dump();
        Log("======================Type:%2d======================\n", i);
    }
    Log("======================================================\n");
    Log("Number of sound sources: %d\n", m_sources.m_count);
    for (i = 0; i < m_sources.m_count; i++)
    {
        Log("======================Source:%2d======================\n", i);
        m_sources.Get(i)->Dump();
    }
}

// FUNCTION: SPEL 0x00472130
CSndEngine::CSndEngine()
{
    Check(g_soundEngineCount == 0, "%s (%d) Can't create multiple instances of sound engine object!", SOURCE, 88);
    m_listener(3, 0) = 0.0f;
    m_listener(3, 1) = 0.0f;
    m_listener(3, 2) = 0.0f;
    m_listenerVelocity = D3DVECTOR(0.0f, 0.0f, 0.0f);
    m_masterVolume = 100;
    m_groupCount = 0;
    g_soundEngineCount++;
}

// FUNCTION: SPEL 0x00472230
CSndEngine::~CSndEngine()
{
    Log("-===Exitting CSndEngine ===-\n");
    Exit();
    g_soundEngineCount--;
    Log("-===CSndEngine Exit done===-\n");
}

// FUNCTION: SPEL 0x004722d0
bool CSndEngine::Init(int maxSources, int maxTypes, int bufferCount, bool isOpen)
{
    Log("-===Initting CSndEngine version %.2f (%s)===-\n", s_version, "Sep  1 1999");
    Check(maxSources >= 0, "%s (%d) Trying to set an illegal number of sound sources: %d!\n", SOURCE, 151, maxSources);
    m_sources.Init(this, maxSources);
    m_types.Init(maxTypes);
    if (!isOpen && !OpenSound(bufferCount))
        return false;
    return true;
}

// FUNCTION: SPEL 0x00472350
void CSndEngine::Exit()
{
    m_sources.Exit();
    m_types.Exit();
    CloseSound();
}

// The bit of the group, or 0.
// FUNCTION: SPEL 0x00472370
int CSndEngine::GetGroup(const char* name)
{
    for (int i = 0; i < m_groupCount; i++)
        if (strcmp(name, m_groups[i].c_str()) == 0)
            return 1 << i;
    return 0;
}

// Gives the bits of the groups in a text such as "a|b". The only difference that the comparison shows is the
// call of strchr: that is at 0x004c9590, but data/spel.csv has the name at 0x004c9580.
// FUNCTION: SPEL 0x004723f0
int CSndEngine::ParseGroups(const char* text)
{
    char name[256];
    int groups = 0;
    const char* start = text;
    while (strlen(start) != 0)
    {
        const char* end = strchr(start, '|');
        if (!end)
            strcpy(name, start);
        else
        {
            strncpy(name, start, end - start);
            name[end - start] = 0;
        }

        int group = GetGroup(name);
        if (!group)
        {
            Dump();
            FatalError("%s (%d) Sample group %s not found while parsing sample groups.", SOURCE, 278, name);
        }
        groups |= group;

        if (!end)
            start = text + strlen(text);
        else if (strlen(end) <= 1)
            start = text + strlen(text);
        else
            start = end + 1;
    }
    return groups;
}

// FUNCTION: SPEL 0x00472510
void CSndEngine::ReadGroups()
{
    char key[12];
    char text[256];
    m_groupCount = 0;
    int count = read_ini_value_setting("SndGroups", "count");
    CheckRange(count, 0, 31, SOURCE, 330);
    for (int i = 0; i < count; i++)
    {
        wsprintf(key, "%d", i);
        read_ini_string_setting("SndGroups", key, text, 255);
        Check(strlen(text) != 0, "%s(%d) Can't find sound type %d", SOURCE, 339, i);
        m_groups[i] = text;
        m_groupCount++;
    }
}

// FUNCTION: SPEL 0x00472690
void CSndEngine::ReadTypes()
{
    CSndType type;
    char key[10];
    char text[256];
    int count = read_ini_value_setting("SndTypes", "count");
    for (int i = 0; i < count; i++)
    {
        wsprintf(key, "%d", i);
        read_ini_string_setting("SndTypes", key, text, 255);
        Check(strlen(text) != 0, "%s(%d) Can't find sound type %d settings", SOURCE, 376, i);
        int arguments = get_ini_arguments_online(text, 0);
        Check(arguments == 7,
              "%s (%d) Incorrect number of arguments found for sample type %dArgs=%d, Correct nr. of args:%d", SOURCE,
              382, i, arguments, 7);
        get_ini_argument_string(0, text, 255);
        type.m_name = std::string(text);
        get_ini_argument_string(1, text, 255);
        type.m_filename = std::string(text);
        type.SetPreload(get_ini_argument_value(2));
        type.SetLocalVolume(get_ini_argument_value(3));
        type.SetRange(get_ini_argument_value(4));
        type.SetDoppler(get_ini_argument_value(5));
        get_ini_argument_string(6, text, 255);
        type.SetGroup(ParseGroups(text));
        m_types.Add(type);
    }
}

// FUNCTION: SPEL 0x004729b0
void CSndEngine::ReadIni(const char* filename)
{
    set_ini_filename(filename);
    ReadGroups();
    ReadTypes();
}

// FUNCTION: SPEL 0x004729e0
void CSndEngine::SetGroupVolume(int groups, int volume)
{
    int count = m_sources.m_count;
    for (int i = 0; i < count; i++)
    {
        CSndSource* source = m_sources.Get(i);
        if (source->m_type.m_group & groups)
            source->SetPreMasterVolume(volume);
    }
}

// FUNCTION: SPEL 0x00472a50
void CSndEngine::GetListener(D3DMATRIX* matrix, D3DVECTOR* velocity)
{
    *matrix = m_listener;
    *velocity = m_listenerVelocity;
}

// FUNCTION: SPEL 0x00472a90
void CSndEngine::SetListener(const D3DMATRIX* matrix, const D3DVECTOR* velocity)
{
    m_listener = *matrix;
    m_listenerVelocity = *velocity;
}
