// The sounds of the race. Original file: C:\work\sound_lib\csndeng.cpp. The first function lies
// between cstlist.cpp and it, and those after 0x004729b0 between it and misc.cpp, so for these the
// file is a guess. The names of the functions are ours.
//
// The messages have the path and the line of the original source, so they are written out here.
#include "csndeng.h"

#include <string.h>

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
