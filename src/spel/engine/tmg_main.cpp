// Timing. Original file: RED\Engine\prog\tmg_main.cpp.
#include "../t_array.h"
#include "timing.h"

const int ELAPSED_COUNT = 4;

// The times of the last frames, before they are averaged.
// GLOBAL: SPEL 0x00565a40
// g_elapsedBuffer
T_ARRAY<float> g_elapsedBuffer("g_elapsed_buffer", "float", ELAPSED_COUNT);

// GLOBAL: SPEL 0x00565a88
Timing g_timing;

// Zero and everything above 0.1 second count as 0.1.
// FUNCTION: SPEL 0x004777f0
float Timing::GetUnk0x0c()
{
    if (m_elapsed == 0.0f)
        return 0.1f;
    if (m_elapsed > 0.1)
        return 0.1f;
    return m_elapsed;
}
