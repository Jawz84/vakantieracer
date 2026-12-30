// A sound that can be played at a place in the world. The names of the class and of most members
// are in the messages of the program.
#ifndef CSNDSRC_H
#define CSNDSRC_H

#include <windows.h>

#include <math.h>
#define D3D_OVERLOADS
#include <d3dtypes.h>

#include "csndtype.h"

class CSndEngine;

class CSndSource
{
public:
    void Dump();
    void GetListener(D3DVECTOR* position, D3DVECTOR* front, D3DVECTOR* velocity);

    CSndType m_type;
    int m_sndBuffer; // -1 without one
    int m_originalFrequency;
    int m_id;
    int m_created;
    int m_volume;          // 0 to 100
    int m_pitch;           // in percent, 0 is the original one
    int m_panning;         // -10000 to 10000
    int m_preMasterVolume; // 0 to 100
    CSndEngine* m_engine;
};

#endif
