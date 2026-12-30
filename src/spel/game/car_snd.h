// The sounds of the cars' engines. Defined in car_snd.cpp; the names are ours.
#ifndef CAR_SND_H
#define CAR_SND_H

class EngineSound
{
public:
    void Start(); // 0x0041e230

    char m_unk0x00[0x04];
    int m_isStarted;
    int m_source; // in g_sndEngine
};

#endif
