// A type of sound, one line of the section SndTypes. The names of the class and of most members
// are in the messages of the program.
#ifndef CSNDTYPE_H
#define CSNDTYPE_H

#include <string>

#include "misc.h"

// VTABLE: SPEL 0x004e0404
class CSndType
{
public:
    CSndType();
    virtual ~CSndType();
    void Dump();

    int m_preload;
    int m_group; // a bit for each group
    int m_range;
    int m_localVolume; // 0 to 100
    int m_doppler;     // 0 to 100
    std::string m_filename;
    std::string m_name;
};

#endif
