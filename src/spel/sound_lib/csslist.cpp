// The sounds that can be played at a place in the world. Original file:
// C:\work\sound_lib\csslist.cpp. The first two functions lie between csndsrc.cpp and it, the last
// one between it and cstlist.cpp, so for these the file is a guess. The names are ours.
//
// The messages have the path and the line of the original source, so they are written out here.
#include "csslist.h"

#include "csndeng.h"

#define SOURCE "C:\\work\\sound_lib\\csslist.cpp"

// FUNCTION: SPEL 0x004714b0
CSndSourceList::CSndSourceList()
{
    m_count = 0;
    m_maximum = 200;
    m_sources = 0;
    m_engine = 0;
}

// FUNCTION: SPEL 0x004714d0
CSndSourceList::~CSndSourceList()
{
    Exit();
}

// FUNCTION: SPEL 0x004714e0
void CSndSourceList::Init(CSndEngine* engine, int maximum)
{
    m_maximum = maximum;
    m_count = 0;
    m_sources = new CSndSource*[m_maximum];
    Check(m_sources != 0, "%s (%d) Couldn't allocate sound sources!\nNumber of sound sources trying to allocate: %d",
          SOURCE, 83, m_maximum);
    m_engine = engine;
}

// FUNCTION: SPEL 0x00471530
void CSndSourceList::Exit()
{
    if (m_sources)
    {
        for (int i = 0; i < m_count; i++)
        {
            Check(m_sources[i] != 0, "%s (%d) Trying to delete a NULL pointer!\n Sound source%d", SOURCE, 113, i);
            delete m_sources[i];
        }
        delete[] m_sources;
        m_sources = 0;
    }
}

// The first message misses a comma: the path is part of the format.
// FUNCTION: SPEL 0x004715a0
CSndSource* CSndSourceList::Get(int index)
{
    Check(m_sources != 0, "%s (%d) Sound sources not allocated yet!\n" SOURCE, 146);
    CheckRange(index, 0, m_count - 1, SOURCE, 147);
    return m_sources[index];
}

// FUNCTION: SPEL 0x004715f0
int CSndSourceList::Add(const CSndType& type)
{
    Check(m_sources != 0, "%s (%d) Sound sources not allocated yet!\n", SOURCE, 174);
    Check(m_count >= 0 && m_count < m_maximum, "%s (%d) Illegal index number of sound sources!\nIndex:%d", SOURCE, 179,
          m_count);
    m_sources[m_count] = new CSndSource(GetEngine(), type, m_count);
    Check(m_sources[m_count] != 0, "%s (%d) Couldn't allocate sound source %d!", SOURCE, 184, m_count);
    m_count++;
    return m_count - 1;
}

// FUNCTION: SPEL 0x00471700
int CSndSourceList::Add(const char* name)
{
    return Add(GetEngine()->m_types.Get(name));
}

// FUNCTION: SPEL 0x00471740
int CSndSourceList::Add(int type)
{
    return Add(GetEngine()->m_types.Get(type));
}

// SYNTHETIC: SPEL 0x00471780
// $CRT_CPP_Initializer
