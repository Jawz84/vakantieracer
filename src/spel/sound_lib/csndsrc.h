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
    CSndSource();
    CSndSource(CSndEngine* engine, const CSndType& type, int id);
    ~CSndSource();
    void Dump();
    void Clear();
    void Create(CSndEngine* engine, const CSndType& type, int id);
    void SetVolume(int volume);
    int ToDecibels(int volume);
    void UpdateVolume();
    void SetPitch(int pitch);
    void SetPanning(int panning);
    void Start(int loop);
    void Play(int loop);
    void Stop();
    int GetStatus();
    int IsPlaying();
    int GetTotalVolume();
    int GetDopplerPitch(D3DVECTOR listenerVelocity, D3DVECTOR velocity, D3DVECTOR direction);
    int GetPanning(const D3DVECTOR& direction, const D3DVECTOR& front);
    int GetDistanceVolume(float distance);
    void GetListener(D3DVECTOR* position, D3DVECTOR* front, D3DVECTOR* velocity);
    void Update(D3DVECTOR position, D3DVECTOR velocity, int loop);

    CSndEngine* GetEngine()
    {
        Check(m_engine != 0, "%s (%d) Sound engine not yet attached to sound source.", ".\\csndsrc.h", 205);
        return m_engine;
    }
    void SetId(int id)
    {
        Check(id != -1, "%s (%d) Illegal value for Sound source id!", ".\\csndsrc.h", 226);
        m_id = id;
    }
    void SetPreMasterVolume(int volume)
    {
        CheckRange(volume, 0, 100, ".\\csndsrc.h", 278);
        m_preMasterVolume = volume;
        UpdateVolume();
    }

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
