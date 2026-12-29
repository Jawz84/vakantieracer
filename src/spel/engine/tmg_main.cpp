// Timing. Original file: RED\Engine\prog\tmg_main.cpp.

#include "timing.h"

// GLOBAL: SPEL 0x00565a88
Timing g_timing;

// Zero and everything above 0.1 count as 0.1: probably the frame time in seconds.
// FUNCTION: SPEL 0x004777f0
float Timing::GetUnk0x0c()
{
    if (m_unk0x0c == 0.0f)
        return 0.1f;
    if (m_unk0x0c > 0.1)
        return 0.1f;
    return m_unk0x0c;
}
