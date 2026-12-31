// The sounds of the race. The name of the class is in the messages of the program, and so are
// those of most members.
#ifndef CSNDENG_H
#define CSNDENG_H

#include "csslist.h"
#include "cstlist.h"

const int MAX_SOUND_GROUPS = 32;

// VTABLE: SPEL 0x004e0da0
class CSndEngine
{
public:
    CSndEngine();
    virtual ~CSndEngine();
    bool Init(int maxSources, int maxTypes, int bufferCount, bool isOpen);
    void Exit();
    void Dump();
    int GetGroup(const char* name);
    int ParseGroups(const char* text);
    void ReadGroups();
    void ReadTypes();
    void ReadIni(const char* filename);
    void SetGroupVolume(int groups, int volume);
    void GetListener(D3DMATRIX* matrix, D3DVECTOR* velocity);
    void SetListener(const D3DMATRIX* matrix, const D3DVECTOR* velocity);

    int AddSource(const char* name) { return m_sources.Add(name); }

    static const float s_speedOfSound;
    static const float s_version;

    CSndSourceList m_sources;
    CSndTypeList m_types;
    std::string m_groups[MAX_SOUND_GROUPS];
    int m_groupCount;
    D3DMATRIX m_listener;
    D3DVECTOR m_listenerVelocity;
    int m_masterVolume; // 0 to 100
};

// SYNTHETIC: SPEL 0x00472210
// ??_GCSndEngine@@UAEPAXI@Z

#endif
