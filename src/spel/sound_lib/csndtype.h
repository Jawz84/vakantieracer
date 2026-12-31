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

    void SetName(const std::string& name) { m_name = name; }
    void SetFilename(const std::string& filename) { m_filename = filename; }
    void SetPreload(int preload) { m_preload = preload; }
    void SetGroup(int group) { m_group = group; }
    void SetRange(int range)
    {
        CheckRange(range, 0, 4000, ".\\csndtype.h", 217);
        m_range = range;
    }
    void SetLocalVolume(int volume)
    {
        CheckRange(volume, 0, 100, ".\\csndtype.h", 254);
        m_localVolume = volume;
    }
    void SetDoppler(int doppler)
    {
        CheckRange(doppler, 0, 100, ".\\csndtype.h", 274);
        m_doppler = doppler;
    }

    int m_preload;
    int m_group; // a bit for each group
    int m_range;
    int m_localVolume; // 0 to 100
    int m_doppler;     // 0 to 100
    std::string m_filename;
    std::string m_name;
};

// SYNTHETIC: SPEL 0x00471890
// ??_ECSndType@@UAEPAXI@Z

#endif
