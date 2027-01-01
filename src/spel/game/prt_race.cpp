// The emitter of the race: the rain. The original file is not known: it lies between Par_Trash.cpp and
// prt_main.cpp, so its name is a guess. The names are ours.
#include <string> // the original has its start-up function here (0x0044b590)

#include "prt_main.h"
#include "settings.h"

// GLOBAL: SPEL 0x0055ade8
Emitter g_emitter;

// FUNCTION: SPEL 0x0044b520
void InitRaceEmitter()
{
    if (g_particles)
    {
        InitParticlePool();
        CreateEmitter(&g_emitter);
        InitRain(&g_emitter);
    }
}

// Nothing calls it.
// FUNCTION: SPEL 0x0044b550
void UpdateRaceEmitter()
{
    if (g_particles && g_emitter.m_isOn)
    {
        UpdateEmitter(&g_emitter);
        if (g_emitter.m_update)
            g_emitter.m_update(&g_emitter);
        g_emitter.m_draw(&g_emitter);
    }
}

// SYNTHETIC: SPEL 0x0044b590
// $CRT_CPP_Initializer
