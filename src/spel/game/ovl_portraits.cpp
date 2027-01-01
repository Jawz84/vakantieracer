// The portraits. Original file: RED\Game\prog\Ovl_Portraits.cpp. The names are ours.
#include "ovl_portraits.h"

// FUNCTION: SPEL 0x0046d7a0
void COverlayPortraits::DeletePositions()
{
    if (m_positions)
        delete[] m_positions;
}
