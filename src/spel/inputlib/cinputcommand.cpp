// Original file: InputLib\prog\CInputCommand.cpp. The names of the functions are ours.
#include "cinputcommand.h"

// FUNCTION: SPEL 0x004b4c70
void CInputCommand::SetRates(float attackRate, float releaseRate, bool unk)
{
    m_attackRate = attackRate;
    m_releaseRate = releaseRate;
    m_unk0x24 = unk;
}
