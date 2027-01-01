// The types of sounds. Original file: C:\work\sound_lib\cstlist.cpp. The first two functions lie
// between csslist.cpp and it, so for these the file is a guess. The names are ours.
//
// The messages have the path and the line of the original source, so they are written out here.
#include "cstlist.h"

#include <string.h>

#define SOURCE "C:\\work\\sound_lib\\cstlist.cpp"

int FileExists(const char* filename); // 0x004937e0

// FUNCTION: SPEL 0x004717b0
CSndTypeList::CSndTypeList()
{
    m_count = 0;
    m_types = 0;
    m_maximum = 100;
}

// FUNCTION: SPEL 0x004717d0
CSndTypeList::~CSndTypeList()
{
    Exit();
}

// FUNCTION: SPEL 0x004717e0
void CSndTypeList::Init(int maximum)
{
    m_maximum = maximum;
    m_types = new CSndType[maximum];
    Check(m_types != 0, "%s (%d) Couldn't allocate sound types!\nNumber of sound types trying to allocate: %d", SOURCE,
          80, m_maximum);
}

// FUNCTION: SPEL 0x004718f0
void CSndTypeList::Exit()
{
    if (m_types)
    {
        delete[] m_types;
        m_types = 0;
    }
}

// FUNCTION: SPEL 0x00471910
int CSndTypeList::FindIndex(const char* name)
{
    if (m_types)
        for (int i = 0; i < m_count; i++)
            if (_strcmpi(name, m_types[i].m_name.c_str()) == 0)
                return i;
    return -1;
}

// FUNCTION: SPEL 0x00471970
CSndType& CSndTypeList::Get(int index)
{
    Check(m_types != 0, "%s (%d) Sound types not allocated yet!", SOURCE, 165);
    CheckRange(index, 0, m_count - 1, SOURCE, 167);
    return m_types[index];
}

// FUNCTION: SPEL 0x004719d0
CSndType& CSndTypeList::Get(const char* name)
{
    CSndType* type = 0;
    Check(m_types != 0, "%s (%d) Sound types not allocated yet!", SOURCE, 197);
    for (int i = 0; i < m_count; i++)
    {
        if (_strcmpi(name, m_types[i].m_name.c_str()) == 0)
        {
            type = &m_types[i];
            break;
        }
    }
    Check(type != 0, "%s (%d) Sound type %s not found!", SOURCE, 210, name);
    return *type;
}

// FUNCTION: SPEL 0x00471a80
void CSndTypeList::Add(const CSndType& type)
{
    Check(m_types != 0,
          "%s (%d) Sound types not allocated yet!\nUse CSndEngine::Init() before adding sound types", SOURCE, 237);
    CheckRange(m_count, 0, m_maximum - 1, SOURCE, 239);
    const char* filename = type.m_filename.c_str();
    int exists = FileExists(filename);
    Check(exists, "%s (%d) Can't find filename %s while trying to add sound type!", SOURCE, 246,
          filename);
    m_types[m_count++] = type;
}

// SYNTHETIC: SPEL 0x00471cf0
// $CRT_CPP_Initializer
