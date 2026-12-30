// The sounds of the race. Original file: C:\work\sound_lib\csndeng.cpp. The first function lies
// between cstlist.cpp and it, and those after 0x004729b0 between it and misc.cpp, so for these the
// file is a guess. The names of the functions are ours.
//
// The messages have the path and the line of the original source, so they are written out here.
#include "csndeng.h"

#include <string.h>

// In metres per second.
// GLOBAL: SPEL 0x004e0d98
const float CSndEngine::s_speedOfSound = 340.0f;

// GLOBAL: SPEL 0x004e0d9c
const float CSndEngine::s_version = 1.13f;

// SYNTHETIC: SPEL 0x00471f90
// $CRT_CPP_Initializer

// The bit of the group, or 0.
// FUNCTION: SPEL 0x00472370
int CSndEngine::GetGroup(const char* name)
{
    for (int i = 0; i < m_groupCount; i++)
        if (strcmp(name, m_groups[i].c_str()) == 0)
            return 1 << i;
    return 0;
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
