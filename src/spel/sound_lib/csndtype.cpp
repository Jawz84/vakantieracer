// A type of sound. The program has the name csndtype.h; that these functions are in csndtype.cpp is
// a guess. They lie between cstlist.cpp and csndeng.cpp.
#include "csndtype.h"

#include "../dxdraw/initlib.h"

// FUNCTION: SPEL 0x00471d20
void CSndType::Dump()
{
    Log("===== Dump of object CSndType =====");
    Log("Name: %s\n", m_name.c_str());
    Log("Filename: %s\n", m_filename.c_str());
    Log("Local volume: %d\n", m_localVolume);
    Log("Group: %d\n", m_group);
    Log("Preload: %d\n", m_preload);
    Log("Range: %d\n", m_range);
    Log("Doppler amount: %d\n", m_doppler);
}

// FUNCTION: SPEL 0x00471f10
CSndType::~CSndType()
{
}
