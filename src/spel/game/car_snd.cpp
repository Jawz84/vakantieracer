// The sounds of the cars. Original file: RED\Game\prog\car_snd.cpp. The names are ours.
#include "car_snd.h"
#include "snd_main.h"

// SYNTHETIC: SPEL 0x0041d7a0
// $CRT_CPP_Initializer

// FUNCTION: SPEL 0x0041e230
void EngineSound::Start()
{
    g_sndEngine.m_sources.Get(m_source)->Play(0);
    m_isStarted = 1;
}
